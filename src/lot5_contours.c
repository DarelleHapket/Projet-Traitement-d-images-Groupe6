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
 *  [x]  8. canny                  Détecteur de Canny (chap. 5)
 *          Lissage, gradient, non-maxima, hystérésis : contours fins.
 *          paramètres : sigma:float:1.4:Sigma du lissage|seuil_bas:int:30:Seuil bas|seuil_haut:int:80:Seuil haut
 *  [x]  9. laplacien              Laplacien (chap. 5)
 *          Dérivée seconde (décalée de +128).
 *          paramètres : masque:enum(4/8):4:Masque 4 ou 8 voisins|affichage:enum(decale/absolu):decale:Affichage
 *  [x] 10. passage_zero           Passages par zéro du Laplacien (chap. 5)
 *          Contours = changements de signe.
 *          paramètres : masque:enum(4/8):4:Masque|seuil:int:20:Seuil d'amplitude
 *  [x] 11. log                    Laplacien de gaussienne (LoG / Marr-Hildreth) (chap. 5)
 *          Lissage puis Laplacien puis passages par zéro.
 *          paramètres : sigma:float:2.0:Sigma|seuil:float:2:Seuil d'amplitude
 *  [x] 12. hough_droites          Transformée de Hough : droites (chap. 5)
 *          Accumulateur (rho, theta), droites dessinées en rouge.
 *          paramètres : votes_min:int:50:Votes minimum|max_droites:int:10:Nombre max de droites|seuil_contour:int:100:Seuil Sobel (si image non binaire)
 *  [x] 13. hough_cercles          Transformée de Hough : cercles (chap. 5)
 *          Accumulateur (a, b, r), cercles dessinés en rouge.
 *          paramètres : rmin:int:10:Rayon min|rmax:int:40:Rayon max|taux_votes:float:0.4:Part du cercle minimum (0-1)|max_cercles:int:5:Nombre max de cercles|seuil_contour:int:100:Seuil Sobel (si image non binaire)
 *  [x] 14. fermeture_contours     Fermeture des contours (meilleur chemin) (chap. 7)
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

/* Tolérance des comparaisons entre réels (bruit d'arrondi des convolutions) */
#define EPS 1e-9
#define SIGMA_MAX 50.0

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

/* Réel dans ]mini, maxi] (ou [mini, maxi] si mini_inclus) ; accepte « 1,5 »
 * comme « 1.5 » */
static int lire_reel(const Params *p, const char *nom, double def,
                     double mini, int mini_inclus, double maxi, double *v) {
    const char *t = par_str(p, nom, "");
    double x = def;
    if (*t) {
        char tmp[64], *fin;
        if (strlen(t) >= sizeof tmp) {
            erreur("%s : valeur trop longue", nom);
            return 0;
        }
        strcpy(tmp, t);
        for (char *c = tmp; *c; c++) if (*c == ',') *c = '.';
        x = strtod(tmp, &fin);
        if (fin == tmp || *fin) {
            erreur("%s : nombre attendu (reçu « %s »)", nom, t);
            return 0;
        }
    }
    if (!isfinite(x) || x < mini || (x == mini && !mini_inclus) || x > maxi) {
        erreur("%s doit être %s %g et <= %g",
               nom, mini_inclus ? ">=" : ">", mini, maxi);
        return 0;
    }
    *v = x;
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

/* ================================================ suppression des non-maxima
 * Un pixel n'est conservé que si sa norme est maximale dans la direction du
 * gradient (arrondie à 0, 45, 90 ou 135 degrés). Les égalités sont départagées
 * (« > » d'un côté, « >= » de l'autre) pour obtenir des contours de 1 pixel.
 * Renvoie un plan contenant la norme des maxima et 0 ailleurs.              */
static Plan *non_maxima(const Plan *gx, const Plan *gy, const Plan *norme) {
    Plan *r = plan_new(norme->w, norme->h);
    if (!r) return NULL;
    const double t = tan(M_PI / 8);           /* limite à 22,5 degrés */
    for (int y = 0; y < r->h; y++)
        for (int x = 0; x < r->w; x++) {
            double m = PL(norme, x, y);
            if (m <= EPS) continue;
            double a = PL(gx, x, y), b = PL(gy, x, y);
            int dx, dy;
            if (fabs(b) <= t * fabs(a))      { dx = 1; dy = 0; }   /*   0° */
            else if (fabs(a) <= t * fabs(b)) { dx = 0; dy = 1; }   /*  90° */
            else if (a * b > 0)              { dx = 1; dy = 1; }   /*  45° */
            else                             { dx = -1; dy = 1; }  /* 135° */
            double avant = plan_at(norme, x - dx, y - dy, BORD_ZERO);
            double apres = plan_at(norme, x + dx, y + dy, BORD_ZERO);
            if (m > avant + EPS && m >= apres - EPS) PL(r, x, y) = m;
        }
    return r;
}

/* Hystérésis : part des pixels >= haut et propage en 8-connexité à travers
 * les pixels >= bas. Les pixels nuls (non-maxima supprimés) sont ignorés.  */
static Image *hysteresis(const Plan *m, double bas, double haut) {
    size_t n = (size_t)m->w * m->h;
    Image *r = img_new(m->w, m->h, 1);
    size_t *pile = malloc(n * sizeof *pile);  /* chaque pixel empilé 1 fois */
    if (!r || !pile) {
        img_free(r);
        free(pile);
        return NULL;
    }
    size_t sommet = 0;
    for (size_t i = 0; i < n; i++)
        if (m->d[i] > 0 && m->d[i] >= haut - EPS) {
            r->px[i] = 255;
            pile[sommet++] = i;
        }
    while (sommet) {
        size_t i = pile[--sommet];
        int x = (int)(i % (size_t)m->w), y = (int)(i / (size_t)m->w);
        for (int dy = -1; dy <= 1; dy++)
            for (int dx = -1; dx <= 1; dx++) {
                int u = x + dx, v = y + dy;
                if (u < 0 || v < 0 || u >= m->w || v >= m->h) continue;
                size_t j = (size_t)v * m->w + u;
                if (!r->px[j] && m->d[j] > 0 && m->d[j] >= bas - EPS) {
                    r->px[j] = 255;
                    pile[sommet++] = j;
                }
            }
    }
    free(pile);
    return r;
}

/* Lissage gaussien avec la taille 2*ceil(3 sigma) + 1 */
static Plan *lisser(const Plan *p, double sigma) {
    return plan_gaussien(p, 2 * (int)ceil(3 * sigma) + 1, sigma);
}

/* ---------------------------------------------------------------- 8. canny
 * (1) lissage gaussien ; (2) Sobel ; (3) non-maxima ; (4) hystérésis       */
static int a_canny(const Image *in, const Params *p, Sorties *s) {
    double sigma;
    int bas, haut;
    if (!lire_reel(p, "sigma", 1.4, 0, 0, SIGMA_MAX, &sigma)) return 1;
    if (!lire_entier(p, "seuil_bas", 30, 0, 100000, &bas)) return 1;
    if (!lire_entier(p, "seuil_haut", 80, 0, 100000, &haut)) return 1;
    if (bas > haut) {
        erreur("seuil_bas (%d) doit être <= seuil_haut (%d)", bas, haut);
        return 1;
    }

    Plan *src = plan_depuis_gris(in);
    Plan *lisse = src ? lisser(src, sigma) : NULL;
    Plan *gx = NULL, *gy = NULL, *n = NULL, *fin = NULL;
    Image *r = NULL, *vn = NULL;
    if (lisse && gradient_complet(lisse, OP_SOBEL, &gx, &gy, &n)) {
        fin = non_maxima(gx, gy, n);
        if (fin) r = hysteresis(fin, bas, haut);
        vn = plan_vers_image(n);
    }
    plan_free(src);
    plan_free(lisse);
    plan_free(gx);
    plan_free(gy);
    plan_free(n);
    plan_free(fin);
    if (!r || !vn) {
        img_free(r);
        img_free(vn);
        return memoire_insuffisante();
    }
    sortie_ajouter(s, "resultat", r);
    sortie_ajouter(s, "norme_gradient", vn);
    return 0;
}

/* ================================================================ Laplacien
 * 4 voisins [[0,1,0],[1,-4,1],[0,1,0]] ; 8 voisins [[1,1,1],[1,-8,1],[1,1,1]] */
static Plan *plan_laplacien(const Plan *p, int voisins) {
    static const double k4[9] = {0, 1, 0, 1, -4, 1, 0, 1, 0};
    static const double k8[9] = {1, 1, 1, 1, -8, 1, 1, 1, 1};
    return plan_convoluer(p, voisins == 8 ? k8 : k4, 3, 3, BORD_REPLIQUE);
}

/* Passages par zéro : le pixel (valeur u) est un contour si un voisin (droite,
 * bas ou diagonales vers le bas, valeur v) est de signe opposé et
 * |v - u| > seuil.                                                          */
static Image *passages_zero(const Plan *l, double seuil) {
    static const int DX[4] = {1, 0, 1, -1}, DY[4] = {0, 1, 1, 1};
    Image *r = img_new(l->w, l->h, 1);
    if (!r) return NULL;
    for (int y = 0; y < l->h; y++)
        for (int x = 0; x < l->w; x++) {
            double u = PL(l, x, y);
            for (int k = 0; k < 4; k++) {
                int i = x + DX[k], j = y + DY[k];
                if (i < 0 || i >= l->w || j >= l->h) continue;
                double v = PL(l, i, j);
                int opposes = (u > EPS && v < -EPS) || (u < -EPS && v > EPS);
                if (opposes && fabs(v - u) > seuil) {
                    PIX(r, x, y, 0) = 255;
                    break;
                }
            }
        }
    return r;
}

static const char *const MASQUES_LAPLACIEN[] = {"4", "8", NULL};

/* ------------------------------------------------------------ 9. laplacien
 * Dérivée seconde, affichée décalée de +128 ou en valeur absolue           */
static int a_laplacien(const Image *in, const Params *p, Sorties *s) {
    static const char *const AFFICHAGES[] = {"decale", "absolu", NULL};
    int masque = lire_choix(p, "masque", MASQUES_LAPLACIEN);
    if (masque < 0) return 1;
    int affichage = lire_choix(p, "affichage", AFFICHAGES);
    if (affichage < 0) return 1;

    Plan *src = plan_depuis_gris(in);
    Plan *l = src ? plan_laplacien(src, masque ? 8 : 4) : NULL;
    Image *r = NULL;
    if (l) r = affichage ? plan_vers_image_abs(l) : plan_vers_image_decal(l);
    plan_free(src);
    plan_free(l);
    if (!r) return memoire_insuffisante();
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* -------------------------------------------------------- 10. passage_zero */
static int a_passage_zero(const Image *in, const Params *p, Sorties *s) {
    int masque = lire_choix(p, "masque", MASQUES_LAPLACIEN);
    if (masque < 0) return 1;
    int seuil;
    if (!lire_entier(p, "seuil", 20, 0, 100000, &seuil)) return 1;

    Plan *src = plan_depuis_gris(in);
    Plan *l = src ? plan_laplacien(src, masque ? 8 : 4) : NULL;
    Image *r = l ? passages_zero(l, seuil) : NULL;
    plan_free(src);
    plan_free(l);
    if (!r) return memoire_insuffisante();
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ----------------------------------------------------------------- 11. log
 * Marr-Hildreth : lissage gaussien, Laplacien 4 voisins, passages par zéro */
static int a_log(const Image *in, const Params *p, Sorties *s) {
    double sigma, seuil;
    if (!lire_reel(p, "sigma", 2.0, 0, 0, SIGMA_MAX, &sigma)) return 1;
    if (!lire_reel(p, "seuil", 2.0, 0, 1, 100000, &seuil)) return 1;

    Plan *src = plan_depuis_gris(in);
    Plan *lisse = src ? lisser(src, sigma) : NULL;
    Plan *l = lisse ? plan_laplacien(lisse, 4) : NULL;
    Image *r = l ? passages_zero(l, seuil) : NULL;
    Image *vl = l ? plan_vers_image_decal(l) : NULL;
    plan_free(src);
    plan_free(lisse);
    plan_free(l);
    if (!r || !vl) {
        img_free(r);
        img_free(vl);
        return memoire_insuffisante();
    }
    sortie_ajouter(s, "resultat", r);
    sortie_ajouter(s, "laplacien_gaussienne", vl);
    return 0;
}

/* ============================================================ outils Hough */

typedef struct { int x, y; } Point;

/* Carte de contours 0/255 : l'image grise telle quelle si elle est déjà
 * binaire, sinon |Sobel| >= seuil                                          */
static Image *carte_contours(const Image *in, int seuil) {
    Image *g = img_gris(in);
    if (!g) return NULL;
    size_t n = (size_t)g->w * g->h, i = 0;
    while (i < n && (g->px[i] == 0 || g->px[i] == 255)) i++;
    if (i == n) return g;

    Plan *src = plan_depuis_image(g, 0), *gx = NULL, *gy = NULL, *m = NULL;
    int ok = src && gradient_complet(src, OP_SOBEL, &gx, &gy, &m);
    if (ok)
        for (i = 0; i < n; i++) g->px[i] = m->d[i] >= seuil - EPS ? 255 : 0;
    plan_free(src);
    plan_free(gx);
    plan_free(gy);
    plan_free(m);
    if (!ok) {
        img_free(g);
        return NULL;
    }
    return g;
}

/* Liste des pixels à 255 ; *nb reçoit leur nombre. NULL si mémoire pleine  */
static Point *points_contour(const Image *c, size_t *nb) {
    size_t n = (size_t)c->w * c->h, k = 0;
    for (size_t i = 0; i < n; i++) k += c->px[i] == 255;
    Point *pts = malloc((k ? k : 1) * sizeof *pts);
    if (!pts) return NULL;
    k = 0;
    for (int y = 0; y < c->h; y++)
        for (int x = 0; x < c->w; x++)
            if (PIX(c, x, y, 0) == 255) {
                pts[k].x = x;
                pts[k].y = y;
                k++;
            }
    *nb = k;
    return pts;
}

/* Copie couleur de l'image, pour y dessiner en rouge */
static Image *en_couleur(const Image *in) {
    if (in->c == 3) return img_copy(in);
    Image *r = img_new(in->w, in->h, 3);
    if (!r) return NULL;
    for (size_t i = 0; i < (size_t)in->w * in->h; i++)
        r->px[3 * i] = r->px[3 * i + 1] = r->px[3 * i + 2] = in->px[i];
    return r;
}

static void point_rouge(Image *im, int x, int y) {
    if (x < 0 || y < 0 || x >= im->w || y >= im->h) return;
    PIX(im, x, y, 0) = 255;
    PIX(im, x, y, 1) = 0;
    PIX(im, x, y, 2) = 0;
}

/* ------------------------------------------------------- 12. hough_droites
 * Chaque point de contour vote pour rho = x cos(theta) + y sin(theta),
 * theta de 0 à 179 degrés. L'accumulateur a 180 colonnes (theta) et
 * 2 D + 1 lignes (rho de -D à D, D = diagonale de l'image).                */
#define NB_THETA 180
#define VOIS_THETA 10          /* voisinage effacé autour d'un pic (degrés) */
#define VOIS_RHO 10            /* idem (pixels)                             */

static void effacer_pic(long *acc, int nrho, int theta, int rho) {
    int diag = nrho / 2;
    for (int dt = -VOIS_THETA; dt <= VOIS_THETA; dt++)
        for (int dr = -VOIS_RHO; dr <= VOIS_RHO; dr++) {
            int t = theta + dt, r = rho + dr;
            /* (theta + 180, rho) et (theta, -rho) désignent la même droite */
            if (t < 0 || t >= NB_THETA) {
                t += t < 0 ? NB_THETA : -NB_THETA;
                r = 2 * diag - r;
            }
            if (r >= 0 && r < nrho) acc[(size_t)r * NB_THETA + t] = 0;
        }
}

static void tracer_droite(Image *im, double rho, double c, double s) {
    if (fabs(s) >= fabs(c)) {              /* plutôt horizontale : y(x) */
        for (int x = 0; x < im->w; x++) {
            double y = (rho - x * c) / s;
            if (y > -1 && y < im->h) point_rouge(im, x, (int)lround(y));
        }
    } else {                               /* plutôt verticale : x(y)   */
        for (int y = 0; y < im->h; y++) {
            double x = (rho - y * s) / c;
            if (x > -1 && x < im->w) point_rouge(im, (int)lround(x), y);
        }
    }
}

static int a_hough_droites(const Image *in, const Params *p, Sorties *s) {
    int votes_min, max_droites, seuil;
    if (!lire_entier(p, "votes_min", 50, 1, 100000000, &votes_min)) return 1;
    if (!lire_entier(p, "max_droites", 10, 1, 1000, &max_droites)) return 1;
    if (!lire_entier(p, "seuil_contour", 100, 1, 100000, &seuil)) return 1;

    int diag = (int)ceil(hypot(in->w - 1, in->h - 1));
    int nrho = 2 * diag + 1;
    Image *contours = carte_contours(in, seuil);
    size_t nb = 0;
    Point *pts = contours ? points_contour(contours, &nb) : NULL;
    long *acc = calloc((size_t)nrho * NB_THETA, sizeof *acc);
    Image *droites = en_couleur(in);
    Image *vacc = img_new(NB_THETA, nrho, 1);
    int rc = 1;

    if (!contours || !pts || !acc || !droites || !vacc) {
        memoire_insuffisante();
        goto fin;
    }

    double cs[NB_THETA], sn[NB_THETA];
    for (int t = 0; t < NB_THETA; t++) {
        cs[t] = cos(t * M_PI / 180);
        sn[t] = sin(t * M_PI / 180);
    }
    for (size_t i = 0; i < nb; i++)
        for (int t = 0; t < NB_THETA; t++) {
            long r = lround(pts[i].x * cs[t] + pts[i].y * sn[t]) + diag;
            acc[(size_t)r * NB_THETA + t]++;
        }

    /* image de l'accumulateur, normalisée AVANT l'effacement des pics */
    size_t taille = (size_t)nrho * NB_THETA;
    long maxi = 1;
    for (size_t i = 0; i < taille; i++)
        if (acc[i] > maxi) maxi = acc[i];
    for (size_t i = 0; i < taille; i++)
        vacc->px[i] = clamp8(255.0 * acc[i] / maxi);

    int trouvees = 0;
    while (trouvees < max_droites) {
        size_t best = 0;
        for (size_t i = 1; i < taille; i++)
            if (acc[i] > acc[best]) best = i;
        if (acc[best] < votes_min) break;
        int t = (int)(best % NB_THETA), r = (int)(best / NB_THETA);
        printf("  Droite %d : theta = %d deg, rho = %d, votes = %ld\n",
               trouvees + 1, t, r - diag, acc[best]);
        tracer_droite(droites, r - diag, cs[t], sn[t]);
        effacer_pic(acc, nrho, t, r);
        trouvees++;
    }
    printf("  %d droite(s) détectée(s)\n", trouvees);

    sortie_ajouter(s, "droites", droites);
    sortie_ajouter(s, "accumulateur", vacc);
    sortie_ajouter(s, "contours_utilises", contours);
    droites = vacc = contours = NULL;       /* appartiennent aux sorties */
    rc = 0;
fin:
    img_free(contours);
    img_free(droites);
    img_free(vacc);
    free(pts);
    free(acc);
    return rc;
}

/* ------------------------------------------------------- 13. hough_cercles
 * (x - a)² + (y - b)² = r². Chaque point de contour vote pour les centres
 * (a, b) situés à la distance r de lui. Couverture = votes / nombre de pixels
 * du cercle de rayon r. L'accumulateur 3D est calculé tranche par tranche
 * (un plan (a, b) par rayon) : seules les cases >= taux_votes sont gardées.
 * Les centres sont cherchés à l'intérieur de l'image.                       */
typedef struct {
    int a, b, r, votes;
    double taux;
    int pris;                               /* déjà rattaché à un cercle */
} Cercle;

static int comparer_points(const void *u, const void *v) {
    const Point *p = u, *q = v;
    if (p->y != q->y) return p->y - q->y;
    return p->x - q->x;
}

/* Pixels (sans doublon) du cercle de rayon r centré en (0,0), tracé par
 * l'algorithme du point milieu. NULL si mémoire insuffisante.              */
static Point *pixels_cercle(int r, size_t *nb) {
    Point *t = malloc(((size_t)r + 1) * 8 * sizeof *t);
    if (!t) return NULL;
    size_t n = 0;
    int x = r, y = 0, err = 1 - r;
    while (x >= y) {
        const Point oct[8] = {{x, y}, {y, x}, {-y, x}, {-x, y},
                              {-x, -y}, {-y, -x}, {y, -x}, {x, -y}};
        for (int k = 0; k < 8; k++) t[n++] = oct[k];
        y++;
        if (err < 0) {
            err += 2 * y + 1;
        } else {
            x--;
            err += 2 * (y - x) + 1;
        }
    }
    qsort(t, n, sizeof *t, comparer_points);
    size_t u = 1;
    for (size_t i = 1; i < n; i++)
        if (comparer_points(&t[i], &t[u - 1])) t[u++] = t[i];
    *nb = u;
    return t;
}

/* Tri : meilleure couverture d'abord, puis ordre fixe (résultat reproductible) */
static int comparer_cercles(const void *u, const void *v) {
    const Cercle *p = u, *q = v;
    if (p->taux != q->taux) return p->taux < q->taux ? 1 : -1;
    if (p->votes != q->votes) return q->votes - p->votes;
    if (p->r != q->r) return p->r - q->r;
    if (p->b != q->b) return p->b - q->b;
    return p->a - q->a;
}

/* Deux candidats décrivent-ils le même cercle ? */
static int meme_cercle(const Cercle *c, int a, int b, int r) {
    double d0 = r / 5.0 > 5 ? r / 5.0 : 5;
    return hypot(c->a - a, c->b - b) <= d0 && abs(c->r - r) <= d0;
}

static void tracer_cercle(Image *im, int a, int b, int r) {
    size_t n;
    Point *t = pixels_cercle(r, &n);
    if (!t) return;
    for (size_t i = 0; i < n; i++) point_rouge(im, a + t[i].x, b + t[i].y);
    free(t);
}

/* Ajoute à la liste les centres de rayon r dont la couverture atteint taux.
 * acc est un tableau de travail w x h. Renvoie 0 si mémoire insuffisante.  */
static int voter_rayon(int r, const Point *pts, size_t nb, int w, int h,
                       int *acc, double taux, Cercle **liste,
                       size_t *n, size_t *cap) {
    size_t np;
    Point *cercle = pixels_cercle(r, &np);
    if (!cercle) return 0;
    memset(acc, 0, (size_t)w * h * sizeof *acc);
    for (size_t i = 0; i < nb; i++)
        for (size_t k = 0; k < np; k++) {
            int a = pts[i].x - cercle[k].x, b = pts[i].y - cercle[k].y;
            if (a >= 0 && b >= 0 && a < w && b < h) acc[(size_t)b * w + a]++;
        }
    free(cercle);

    for (int b = 0; b < h; b++)
        for (int a = 0; a < w; a++) {
            int v = acc[(size_t)b * w + a];
            double t = (double)v / np;
            if (v == 0 || t < taux - EPS) continue;
            if (*n == *cap) {
                size_t nc = *cap ? 2 * *cap : 256;
                Cercle *nl = realloc(*liste, nc * sizeof *nl);
                if (!nl) return 0;
                *liste = nl;
                *cap = nc;
            }
            (*liste)[(*n)++] = (Cercle){a, b, r, v, t, 0};
        }
    return 1;
}

static int a_hough_cercles(const Image *in, const Params *p, Sorties *s) {
    int rmin, rmax, max_cercles, seuil;
    double taux;
    if (!lire_entier(p, "rmin", 10, 1, 10000, &rmin)) return 1;
    if (!lire_entier(p, "rmax", 40, 1, 10000, &rmax)) return 1;
    if (!lire_reel(p, "taux_votes", 0.4, 0, 0, 1, &taux)) return 1;
    if (!lire_entier(p, "max_cercles", 5, 1, 1000, &max_cercles)) return 1;
    if (!lire_entier(p, "seuil_contour", 100, 1, 100000, &seuil)) return 1;
    if (rmin > rmax) {
        erreur("rmin (%d) doit être <= rmax (%d)", rmin, rmax);
        return 1;
    }
    /* au-delà de la diagonale, aucun centre de l'image ne peut convenir */
    int diag = (int)ceil(hypot(in->w, in->h));
    if (rmax > diag) rmax = diag;

    Image *contours = carte_contours(in, seuil);
    size_t nb = 0, n = 0, cap = 0;
    Point *pts = contours ? points_contour(contours, &nb) : NULL;
    int *acc = malloc((size_t)in->w * in->h * sizeof *acc);
    Image *dessin = en_couleur(in);
    Cercle *liste = NULL;
    int rc = 1, trouves = 0;

    if (!contours || !pts || !acc || !dessin) {
        memoire_insuffisante();
        goto fin;
    }
    for (int r = rmin; r <= rmax && nb; r++)
        if (!voter_rayon(r, pts, nb, in->w, in->h, acc, taux,
                         &liste, &n, &cap)) {
            memoire_insuffisante();
            goto fin;
        }
    if (n) qsort(liste, n, sizeof *liste, comparer_cercles);

    for (size_t i = 0; i < n && trouves < max_cercles; i++) {
        if (liste[i].pris) continue;
        const Cercle pic = liste[i];
        /* Un contour épais donne plusieurs candidats presque ex aequo :
         * on prend leur barycentre pour estimer le centre et le rayon. */
        double sa = 0, sb = 0, sr = 0;
        int k = 0;
        for (size_t j = i; j < n && liste[j].taux >= pic.taux - 0.02; j++)
            if (!liste[j].pris && meme_cercle(&liste[j], pic.a, pic.b, pic.r)) {
                sa += liste[j].a;
                sb += liste[j].b;
                sr += liste[j].r;
                k++;
            }
        int a = (int)lround(sa / k), b = (int)lround(sb / k);
        int r = (int)lround(sr / k);
        for (size_t j = i; j < n; j++)
            if (meme_cercle(&liste[j], a, b, r) ||
                meme_cercle(&liste[j], pic.a, pic.b, pic.r))
                liste[j].pris = 1;
        printf("  Cercle %d : centre (%d, %d), rayon %d, couverture %.0f %%\n",
               trouves + 1, a, b, r, 100 * pic.taux);
        tracer_cercle(dessin, a, b, r);
        trouves++;
    }
    printf("  %d cercle(s) détecté(s)\n", trouves);
    sortie_ajouter(s, "cercles", dessin);
    dessin = NULL;
    rc = 0;
fin:
    img_free(contours);
    img_free(dessin);
    free(pts);
    free(acc);
    free(liste);
    return rc;
}

/* -------------------------------------------------- 14. fermeture_contours
 * Contours fins (non-maxima de Sobel > seuil). Depuis chaque extrémité
 * (pixel à 1 seul voisin), on avance vers le voisin de plus forte norme de
 * gradient, pendant au plus longueur_max pixels. Le chemin n'est conservé que
 * s'il rejoint un autre contour.                                            */
#define VOIS_LOCAL 5   /* pixels du contour de départ qui ne comptent pas */

/* Directions des 8 voisins, dans l'ordre circulaire */
static const int D8X[8] = {1, 1, 0, -1, -1, -1, 0, 1};
static const int D8Y[8] = {0, 1, 1, 1, 0, -1, -1, -1};

static int dedans(const Image *im, int x, int y) {
    return x >= 0 && y >= 0 && x < im->w && y < im->h;
}

/* Nombre de voisins allumés ; *dir reçoit la direction de l'un d'eux */
static int voisins_contour(const Image *c, int x, int y, int *dir) {
    int n = 0;
    for (int d = 0; d < 8; d++) {
        int u = x + D8X[d], v = y + D8Y[d];
        if (dedans(c, u, v) && PIX(c, u, v, 0)) {
            n++;
            *dir = d;
        }
    }
    return n;
}

/* Marque avec « jeton » le départ et les pixels du même contour situés à au
 * plus VOIS_LOCAL pas de lui (parcours en largeur). file : (2V+1)² cases.  */
static void marquer_local(const Image *c, size_t depart, int *marque,
                          int jeton, size_t *file) {
    size_t tete = 0, queue = 0;
    file[queue++] = depart;
    marque[depart] = jeton;
    for (int pas = 0; pas < VOIS_LOCAL; pas++) {
        size_t fin = queue;
        while (tete < fin) {
            size_t i = file[tete++];
            int x = (int)(i % (size_t)c->w), y = (int)(i / (size_t)c->w);
            for (int d = 0; d < 8; d++) {
                int u = x + D8X[d], v = y + D8Y[d];
                if (!dedans(c, u, v) || !PIX(c, u, v, 0)) continue;
                size_t j = (size_t)v * c->w + u;
                if (marque[j] != jeton) {
                    marque[j] = jeton;
                    file[queue++] = j;
                }
            }
        }
    }
}

/* Le pixel (x,y) touche-t-il un contour qui n'est ni le voisinage du départ
 * ni le chemin en cours (tous deux marqués « jeton ») ?                    */
static int rejoint(const Image *c, int x, int y, const int *marque, int jeton) {
    for (int d = 0; d < 8; d++) {
        int u = x + D8X[d], v = y + D8Y[d];
        if (dedans(c, u, v) && PIX(c, u, v, 0) &&
            marque[(size_t)v * c->w + u] != jeton)
            return 1;
    }
    return 0;
}

/* Suit le meilleur chemin depuis (x,y) dans la direction dir. Renvoie la
 * longueur du chemin s'il rejoint un contour, 0 sinon.                     */
static int suivre_chemin(const Image *c, const Plan *norme, int x, int y,
                         int dir, int longueur_max, int *marque, int jeton,
                         size_t *chemin) {
    /* en avant : tout droit (préféré en cas d'égalité), puis à ±45 degrés */
    static const int TOURNER[3] = {0, -1, 1};
    for (int l = 0; l < longueur_max; l++) {
        double meilleur = EPS;
        int choix = -1;
        for (int k = 0; k < 3; k++) {
            int d = (dir + TOURNER[k] + 8) % 8;
            int u = x + D8X[d], v = y + D8Y[d];
            if (!dedans(c, u, v) || marque[(size_t)v * c->w + u] == jeton)
                continue;
            if (PL(norme, u, v) > meilleur + EPS) {
                meilleur = PL(norme, u, v);
                choix = d;
            }
        }
        if (choix < 0) return 0;              /* zone plate ou bord */
        dir = choix;
        x += D8X[dir];
        y += D8Y[dir];
        size_t i = (size_t)y * c->w + x;
        if (PIX(c, x, y, 0)) return l;        /* arrivé sur un contour */
        chemin[l] = i;
        marque[i] = jeton;
        if (rejoint(c, x, y, marque, jeton)) return l + 1;
    }
    return 0;
}

static int a_fermeture_contours(const Image *in, const Params *p, Sorties *s) {
    int seuil, longueur_max;
    if (!lire_entier(p, "seuil", 80, 0, 100000, &seuil)) return 1;
    if (!lire_entier(p, "longueur_max", 15, 1, 100000, &longueur_max)) return 1;

    size_t n = (size_t)in->w * in->h;
    if ((size_t)longueur_max > n) longueur_max = (int)n;

    Plan *src = plan_depuis_gris(in), *gx = NULL, *gy = NULL, *m = NULL;
    Plan *fins = NULL;
    if (src && gradient_complet(src, OP_SOBEL, &gx, &gy, &m))
        fins = non_maxima(gx, gy, m);

    Image *avant = img_new(in->w, in->h, 1), *res = NULL, *vis = NULL;
    int *marque = calloc(n, sizeof *marque);
    size_t *chemin = malloc((size_t)longueur_max * sizeof *chemin);
    size_t file[(2 * VOIS_LOCAL + 1) * (2 * VOIS_LOCAL + 1)];
    int rc = 1;

    if (!fins || !avant || !marque || !chemin) {
        memoire_insuffisante();
        goto fin;
    }
    for (size_t i = 0; i < n; i++)
        avant->px[i] = fins->d[i] > seuil ? 255 : 0;
    res = img_copy(avant);
    vis = en_couleur(avant);
    if (!res || !vis) {
        memoire_insuffisante();
        goto fin;
    }

    int extremites = 0, fermes = 0, ajoutes = 0, jeton = 0;
    for (int y = 0; y < in->h; y++)
        for (int x = 0; x < in->w; x++) {
            int vers = 0;
            if (!PIX(avant, x, y, 0) || voisins_contour(avant, x, y, &vers) != 1)
                continue;
            extremites++;
            /* déjà raccordée par un chemin précédent ? */
            if (voisins_contour(res, x, y, &vers) != 1) continue;
            jeton++;
            marquer_local(res, (size_t)y * in->w + x, marque, jeton, file);
            /* « en avançant » : à l'opposé de l'unique voisin */
            int l = suivre_chemin(res, m, x, y, (vers + 4) % 8, longueur_max,
                                  marque, jeton, chemin);
            if (l <= 0) continue;
            fermes++;
            for (int k = 0; k < l; k++) {
                size_t i = chemin[k];
                res->px[i] = 255;
                point_rouge(vis, (int)(i % (size_t)in->w),
                                 (int)(i / (size_t)in->w));
                ajoutes++;
            }
        }
    printf("  %d extrémité(s), %d chemin(s) ajouté(s), %d pixel(s) ajouté(s)\n",
           extremites, fermes, ajoutes);

    sortie_ajouter(s, "resultat", res);
    sortie_ajouter(s, "visualisation", vis);
    sortie_ajouter(s, "avant_fermeture", avant);
    res = vis = avant = NULL;               /* appartiennent aux sorties */
    rc = 0;
fin:
    plan_free(src);
    plan_free(gx);
    plan_free(gy);
    plan_free(m);
    plan_free(fins);
    img_free(avant);
    img_free(res);
    img_free(vis);
    free(marque);
    free(chemin);
    return rc;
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
    {"canny", "Détecteur de Canny", 5,
     "sigma:float:1.4:Sigma du lissage|seuil_bas:int:30:Seuil bas|seuil_haut:int:80:Seuil haut",
     "Lissage, gradient, non-maxima, hystérésis : contours fins.", a_canny},
    {"laplacien", "Laplacien", 5,
     "masque:enum(4/8):4:Masque 4 ou 8 voisins|affichage:enum(decale/absolu):decale:Affichage",
     "Dérivée seconde (décalée de +128).", a_laplacien},
    {"passage_zero", "Passages par zéro du Laplacien", 5,
     "masque:enum(4/8):4:Masque|seuil:int:20:Seuil d'amplitude",
     "Contours = changements de signe.", a_passage_zero},
    {"log", "Laplacien de gaussienne (LoG / Marr-Hildreth)", 5,
     "sigma:float:2.0:Sigma|seuil:float:2:Seuil d'amplitude",
     "Lissage puis Laplacien puis passages par zéro.", a_log},
    {"hough_droites", "Transformée de Hough : droites", 5,
     "votes_min:int:50:Votes minimum|max_droites:int:10:Nombre max de droites|seuil_contour:int:100:Seuil Sobel (si image non binaire)",
     "Accumulateur (rho, theta), droites dessinées en rouge.", a_hough_droites},
    {"hough_cercles", "Transformée de Hough : cercles", 5,
     "rmin:int:10:Rayon min|rmax:int:40:Rayon max|taux_votes:float:0.4:Part du cercle minimum (0-1)|max_cercles:int:5:Nombre max de cercles|seuil_contour:int:100:Seuil Sobel (si image non binaire)",
     "Accumulateur (a, b, r), cercles dessinés en rouge.", a_hough_cercles},
    {"fermeture_contours", "Fermeture des contours (meilleur chemin)", 7,
     "seuil:int:80:Seuil du gradient|longueur_max:int:15:Longueur max du chemin",
     "Prolonge les extrémités en suivant le gradient maximum.", a_fermeture_contours},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};

const Lot LOT5 = {5, "Détection de contours", ALGOS, NB_ELEM(ALGOS) - 1};
