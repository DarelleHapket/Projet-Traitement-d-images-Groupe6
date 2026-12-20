/* ===========================================================================
 * main.c — Logiciel de traitement d'images (TP 5GI-SI)
 *
 * Deux façons de l'utiliser :
 *   1) Menu interactif :          ./traitimg
 *   2) Ligne de commande :        ./traitimg <algo> <image> [nom=valeur ...] [-o dossier]
 *      Autres commandes :         ./traitimg --liste
 *                                 ./traitimg --aide <algo>
 *                                 ./traitimg --generer-images [dossier]
 * ========================================================================= */
#include "algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>

int generer_images(const char *dossier);

/* ------------------------------------------------------ affichage couleur */
static int couleurs = 1;
#define GRAS  (couleurs ? "\033[1m" : "")
#define BLEU  (couleurs ? "\033[1;34m" : "")
#define VERT  (couleurs ? "\033[1;32m" : "")
#define ROUGE (couleurs ? "\033[1;31m" : "")
#define JAUNE (couleurs ? "\033[33m" : "")
#define GRIS  (couleurs ? "\033[2m" : "")
#define RAZ   (couleurs ? "\033[0m" : "")

/* ------------------------------------------------------------- saisie */
static int lire_ligne(const char *invite, char *buf, size_t n) {
    printf("%s", invite);
    fflush(stdout);
    if (!fgets(buf, (int)n, stdin)) return 0;
    size_t l = strlen(buf);
    while (l && (buf[l - 1] == '\n' || buf[l - 1] == '\r' || buf[l - 1] == ' ')) buf[--l] = 0;
    char *d = buf;
    while (*d == ' ' || *d == '\t') d++;
    if (d != buf) memmove(buf, d, strlen(d) + 1);
    /* retire les guillemets (glisser-déposer d'un fichier dans le terminal) */
    l = strlen(buf);
    if (l >= 2 && (buf[0] == '\'' || buf[0] == '"') && buf[l - 1] == buf[0]) {
        memmove(buf, buf + 1, l - 2);
        buf[l - 2] = 0;
    }
    return 1;
}

static int lire_entier(const char *invite, int *v) {
    char b[64];
    if (!lire_ligne(invite, b, sizeof b)) return -1;
    char *fin;
    long x = strtol(b, &fin, 10);
    if (fin == b) return 0;
    *v = (int)x;
    return 1;
}

static int oui(const char *invite) {
    char b[16];
    if (!lire_ligne(invite, b, sizeof b)) return 0;
    return b[0] == 'o' || b[0] == 'O' || b[0] == 'y' || b[0] == 'Y';
}

/* --------------------------------------------------------- utilitaires */
static void creer_dossier(const char *d) {
    char tmp[1024];
    snprintf(tmp, sizeof tmp, "%s", d);
    for (char *p = tmp + 1; *p; p++)
        if (*p == '/') { *p = 0; mkdir(tmp, 0755); *p = '/'; }
    mkdir(tmp, 0755);
}

/* Ouvre une image avec la visionneuse du système (en arrière-plan) */
static void ouvrir_visionneuse(const char *chemin) {
    char cmd[4400], esc[2048];
    size_t j = 0;
    for (size_t i = 0; chemin[i] && j < sizeof esc - 5; i++) {   /* échappe les ' */
        if (chemin[i] == '\'') { esc[j++] = '\''; esc[j++] = '\\'; esc[j++] = '\''; esc[j++] = '\''; }
        else esc[j++] = chemin[i];
    }
    esc[j] = 0;
    snprintf(cmd, sizeof cmd,
             "(command -v eog >/dev/null && eog '%s' || xdg-open '%s') >/dev/null 2>&1 &", esc, esc);
    fflush(stdout);
    if (system(cmd) != 0) printf("  %s(impossible d'ouvrir la visionneuse)%s\n", JAUNE, RAZ);
}

/* Aperçu dans le terminal (couleurs 24 bits, 2 pixels par caractère) */
static void apercu_terminal(const Image *im, int largeur) {
    if (!im) return;
    if (largeur > im->w) largeur = im->w;
    double f = (double)im->w / largeur;
    int hauteur = (int)(im->h / f);
    if (hauteur < 2) hauteur = 2;
    for (int y = 0; y + 1 < hauteur; y += 2) {
        printf("  ");
        for (int x = 0; x < largeur; x++) {
            int sx = (int)(x * f), sy1 = (int)(y * f), sy2 = (int)((y + 1) * f);
            if (sy2 >= im->h) sy2 = im->h - 1;
            unsigned char a[3], b[3];
            for (int c = 0; c < 3; c++) {
                a[c] = PIX(im, sx, sy1, im->c == 3 ? c : 0);
                b[c] = PIX(im, sx, sy2, im->c == 3 ? c : 0);
            }
            printf("\033[38;2;%d;%d;%dm\033[48;2;%d;%d;%dm\xe2\x96\x80", a[0], a[1], a[2], b[0], b[1], b[2]);
        }
        printf("\033[0m\n");
    }
}

static const char *description_image(const Image *im) {
    static char b[64];
    snprintf(b, sizeof b, "%dx%d, %s", im->w, im->h, im->c == 1 ? "gris" : "couleur");
    return b;
}

/* --------------------------------------------- exécution d'un algorithme */
static int compteur = 0;

/* Lance l'algo, enregistre les sorties dans dossier ; renvoie 0 si OK.
 * Si chemins != NULL, recopie le chemin de la première sortie. */
static int executer(const Algo *a, const Image *in, Params *p, const char *dossier,
                    const char *base, char *premier, size_t np) {
    Sorties s = {0};
    clock_t t0 = clock();
    int rc = a->fn(in, p, &s);
    double ms = 1000.0 * (clock() - t0) / CLOCKS_PER_SEC;
    if (rc) {
        printf("%s  Erreur : %s%s\n", ROUGE, derniere_erreur(), RAZ);
        sorties_liberer(&s);
        return 1;
    }
    creer_dossier(dossier);
    compteur++;
    for (int i = 0; i < s.n; i++) {
        char ch[1400];
        if (base) snprintf(ch, sizeof ch, "%s/%s_%s.%s", dossier, base, s.nom[i], s.img[i]->c == 3 ? "ppm" : "pgm");
        else snprintf(ch, sizeof ch, "%s/%03d_%s_%s.%s", dossier, compteur, a->id, s.nom[i], s.img[i]->c == 3 ? "ppm" : "pgm");
        if (img_write(ch, s.img[i])) {
            printf("  %s->%s %-20s %s  (%s)\n", VERT, RAZ, s.nom[i], ch, description_image(s.img[i]));
            if (i == 0 && premier) snprintf(premier, np, "%s", ch);
        } else {
            printf("%s  impossible d'écrire %s%s\n", ROUGE, ch, RAZ);
        }
    }
    printf("  %sTerminé en %.1f ms%s\n", GRIS, ms, RAZ);
    sorties_liberer(&s);
    return 0;
}

/* ----------------------------------------------------- saisie des params */
/* Découpe une ligne de description "nom:type:défaut:Libellé" */
typedef struct { char nom[32], type[400], def[400], lib[200]; } DescParam;

static int decouper_params(const char *spec, DescParam *t, int max) {
    int n = 0;
    if (!spec || !*spec) return 0;
    char buf[2048];
    snprintf(buf, sizeof buf, "%s", spec);
    char *ctx = NULL;
    for (char *it = strtok_r(buf, "|", &ctx); it && n < max; it = strtok_r(NULL, "|", &ctx)) {
        char *c[4] = {it, NULL, NULL, NULL};
        for (int k = 1; k < 4; k++) {
            c[k] = c[k - 1] ? strchr(c[k - 1], ':') : NULL;
            if (c[k]) *c[k]++ = 0;
        }
        snprintf(t[n].nom, sizeof t[n].nom, "%s", c[0]);
        snprintf(t[n].type, sizeof t[n].type, "%s", c[1] ? c[1] : "texte");
        snprintf(t[n].def, sizeof t[n].def, "%s", c[2] ? c[2] : "");
        snprintf(t[n].lib, sizeof t[n].lib, "%s", c[3] ? c[3] : c[0]);
        n++;
    }
    return n;
}

static void saisir_params(const Algo *a, Params *p, const char *image_courante) {
    params_defaut(a, p);
    DescParam d[MAX_PARAMS];
    int n = decouper_params(a->params, d, MAX_PARAMS);
    if (!n) return;
    printf("  %sParamètres%s (Entrée = valeur par défaut)\n", GRAS, RAZ);
    for (int i = 0; i < n; i++) {
        char inv[1200], rep[1200];
        const char *t = d[i].type;
        if (!strncmp(t, "enum(", 5)) {
            char vals[400];
            snprintf(vals, sizeof vals, "%s", t + 5);
            char *f = strchr(vals, ')');
            if (f) *f = 0;
            snprintf(inv, sizeof inv, "   %s [%s] (défaut %s) : ", d[i].lib, vals, d[i].def);
        } else if (!strcmp(t, "image")) {
            snprintf(inv, sizeof inv, "   %s (chemin d'une image%s) : ", d[i].lib,
                     image_courante ? ", Entrée = image courante" : "");
        } else if (!strcmp(t, "images")) {
            snprintf(inv, sizeof inv, "   %s : ", d[i].lib);
        } else if (!strcmp(t, "bool")) {
            snprintf(inv, sizeof inv, "   %s [o/n] (défaut %s) : ", d[i].lib, !strcmp(d[i].def, "true") ? "o" : "n");
        } else {
            snprintf(inv, sizeof inv, "   %s (défaut %s) : ", d[i].lib, *d[i].def ? d[i].def : "vide");
        }
        if (!lire_ligne(inv, rep, sizeof rep)) return;
        if (!*rep) {
            if (!strcmp(t, "image") && image_courante) par_definir(p, d[i].nom, image_courante);
            continue;
        }
        if (!strcmp(t, "bool")) par_definir(p, d[i].nom, (rep[0] == 'o' || rep[0] == 'O' || rep[0] == '1' || rep[0] == 't') ? "true" : "false");
        else par_definir(p, d[i].nom, rep);
    }
}

static void afficher_algo(const Algo *a, int lot) {
    printf("  %s%-22s%s %s %s(lot %d, chap. %d)%s\n", GRAS, a->id, RAZ, a->nom, GRIS, lot, a->chapitre, RAZ);
    printf("      %s\n", a->aide);
    DescParam d[MAX_PARAMS];
    int n = decouper_params(a->params, d, MAX_PARAMS);
    for (int i = 0; i < n; i++)
        printf("      %s%s%s=%s  %s(%s ; %s)%s\n", JAUNE, d[i].nom, RAZ, *d[i].def ? d[i].def : "\"\"", GRIS, d[i].type, d[i].lib, RAZ);
}

static void liste_complete(void) {
    int total = 0;
    for (int l = 0; l < NB_LOTS; l++) {
        printf("\n%s=== Lot %d : %s (%d algorithmes) ===%s\n", BLEU, LOTS[l]->numero, LOTS[l]->titre, LOTS[l]->nb, RAZ);
        for (int i = 0; i < LOTS[l]->nb; i++) afficher_algo(&LOTS[l]->algos[i], LOTS[l]->numero);
        total += LOTS[l]->nb;
    }
    printf("\nTotal : %d algorithmes\n", total);
}


/* Tableaux Markdown de tous les algorithmes (pour le README) */
static void liste_markdown(void) {
    for (int l = 0; l < NB_LOTS; l++) {
        printf("\n### Lot %d — %s (%d algorithmes)\n\n", LOTS[l]->numero, LOTS[l]->titre, LOTS[l]->nb);
        printf("| # | Identifiant | Algorithme | Chap. | Ce qu'il fait | Paramètres (défaut) |\n");
        printf("|---|---|---|---|---|---|\n");
        for (int i = 0; i < LOTS[l]->nb; i++) {
            const Algo *a = &LOTS[l]->algos[i];
            DescParam d[MAX_PARAMS];
            int n = decouper_params(a->params, d, MAX_PARAMS);
            printf("| %d | `%s` | %s | %d | %s | ", i + 1, a->id, a->nom, a->chapitre, a->aide);
            if (!n) printf("—");
            for (int k = 0; k < n; k++) printf("%s`%s`=%s", k ? ", " : "", d[k].nom, *d[k].def ? d[k].def : "∅");
            printf(" |\n");
        }
    }
}

/* ----------------------------------------------------- menu interactif */
typedef struct {
    Image *img;               /* image courante */
    char   chemin[1024];      /* fichier de l'image courante */
    Image *precedente;        /* pour annuler */
    char   chemin_prec[1024];
    char   original[1024];
    int    auto_ouvrir;
    char   dossier[1024];
} Etat;

static void changer_image(Etat *e, Image *im, const char *chemin, int garder_prec) {
    /* chemins limités à 1000 caractères */
    if (garder_prec) {
        img_free(e->precedente);
        e->precedente = e->img;
        snprintf(e->chemin_prec, sizeof e->chemin_prec, "%s", e->chemin);
    } else {
        img_free(e->img);
    }
    e->img = im;
    snprintf(e->chemin, sizeof e->chemin, "%.1000s", chemin);
}

static void charger(Etat *e) {
    char ch[1200];
    printf("  %sImages disponibles dans images/ :%s\n", GRIS, RAZ);
    fflush(stdout);
    if (system("ls images 2>/dev/null | sed 's/^/     /' | head -40") != 0) {}
    if (!lire_ligne("  Chemin de l'image (.pgm / .ppm) : ", ch, sizeof ch) || !*ch) return;
    Image *im = img_read(ch);
    if (!im) {
        char alt[1000];
        snprintf(alt, sizeof alt, "images/%.900s", ch);          /* essaie dans images/ */
        im = img_read(alt);
        if (im) snprintf(ch, sizeof ch, "%.999s", alt);
    }
    if (!im) { printf("%s  Impossible de lire « %s » (format PGM/PPM attendu)%s\n", ROUGE, ch, RAZ); return; }
    changer_image(e, im, ch, 0);
    img_free(e->precedente); e->precedente = NULL;
    snprintf(e->original, sizeof e->original, "%.1000s", ch);
    printf("  %sImage chargée%s : %s (%s)\n", VERT, RAZ, ch, description_image(im));
}

static void menu_lot(Etat *e, const Lot *lot) {
    for (;;) {
        printf("\n%s--- Lot %d : %s ---%s\n", BLEU, lot->numero, lot->titre, RAZ);
        for (int i = 0; i < lot->nb; i++)
            printf("  %2d. %-50s %s[%s]%s\n", i + 1, lot->algos[i].nom, GRIS, lot->algos[i].id, RAZ);
        printf("   0. Retour\n");
        int c;
        int r = lire_entier("Choix : ", &c);
        if (r < 0 || (r == 1 && c == 0)) return;
        if (r == 0 || c < 1 || c > lot->nb) continue;
        const Algo *a = &lot->algos[c - 1];
        if (!e->img) { printf("%s  Chargez d'abord une image (menu principal, choix 1).%s\n", ROUGE, RAZ); return; }
        printf("\n  %s%s%s : %s\n", GRAS, a->nom, RAZ, a->aide);
        Params p;
        saisir_params(a, &p, e->chemin);
        char premier[1400] = "";
        if (executer(a, e->img, &p, e->dossier, NULL, premier, sizeof premier) == 0 && *premier) {
            if (e->auto_ouvrir) ouvrir_visionneuse(premier);
            if (oui("  Utiliser ce résultat comme image courante (pour enchaîner) ? [o/N] ")) {
                Image *im = img_read(premier);
                if (im) { changer_image(e, im, premier, 1); printf("  Image courante : %s\n", premier); }
            }
        }
    }
}

static void menu_principal(void) {
    Etat e = {0};
    e.auto_ouvrir = 1;
    snprintf(e.dossier, sizeof e.dossier, "resultats");
    printf("%s\n"
           "  ╔══════════════════════════════════════════════════╗\n"
           "  ║      LOGICIEL DE TRAITEMENT D'IMAGES (en C)      ║\n"
           "  ║               TP 5GI-SI — groupe de 6            ║\n"
           "  ╚══════════════════════════════════════════════════╝%s\n", BLEU, RAZ);
    for (;;) {
        printf("\n%s=== MENU PRINCIPAL ===%s\n", BLEU, RAZ);
        if (e.img) printf("  Image courante : %s%s%s (%s)\n", GRAS, e.chemin, RAZ, description_image(e.img));
        else printf("  %sAucune image chargée%s\n", JAUNE, RAZ);
        printf("   1. Charger une image\n");
        for (int l = 0; l < NB_LOTS; l++)
            printf("   %d. Lot %d — %s %s(%d)%s\n", l + 2, LOTS[l]->numero, LOTS[l]->titre, GRIS, LOTS[l]->nb, RAZ);
        printf("   8. Afficher l'image courante (visionneuse)\n");
        printf("   9. Aperçu de l'image dans le terminal\n");
        printf("  10. Annuler la dernière opération\n");
        printf("  11. Revenir à l'image originale\n");
        printf("  12. Enregistrer l'image courante sous...\n");
        printf("  13. Liste de tous les algorithmes\n");
        printf("  14. Générer les images de test (dossier images/)\n");
        printf("  15. Ouverture automatique des résultats : %s\n", e.auto_ouvrir ? "OUI" : "NON");
        printf("   0. Quitter\n");
        int c;
        int r = lire_entier("Choix : ", &c);
        if (r < 0) break;
        if (r == 0) continue;
        if (c == 0) break;
        else if (c == 1) charger(&e);
        else if (c >= 2 && c <= 7) menu_lot(&e, LOTS[c - 2]);
        else if (c == 8) { if (e.img) ouvrir_visionneuse(e.chemin); }
        else if (c == 9) { if (e.img) apercu_terminal(e.img, 64); }
        else if (c == 10) {
            if (!e.precedente) { printf("  Rien à annuler.\n"); continue; }
            img_free(e.img);
            e.img = e.precedente; e.precedente = NULL;
            snprintf(e.chemin, sizeof e.chemin, "%s", e.chemin_prec);
            printf("  Retour à %s\n", e.chemin);
        } else if (c == 11) {
            Image *im = *e.original ? img_read(e.original) : NULL;
            if (im) { changer_image(&e, im, e.original, 1); printf("  Retour à %s\n", e.original); }
        } else if (c == 12) {
            char ch[1024];
            if (!e.img || !lire_ligne("  Nom du fichier (.pgm ou .ppm) : ", ch, sizeof ch) || !*ch) continue;
            printf(img_write(ch, e.img) ? "  Enregistré : %s\n" : "  Échec de l'écriture : %s\n", ch);
        } else if (c == 13) liste_complete();
        else if (c == 14) { creer_dossier("images"); generer_images("images"); }
        else if (c == 15) e.auto_ouvrir = !e.auto_ouvrir;
    }
    img_free(e.img);
    img_free(e.precedente);
    printf("Au revoir !\n");
}

/* --------------------------------------------------- ligne de commande */
static void usage(void) {
    printf("Utilisation :\n"
           "  traitimg                                   menu interactif\n"
           "  traitimg <algo> <image> [nom=valeur ...] [-o dossier]\n"
           "  traitimg --liste                           liste des algorithmes\n"
           "  traitimg --aide <algo>                     paramètres d'un algorithme\n"
           "  traitimg --generer-images [dossier]        crée les images de test\n"
           "Exemple :\n"
           "  traitimg gaussien images/scene.pgm taille=7 sigma=1.5 -o resultats\n");
}

int main(int argc, char **argv) {
    couleurs = getenv("NO_COLOR") == NULL;
    if (argc == 1) { menu_principal(); return 0; }
    if (!strcmp(argv[1], "--help") || !strcmp(argv[1], "-h")) { usage(); return 0; }
    if (!strcmp(argv[1], "--liste")) { liste_complete(); return 0; }
    if (!strcmp(argv[1], "--markdown")) { liste_markdown(); return 0; }
    if (!strcmp(argv[1], "--generer-images")) {
        const char *d = argc > 2 ? argv[2] : "images";
        creer_dossier(d);
        return generer_images(d);
    }
    if (!strcmp(argv[1], "--aide")) {
        int lot;
        const Algo *a = argc > 2 ? algo_trouver(argv[2], &lot) : NULL;
        if (!a) { fprintf(stderr, "algorithme inconnu\n"); return 2; }
        afficher_algo(a, lot);
        return 0;
    }
    int lot;
    const Algo *a = algo_trouver(argv[1], &lot);
    if (!a) { fprintf(stderr, "Algorithme inconnu : %s (voir --liste)\n", argv[1]); return 2; }
    if (argc < 3) { fprintf(stderr, "Image d'entrée manquante\n"); return 2; }
    Image *in = img_read(argv[2]);
    if (!in) { fprintf(stderr, "Impossible de lire %s\n", argv[2]); return 3; }
    Params p;
    params_defaut(a, &p);
    const char *dossier = "resultats";
    for (int i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "-o") && i + 1 < argc) { dossier = argv[++i]; continue; }
        char *eg = strchr(argv[i], '=');
        if (!eg) { fprintf(stderr, "Paramètre ignoré (forme nom=valeur attendue) : %s\n", argv[i]); continue; }
        char nom[32];
        snprintf(nom, sizeof nom, "%.*s", (int)(eg - argv[i]), argv[i]);
        par_definir(&p, nom, eg + 1);
    }
    int rc = executer(a, in, &p, dossier, a->id, NULL, 0);
    img_free(in);
    return rc ? 1 : 0;
}
