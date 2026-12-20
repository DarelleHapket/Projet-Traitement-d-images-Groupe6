/* ===========================================================================
 * algo.c — Paramètres, sorties, erreurs et registre des lots
 * ========================================================================= */
#include "algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <strings.h>

const Lot *const LOTS[NB_LOTS] = { &LOT1, &LOT2, &LOT3, &LOT4, &LOT5, &LOT6 };

/* --------------------------------------------------------------- Erreurs */
static char msg_erreur[512];

void erreur(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg_erreur, sizeof msg_erreur, fmt, ap);
    va_end(ap);
}

const char *derniere_erreur(void) { return msg_erreur[0] ? msg_erreur : "erreur inconnue"; }

/* ------------------------------------------------------------ Paramètres */
void par_definir(Params *p, const char *nom, const char *val) {
    for (int i = 0; i < p->n; i++)
        if (!strcmp(p->t[i].nom, nom)) {
            snprintf(p->t[i].val, sizeof p->t[i].val, "%s", val);
            return;
        }
    if (p->n >= MAX_PARAMS) return;
    snprintf(p->t[p->n].nom, sizeof p->t[p->n].nom, "%s", nom);
    snprintf(p->t[p->n].val, sizeof p->t[p->n].val, "%s", val);
    p->n++;
}

const char *par_str(const Params *p, const char *nom, const char *def) {
    if (p)
        for (int i = 0; i < p->n; i++)
            if (!strcmp(p->t[i].nom, nom)) return p->t[i].val;
    return def;
}

int par_int(const Params *p, const char *nom, int def) {
    const char *s = par_str(p, nom, NULL);
    if (!s || !*s) return def;
    char *fin;
    long v = strtol(s, &fin, 10);
    return fin == s ? def : (int)v;
}

double par_float(const Params *p, const char *nom, double def) {
    const char *s = par_str(p, nom, NULL);
    if (!s || !*s) return def;
    char tmp[64];
    snprintf(tmp, sizeof tmp, "%s", s);
    for (char *c = tmp; *c; c++) if (*c == ',') *c = '.';   /* accepte 1,5 */
    char *fin;
    double v = strtod(tmp, &fin);
    return fin == tmp ? def : v;
}

int par_bool(const Params *p, const char *nom, int def) {
    const char *s = par_str(p, nom, NULL);
    if (!s || !*s) return def;
    return !strcasecmp(s, "true") || !strcasecmp(s, "oui") || !strcasecmp(s, "o")
        || !strcmp(s, "1") || !strcasecmp(s, "vrai");
}

Image *par_image(const Params *p, const char *nom) {
    const char *chemin = par_str(p, nom, "");
    if (!*chemin) { erreur("paramètre image '%s' manquant", nom); return NULL; }
    Image *im = img_read(chemin);
    if (!im) erreur("impossible de lire l'image '%s'", chemin);
    return im;
}

/* Lit la description "nom:type:défaut:Libellé|..." et pose les défauts */
void params_defaut(const Algo *a, Params *p) {
    p->n = 0;
    if (!a->params || !*a->params) return;
    char buf[2048];
    snprintf(buf, sizeof buf, "%s", a->params);
    char *ctx = NULL;
    for (char *it = strtok_r(buf, "|", &ctx); it; it = strtok_r(NULL, "|", &ctx)) {
        char *nom = it, *type = strchr(nom, ':');
        if (!type) continue;
        *type++ = 0;
        char *def = strchr(type, ':');
        if (!def) continue;
        *def++ = 0;
        char *lib = strchr(def, ':');
        if (lib) *lib = 0;
        par_definir(p, nom, def);
    }
}

/* --------------------------------------------------------------- Sorties */
void sortie_ajouter(Sorties *s, const char *nom, Image *im) {
    if (!im) return;
    if (s->n >= MAX_SORTIES) { img_free(im); return; }
    s->img[s->n] = im;
    snprintf(s->nom[s->n], sizeof s->nom[s->n], "%s", nom);
    s->n++;
}

void sorties_liberer(Sorties *s) {
    for (int i = 0; i < s->n; i++) img_free(s->img[i]);
    s->n = 0;
}

/* -------------------------------------------------------------- Registre */
const Algo *algo_trouver(const char *id, int *lot) {
    for (int l = 0; l < NB_LOTS; l++)
        for (int i = 0; i < LOTS[l]->nb; i++)
            if (!strcmp(LOTS[l]->algos[i].id, id)) {
                if (lot) *lot = LOTS[l]->numero;
                return &LOTS[l]->algos[i];
            }
    return NULL;
}
