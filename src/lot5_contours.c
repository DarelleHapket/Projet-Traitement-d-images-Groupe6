/* ===========================================================================
 * LOT 5 — Détection de contours : gradient, Laplacien, Canny, Hough
 * Chapitre 5 du cours (+ fermeture des contours, chapitre 7.3)
 * Responsable : ____________________ (branche lot5)
 * ========================================================================= */
#include "algo.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* ===========================================================================
 * TRAVAIL À FAIRE : écrire les 14 algorithmes ci-dessous.
 * Les spécifications détaillées (formules, paramètres, sorties) sont dans
 * CAHIER_DES_CHARGES_6_MEMBRES.md, section « Lot 5 ».
 *
 * Pour chaque algorithme :
 *   1. écrire la fonction   static int a_xxx(const Image *in, const Params *p, Sorties *s)
 *   2. l'activer dans le tableau ALGOS[] en bas du fichier : ses lignes sont
 *      déjà prêtes, il suffit d'enlever les "//" au début de chacune
 *   3. compiler (make) et tester : ./traitimg <id> images/scene.pgm
 *   4. commit + push sur votre branche lot5
 *
 * Liste (identifiant — nom — paramètres "nom:type:défaut:libellé") :
 *  [x]  1. derivee                Dérivée discrète 1D (chap. 5)
 *          Valeur absolue de la dérivée selon x ou y.
 *          paramètres : axe:enum(x/y):x:Direction|masque:enum(centre/simple):centre:Masque [-1,0,1] ou [-1,1]
 *  [x]  2. roberts                Gradient de Roberts (chap. 5)
 *          2 masques 2x2 (très sensible au bruit).
 *          paramètres : aucun
 *  [x]  3. prewitt                Gradient de Prewitt (chap. 5)
 *          Moyenneur + dérivée.
 *          paramètres : aucun
 *  [x]  4. sobel                  Gradient de Sobel (chap. 5)
 *          Lissage gaussien + dérivée (référence du cours).
 *          paramètres : aucun
 *  [x]  5. isotrope               Gradient isotrope (chap. 5)
 *          Coefficients racine de 2 au centre.
 *          paramètres : aucun
 *  [x]  6. gradient               Gradient complet (Gx, Gy, norme, direction) (chap. 5)
 *          Toutes les composantes du gradient.
 *          paramètres : operateur:enum(sobel/prewitt/roberts/isotrope):sobel:Opérateur
 *  [x]  7. seuil_gradient         Seuillage du gradient (chap. 5)
 *          Contour si |G| > seuil.
 *          paramètres : operateur:enum(sobel/prewitt/roberts/isotrope):sobel:Opérateur|seuil:int:60:Seuil
 *  [ ]  8. canny                  Détecteur de Canny (chap. 5)
 *          Lissage, gradient, non-maxima, hystérésis : contours fins.
 *          paramètres : sigma:float:1.4:Sigma du lissage|seuil_bas:int:30:Seuil bas|seuil_haut:int:80:Seuil haut
 *  [ ]  9. laplacien              Laplacien (chap. 5)
 *          Dérivée seconde (décalée de +128).
 *          paramètres : masque:enum(4/8):4:Masque 4 ou 8 voisins|affichage:enum(decale/absolu):decale:Affichage
 *  [ ] 10. passage_zero           Passages par zéro du Laplacien (chap. 5)
 *          Contours = changements de signe.
 *          paramètres : masque:enum(4/8):4:Masque|seuil:int:20:Seuil d'amplitude
 *  [ ] 11. log                    Laplacien de gaussienne (LoG / Marr-Hildreth) (chap. 5)
 *          Lissage puis Laplacien puis passages par zéro.
 *          paramètres : sigma:float:2.0:Sigma|seuil:float:2:Seuil d'amplitude
 *  [ ] 12. hough_droites          Transformée de Hough : droites (chap. 5)
 *          Accumulateur (rho, theta), droites dessinées en rouge.
 *          paramètres : votes_min:int:50:Votes minimum|max_droites:int:10:Nombre max de droites|seuil_contour:int:100:Seuil Sobel (si image non binaire)
 *  [ ] 13. hough_cercles          Transformée de Hough : cercles (chap. 5)
 *          Accumulateur (a, b, r), cercles dessinés en rouge.
 *          paramètres : rmin:int:10:Rayon min|rmax:int:40:Rayon max|taux_votes:float:0.4:Part du cercle minimum (0-1)|max_cercles:int:5:Nombre max de cercles|seuil_contour:int:100:Seuil Sobel (si image non binaire)
 *  [ ] 14. fermeture_contours     Fermeture des contours (meilleur chemin) (chap. 7)
 *          Prolonge les extrémités en suivant le gradient maximum.
 *          paramètres : seuil:int:80:Seuil du gradient|longueur_max:int:15:Longueur max du chemin
 * ======================================================================== */

/* ---------------------------------------------------------------------------
 * EXEMPLE (à supprimer ou à adapter) : un algorithme complet très simple.
 * Il montre comment lire un paramètre, créer l'image résultat et la rendre.
 *
 * static int a_exemple(const Image *in, const Params *p, Sorties *s) {
 *     int d = par_int(p, "decalage", 50);            // lit le paramètre (50 par défaut)
 *     Image *r = img_copy(in);                       // nouvelle image (on ne modifie jamais in)
 *     if (!r) { erreur("mémoire insuffisante"); return 1; }
 *     for (size_t i = 0; i < (size_t)in->w * in->h * in->c; i++)
 *         r->px[i] = clamp8(in->px[i] + d);          // clamp8 : arrondi + bornage 0..255
 *     sortie_ajouter(s, "resultat", r);              // le programme enregistre l'image
 *     return 0;                                      // 0 = succès
 * }
 * ------------------------------------------------------------------------- */

/* --------------------------------------------------------------- vos algorithmes */

/* Conventions communes au lot : images couleur converties en gris, bords
 * répliqués, masques appliqués en corrélation (x vers la droite, y vers le
 * bas : Gx = droite - gauche, Gy = bas - haut).                            */

/* ================================================== lecture des paramètres
 * par_int / par_float du socle reviennent à la valeur par défaut quand la
 * saisie est illisible ; le cahier des charges demande un message d'erreur.
 * Chaque fonction renvoie 1 si la valeur est acceptée, 0 sinon.            */

static int lire_entier(const Params *p, const char *nom, int def,
                       int mini, int maxi, int *v) {
    const char *t = par_str(p, nom, "");
    long x = def;
    if (*t) {
        char *fin;
        errno = 0;
        x = strtol(t, &fin, 10);
        if (fin == t || *fin || errno) {
            erreur("%s : nombre entier attendu (reçu « %s »)", nom, t);
            return 0;
        }
    }
    if (x < mini || x > maxi) {
        erreur("%s doit être compris entre %d et %d", nom, mini, maxi);
        return 0;
    }
    *v = (int)x;
    return 1;
}

/* Renvoie l'indice du choix dans la liste (terminée par NULL), ou -1 */
static int lire_choix(const Params *p, const char *nom,
                      const char *const *choix) {
    const char *t = par_str(p, nom, "");
    if (!*t) return 0;                        /* défaut = premier de la liste */
    for (int i = 0; choix[i]; i++)
        if (!strcmp(t, choix[i])) return i;
    erreur("%s : valeur « %s » non reconnue", nom, t);
    return -1;
}

static int memoire_insuffisante(void) {
    erreur("mémoire insuffisante");
    return 1;
}

/* ================================================================= gradient */

enum { OP_SOBEL, OP_PREWITT, OP_ROBERTS, OP_ISOTROPE };
static const char *const NOMS_OPERATEURS[] =
    {"sobel", "prewitt", "roberts", "isotrope", NULL};

/* Calcule Gx et Gy avec l'opérateur choisi. Renvoie 1 si succès ; en cas
 * d'échec, *gx et *gy valent NULL.
 *   Sobel / Prewitt / isotrope : Gx = [[-1,0,1],[-c,0,c],[-1,0,1]] avec
 *     c = 2, 1 ou racine(2), et Gy = transposée de Gx.
 *   Roberts : Gx = [[1,0],[0,-1]], Gy = [[0,1],[-1,0]] (ancrés en haut à gauche) */
static int gradient_xy(const Plan *p, int op, Plan **gx, Plan **gy) {
    if (op == OP_ROBERTS) {
        *gx = plan_new(p->w, p->h);
        *gy = plan_new(p->w, p->h);
        if (*gx && *gy)
            for (int y = 0; y < p->h; y++)
                for (int x = 0; x < p->w; x++) {
                    PL(*gx, x, y) = PL(p, x, y)
                                  - plan_at(p, x + 1, y + 1, BORD_REPLIQUE);
                    PL(*gy, x, y) = plan_at(p, x + 1, y, BORD_REPLIQUE)
                                  - plan_at(p, x, y + 1, BORD_REPLIQUE);
                }
    } else {
        double c = op == OP_SOBEL ? 2.0 : op == OP_PREWITT ? 1.0 : sqrt(2.0);
        const double kx[9] = {-1, 0, 1, -c, 0, c, -1, 0, 1};
        const double ky[9] = {-1, -c, -1, 0, 0, 0, 1, c, 1};
        *gx = plan_convoluer(p, kx, 3, 3, BORD_REPLIQUE);
        *gy = plan_convoluer(p, ky, 3, 3, BORD_REPLIQUE);
    }
    if (*gx && *gy) return 1;
    plan_free(*gx);
    plan_free(*gy);
    *gx = *gy = NULL;
    return 0;
}

/* |G| = racine(Gx² + Gy²) */
static Plan *norme_gradient(const Plan *gx, const Plan *gy) {
    Plan *n = plan_new(gx->w, gx->h);
    if (!n) return NULL;
    for (size_t i = 0; i < (size_t)n->w * n->h; i++)
        n->d[i] = hypot(gx->d[i], gy->d[i]);
    return n;
}

/* Gx, Gy et norme d'un plan. Renvoie 1 si succès (sinon tout vaut NULL) */
static int gradient_complet(const Plan *p, int op,
                            Plan **gx, Plan **gy, Plan **norme) {
    *norme = NULL;
    if (!gradient_xy(p, op, gx, gy)) return 0;
    *norme = norme_gradient(*gx, *gy);
    if (*norme) return 1;
    plan_free(*gx);
    plan_free(*gy);
    *gx = *gy = NULL;
    return 0;
}

/* Sortie « norme bornée à 255 » commune à roberts, prewitt, sobel, isotrope */
static int sortie_norme(const Image *in, Sorties *s, int op) {
    Plan *p = plan_depuis_gris(in), *gx = NULL, *gy = NULL, *n = NULL;
    Image *r = NULL;
    if (p && gradient_complet(p, op, &gx, &gy, &n)) r = plan_vers_image(n);
    plan_free(p);
    plan_free(gx);
    plan_free(gy);
    plan_free(n);
    if (!r) return memoire_insuffisante();
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* -------------------------------------------------------------- 1. derivee
 * Dérivée première discrète, sortie |valeur| :
 *   centre : [-1,0,1]  f'(x) = f(x+1) - f(x-1)
 *   simple : [-1,1]    f'(x) = f(x+1) - f(x)                               */
static int a_derivee(const Image *in, const Params *p, Sorties *s) {
    static const char *const AXES[] = {"x", "y", NULL};
    static const char *const MASQUES[] = {"centre", "simple", NULL};
    int axe = lire_choix(p, "axe", AXES);
    if (axe < 0) return 1;
    int masque = lire_choix(p, "masque", MASQUES);
    if (masque < 0) return 1;

    Plan *src = plan_depuis_gris(in);
    Plan *d = src ? plan_new(src->w, src->h) : NULL;
    Image *r = NULL;
    if (d) {
        int dx = axe == 0, dy = axe == 1;
        int recul = masque == 0;              /* 1 : f(x-1), 0 : f(x) */
        for (int y = 0; y < src->h; y++)
            for (int x = 0; x < src->w; x++)
                PL(d, x, y) =
                    plan_at(src, x + dx, y + dy, BORD_REPLIQUE)
                  - plan_at(src, x - dx * recul, y - dy * recul, BORD_REPLIQUE);
        r = plan_vers_image_abs(d);
    }
    plan_free(src);
    plan_free(d);
    if (!r) return memoire_insuffisante();
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ------------------------------------------- 2 à 5. roberts, prewitt, sobel,
 * isotrope : norme du gradient, voir gradient_xy() pour les masques        */
static int a_roberts(const Image *in, const Params *p, Sorties *s) {
    (void)p;
    return sortie_norme(in, s, OP_ROBERTS);
}

static int a_prewitt(const Image *in, const Params *p, Sorties *s) {
    (void)p;
    return sortie_norme(in, s, OP_PREWITT);
}

static int a_sobel(const Image *in, const Params *p, Sorties *s) {
    (void)p;
    return sortie_norme(in, s, OP_SOBEL);
}

static int a_isotrope(const Image *in, const Params *p, Sorties *s) {
    (void)p;
    return sortie_norme(in, s, OP_ISOTROPE);
}

/* ------------------------------------------------------------- 6. gradient
 * norme, gx + 128, gy + 128, direction = atan2(gy, gx) * 127/pi + 128      */
static int a_gradient(const Image *in, const Params *p, Sorties *s) {
    int op = lire_choix(p, "operateur", NOMS_OPERATEURS);
    if (op < 0) return 1;

    Plan *src = plan_depuis_gris(in), *gx = NULL, *gy = NULL, *n = NULL;
    Image *out[4] = {NULL, NULL, NULL, NULL};
    if (src && gradient_complet(src, op, &gx, &gy, &n)) {
        out[0] = plan_vers_image(n);
        out[1] = plan_vers_image_decal(gx);
        out[2] = plan_vers_image_decal(gy);
        out[3] = img_new(src->w, src->h, 1);
        if (out[3])
            for (size_t i = 0; i < (size_t)src->w * src->h; i++)
                out[3]->px[i] =
                    clamp8(atan2(gy->d[i], gx->d[i]) * 127.0 / M_PI + 128.0);
    }
    plan_free(src);
    plan_free(gx);
    plan_free(gy);
    plan_free(n);
    if (!out[0] || !out[1] || !out[2] || !out[3]) {
        for (int i = 0; i < 4; i++) img_free(out[i]);
        return memoire_insuffisante();
    }
    static const char *const NOMS[4] = {"norme", "gx", "gy", "direction"};
    for (int i = 0; i < 4; i++) sortie_ajouter(s, NOMS[i], out[i]);
    return 0;
}

/* ------------------------------------------------------- 7. seuil_gradient
 * contour (255) si |G| > seuil, sinon 0                                    */
static int a_seuil_gradient(const Image *in, const Params *p, Sorties *s) {
    int op = lire_choix(p, "operateur", NOMS_OPERATEURS);
    if (op < 0) return 1;
    int seuil;
    if (!lire_entier(p, "seuil", 60, 0, 100000, &seuil)) return 1;

    Plan *src = plan_depuis_gris(in), *gx = NULL, *gy = NULL, *n = NULL;
    Image *r = NULL;
    if (src && gradient_complet(src, op, &gx, &gy, &n))
        r = img_new(src->w, src->h, 1);
    if (r)
        for (size_t i = 0; i < (size_t)r->w * r->h; i++)
            r->px[i] = n->d[i] > seuil ? 255 : 0;
    plan_free(src);
    plan_free(gx);
    plan_free(gy);
    plan_free(n);
    if (!r) return memoire_insuffisante();
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ------------------------------------------------------------- registre
 * Pour activer un algorithme : enlevez les "//" de ses lignes (une fois sa
 * fonction écrite). Ne touchez pas à la dernière ligne {NULL, ...}.
 * ------------------------------------------------------------------------- */
static const Algo ALGOS[] = {
    {"derivee", "Dérivée discrète 1D", 5,
     "axe:enum(x/y):x:Direction|masque:enum(centre/simple):centre:Masque [-1,0,1] ou [-1,1]",
     "Valeur absolue de la dérivée selon x ou y.", a_derivee},
    {"roberts", "Gradient de Roberts", 5,
     "",
     "2 masques 2x2 (très sensible au bruit).", a_roberts},
    {"prewitt", "Gradient de Prewitt", 5,
     "",
     "Moyenneur + dérivée.", a_prewitt},
    {"sobel", "Gradient de Sobel", 5,
     "",
     "Lissage gaussien + dérivée (référence du cours).", a_sobel},
    {"isotrope", "Gradient isotrope", 5,
     "",
     "Coefficients racine de 2 au centre.", a_isotrope},
    {"gradient", "Gradient complet (Gx, Gy, norme, direction)", 5,
     "operateur:enum(sobel/prewitt/roberts/isotrope):sobel:Opérateur",
     "Toutes les composantes du gradient.", a_gradient},
    {"seuil_gradient", "Seuillage du gradient", 5,
     "operateur:enum(sobel/prewitt/roberts/isotrope):sobel:Opérateur|seuil:int:60:Seuil",
     "Contour si |G| > seuil.", a_seuil_gradient},
//  {"canny", "Détecteur de Canny", 5,
//   "sigma:float:1.4:Sigma du lissage|seuil_bas:int:30:Seuil bas|seuil_haut:int:80:Seuil haut",
//   "Lissage, gradient, non-maxima, hystérésis : contours fins.", a_canny},
//  {"laplacien", "Laplacien", 5,
//   "masque:enum(4/8):4:Masque 4 ou 8 voisins|affichage:enum(decale/absolu):decale:Affichage",
//   "Dérivée seconde (décalée de +128).", a_laplacien},
//  {"passage_zero", "Passages par zéro du Laplacien", 5,
//   "masque:enum(4/8):4:Masque|seuil:int:20:Seuil d'amplitude",
//   "Contours = changements de signe.", a_passage_zero},
//  {"log", "Laplacien de gaussienne (LoG / Marr-Hildreth)", 5,
//   "sigma:float:2.0:Sigma|seuil:float:2:Seuil d'amplitude",
//   "Lissage puis Laplacien puis passages par zéro.", a_log},
//  {"hough_droites", "Transformée de Hough : droites", 5,
//   "votes_min:int:50:Votes minimum|max_droites:int:10:Nombre max de droites|seuil_contour:int:100:Seuil Sobel (si image non binaire)",
//   "Accumulateur (rho, theta), droites dessinées en rouge.", a_hough_droites},
//  {"hough_cercles", "Transformée de Hough : cercles", 5,
//   "rmin:int:10:Rayon min|rmax:int:40:Rayon max|taux_votes:float:0.4:Part du cercle minimum (0-1)|max_cercles:int:5:Nombre max de cercles|seuil_contour:int:100:Seuil Sobel (si image non binaire)",
//   "Accumulateur (a, b, r), cercles dessinés en rouge.", a_hough_cercles},
//  {"fermeture_contours", "Fermeture des contours (meilleur chemin)", 7,
//   "seuil:int:80:Seuil du gradient|longueur_max:int:15:Longueur max du chemin",
//   "Prolonge les extrémités en suivant le gradient maximum.", a_fermeture_contours},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};

const Lot LOT5 = {5, "Détection de contours", ALGOS, NB_ELEM(ALGOS) - 1};
