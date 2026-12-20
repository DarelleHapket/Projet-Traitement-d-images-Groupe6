/* ===========================================================================
 * LOT 4 — Transformée de Fourier, filtrage fréquentiel, seuillage, k-moyennes
 * Chapitres 4 et 6 du cours
 * Responsable : Darelle Hapket (branche lot4)
 * ========================================================================= */
#include "algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* ===========================================================================
 * TRAVAIL À FAIRE : écrire les 14 algorithmes ci-dessous.
 * Les spécifications détaillées (formules, paramètres, sorties) sont dans
 * CAHIER_DES_CHARGES_6_MEMBRES.md, section « Lot 4 ».
 *
 * Pour chaque algorithme :
 *   1. écrire la fonction   static int a_xxx(const Image *in, const Params *p, Sorties *s)
 *   2. l'activer dans le tableau ALGOS[] en bas du fichier : ses lignes sont
 *      déjà prêtes, il suffit d'enlever les "//" au début de chacune
 *   3. compiler (make) et tester : ./traitimg <id> images/scene.pgm
 *   4. commit + push sur votre branche lot4
 *
 * Liste (identifiant — nom — paramètres "nom:type:défaut:libellé") :
 *  [x]  1. spectre                Transformée de Fourier : module et phase (chap. 4)
 *          FFT 2D, module log(1+|F|) centré et phase.
 *          paramètres : aucun
 *  [x]  2. fft_aller_retour       FFT puis FFT inverse (vérification) (chap. 4)
 *          Reconstruit l'image et mesure l'erreur.
 *          paramètres : aucun
 *  [ ]  3. passe_bas              Filtre passe-bas fréquentiel (chap. 4)
 *          Supprime les hautes fréquences (lissage).
 *          paramètres : coupure:float:0.2:Fréquence de coupure (fraction de Nyquist)|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)
 *  [ ]  4. passe_haut             Filtre passe-haut fréquentiel (chap. 4)
 *          Supprime les basses fréquences (contours).
 *          paramètres : coupure:float:0.1:Fréquence de coupure (fraction de Nyquist)|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)
 *  [ ]  5. passe_bande            Filtre passe-bande fréquentiel (chap. 4)
 *          Garde une couronne de fréquences.
 *          paramètres : coupure_basse:float:0.1:Coupure basse|coupure_haute:float:0.4:Coupure haute|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)
 *  [ ]  6. coupe_bande            Filtre coupe-bande (bruit périodique) (chap. 4)
 *          Annule des pics précis du spectre.
 *          paramètres : points:texte:20,0:Points u,v à supprimer (ex. 20,0;0,15)|rayon:int:3:Rayon des trous
 *  [ ]  7. rehaussement_freq      Rehaussement fréquentiel (haute fréquence) (chap. 4)
 *          H = 1 + gain x passe-haut.
 *          paramètres : coupure:float:0.1:Fréquence de coupure|gain:float:1.0:Gain
 *  [ ]  8. seuil                  Seuillage global simple (chap. 6)
 *          >= T -> 255, sinon 0.
 *          paramètres : seuil:int:128:Seuil T
 *  [ ]  9. multi_seuils           Seuillage multiple (chap. 6)
 *          n seuils -> n+1 classes.
 *          paramètres : seuils:texte:85,170:Seuils croissants séparés par des virgules
 *  [ ] 10. otsu                   Seuillage automatique d'Otsu (chap. 6)
 *          Minimise la variance intra-classes.
 *          paramètres : aucun
 *  [ ] 11. isodata                Seuillage itératif (isodata) (chap. 6)
 *          T = (moyenne1 + moyenne2) / 2 jusqu'à convergence.
 *          paramètres : max_iter:int:100:Itérations maximum
 *  [ ] 12. seuil_optimal          Seuillage optimal (deux gaussiennes) (chap. 6)
 *          Minimise la probabilité d'erreur P1 E1 + P2 E2.
 *          paramètres : aucun
 *  [ ] 13. seuil_adaptatif        Seuillage local adaptatif (chap. 6)
 *          Seuil calculé autour de chaque pixel (éclairage non uniforme).
 *          paramètres : fenetre:int:15:Taille de la fenêtre (impaire)|methode:enum(moyenne/bradley/niblack):moyenne:Méthode|k:float:10:Constante (moyenne : T = m + k ; bradley : T = m(1 + k/100) ; niblack : T = m + (k/10) sigma)
 *  [ ] 14. kmeans                 Segmentation par k-moyennes (chap. 6)
 *          Regroupe les pixels en k classes (k-means++).
 *          paramètres : k:int:3:Nombre de classes|espace:enum(intensite/couleur):intensite:Espace|max_iter:int:50:Itérations max|graine:int:1234:Graine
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

/* ====================================================== PARTIE FOURIER */

typedef struct { int w, h; double *re, *im; } Spectre;   /* w, h : puissances de 2 */

static int puissance2(int n) { int p = 1; while (p < n) p <<= 1; return p; }

/* FFT 1D radix-2 en place (itérative). sens = -1 directe, +1 inverse */
static void fft1d(double *re, double *im, int n, int sens) {
    for (int i = 1, j = 0; i < n; i++) {          /* permutation bit-reverse */
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) {
            double t = re[i]; re[i] = re[j]; re[j] = t;
            t = im[i]; im[i] = im[j]; im[j] = t;
        }
    }
    for (int len = 2; len <= n; len <<= 1) {       /* papillons */
        double a = sens * 2 * M_PI / len, wr = cos(a), wi = sin(a);
        for (int i = 0; i < n; i += len) {
            double cr = 1, ci = 0;
            for (int k = 0; k < len / 2; k++) {
                int u = i + k, v = i + k + len / 2;
                double tr = re[v] * cr - im[v] * ci, ti = re[v] * ci + im[v] * cr;
                re[v] = re[u] - tr; im[v] = im[u] - ti;
                re[u] += tr; im[u] += ti;
                double ncr = cr * wr - ci * wi;
                ci = cr * wi + ci * wr; cr = ncr;
            }
        }
    }
    if (sens == 1) for (int i = 0; i < n; i++) { re[i] /= n; im[i] /= n; }
}

/* FFT 2D : lignes puis colonnes */
static void fft2d(Spectre *S, int sens) {
    for (int y = 0; y < S->h; y++) fft1d(S->re + (size_t)y * S->w, S->im + (size_t)y * S->w, S->w, sens);
    double *cr = malloc(sizeof(double) * S->h), *ci = malloc(sizeof(double) * S->h);
    for (int x = 0; x < S->w; x++) {
        for (int y = 0; y < S->h; y++) { cr[y] = S->re[(size_t)y * S->w + x]; ci[y] = S->im[(size_t)y * S->w + x]; }
        fft1d(cr, ci, S->h, sens);
        for (int y = 0; y < S->h; y++) { S->re[(size_t)y * S->w + x] = cr[y]; S->im[(size_t)y * S->w + x] = ci[y]; }
    }
    free(cr); free(ci);
}

/* Plan -> spectre (zero-padding jusqu'à une puissance de 2) */
static Spectre *spectre_de(const Plan *p) {
    Spectre *S = malloc(sizeof *S);
    S->w = puissance2(p->w); S->h = puissance2(p->h);
    S->re = calloc((size_t)S->w * S->h, sizeof(double));
    S->im = calloc((size_t)S->w * S->h, sizeof(double));
    for (int y = 0; y < p->h; y++)
        for (int x = 0; x < p->w; x++) S->re[(size_t)y * S->w + x] = PL(p, x, y);
    fft2d(S, -1);
    return S;
}

static void spectre_free(Spectre *S) { if (S) { free(S->re); free(S->im); free(S); } }

/* Spectre -> plan (IFFT puis recadrage à la taille d'origine) */
static Plan *plan_de(Spectre *S, int w, int h) {
    fft2d(S, 1);
    Plan *p = plan_new(w, h);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) PL(p, x, y) = S->re[(size_t)y * S->w + x];
    return p;
}

/* Image du module log(1+|F|), centrée (fréquence nulle au milieu) */
static Image *image_module(const Spectre *S) {
    Plan *p = plan_new(S->w, S->h);
    for (int y = 0; y < S->h; y++)
        for (int x = 0; x < S->w; x++) {
            size_t i = (size_t)y * S->w + x;
            int xs = (x + S->w / 2) % S->w, ys = (y + S->h / 2) % S->h;
            PL(p, xs, ys) = log(1 + hypot(S->re[i], S->im[i]));
        }
    Image *r = plan_vers_image_norm(p);
    plan_free(p);
    return r;
}

static Image *image_phase(const Spectre *S) {
    Image *r = img_new(S->w, S->h, 1);
    for (int y = 0; y < S->h; y++)
        for (int x = 0; x < S->w; x++) {
            size_t i = (size_t)y * S->w + x;
            int xs = (x + S->w / 2) % S->w, ys = (y + S->h / 2) % S->h;
            PIX(r, xs, ys, 0) = clamp8((atan2(S->im[i], S->re[i]) + M_PI) * 255.0 / (2 * M_PI));
        }
    return r;
}

static int a_spectre(const Image *in, const Params *p, Sorties *s) {
    (void)p;
    Plan *pl = plan_depuis_gris(in);
    Spectre *S = spectre_de(pl);
    printf("  Taille après zero-padding : %d x %d\n", S->w, S->h);
    printf("  Composante continue F(0,0) = %.1f (moyenne x N)\n", S->re[0]);
    sortie_ajouter(s, "module", image_module(S));
    sortie_ajouter(s, "phase", image_phase(S));
    plan_free(pl); spectre_free(S);
    return 0;
}

static int a_aller_retour(const Image *in, const Params *p, Sorties *s) {
    (void)p;
    Plan *pl = plan_depuis_gris(in);
    Spectre *S = spectre_de(pl);
    Plan *o = plan_de(S, in->w, in->h);
    double emax = 0, emoy = 0;
    for (int i = 0; i < in->w * in->h; i++) {
        double e = fabs(o->d[i] - pl->d[i]);
        if (e > emax) emax = e;
        emoy += e;
    }
    printf("  FFT puis FFT inverse : erreur max = %.2e, erreur moyenne = %.2e\n",
           emax, emoy / (in->w * in->h));
    sortie_ajouter(s, "reconstruction", plan_vers_image(o));
    plan_free(pl); plan_free(o); spectre_free(S);
    return 0;
}

/* ------------------------------------------------------------- registre
 * Pour activer un algorithme : enlevez les "//" de ses lignes (une fois sa
 * fonction écrite). Ne touchez pas à la dernière ligne {NULL, ...}.
 * ------------------------------------------------------------------------- */
static const Algo ALGOS[] = {
    {"spectre", "Transformée de Fourier : module et phase", 4,
     "",
     "FFT 2D, module log(1+|F|) centré et phase.", a_spectre},
    {"fft_aller_retour", "FFT puis FFT inverse (vérification)", 4,
     "",
     "Reconstruit l'image et mesure l'erreur.", a_aller_retour},
//  {"passe_bas", "Filtre passe-bas fréquentiel", 4,
//   "coupure:float:0.2:Fréquence de coupure (fraction de Nyquist)|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)",
//   "Supprime les hautes fréquences (lissage).", a_passe_bas},
//  {"passe_haut", "Filtre passe-haut fréquentiel", 4,
//   "coupure:float:0.1:Fréquence de coupure (fraction de Nyquist)|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)",
//   "Supprime les basses fréquences (contours).", a_passe_haut},
//  {"passe_bande", "Filtre passe-bande fréquentiel", 4,
//   "coupure_basse:float:0.1:Coupure basse|coupure_haute:float:0.4:Coupure haute|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)",
//   "Garde une couronne de fréquences.", a_passe_bande},
//  {"coupe_bande", "Filtre coupe-bande (bruit périodique)", 4,
//   "points:texte:20,0:Points u,v à supprimer (ex. 20,0;0,15)|rayon:int:3:Rayon des trous",
//   "Annule des pics précis du spectre.", a_coupe_bande},
//  {"rehaussement_freq", "Rehaussement fréquentiel (haute fréquence)", 4,
//   "coupure:float:0.1:Fréquence de coupure|gain:float:1.0:Gain",
//   "H = 1 + gain x passe-haut.", a_rehaussement_freq},
//  {"seuil", "Seuillage global simple", 6,
//   "seuil:int:128:Seuil T",
//   ">= T -> 255, sinon 0.", a_seuil},
//  {"multi_seuils", "Seuillage multiple", 6,
//   "seuils:texte:85,170:Seuils croissants séparés par des virgules",
//   "n seuils -> n+1 classes.", a_multi_seuils},
//  {"otsu", "Seuillage automatique d'Otsu", 6,
//   "",
//   "Minimise la variance intra-classes.", a_otsu},
//  {"isodata", "Seuillage itératif (isodata)", 6,
//   "max_iter:int:100:Itérations maximum",
//   "T = (moyenne1 + moyenne2) / 2 jusqu'à convergence.", a_isodata},
//  {"seuil_optimal", "Seuillage optimal (deux gaussiennes)", 6,
//   "",
//   "Minimise la probabilité d'erreur P1 E1 + P2 E2.", a_seuil_optimal},
//  {"seuil_adaptatif", "Seuillage local adaptatif", 6,
//   "fenetre:int:15:Taille de la fenêtre (impaire)|methode:enum(moyenne/bradley/niblack):moyenne:Méthode|k:float:10:Constante (moyenne : T = m + k ; bradley : T = m(1 + k/100) ; niblack : T = m + (k/10) sigma)",
//   "Seuil calculé autour de chaque pixel (éclairage non uniforme).", a_seuil_adaptatif},
//  {"kmeans", "Segmentation par k-moyennes", 6,
//   "k:int:3:Nombre de classes|espace:enum(intensite/couleur):intensite:Espace|max_iter:int:50:Itérations max|graine:int:1234:Graine",
//   "Regroupe les pixels en k classes (k-means++).", a_kmeans},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};

const Lot LOT4 = {4, "Fourier, filtrage fréquentiel et seuillage", ALGOS, NB_ELEM(ALGOS) - 1};
