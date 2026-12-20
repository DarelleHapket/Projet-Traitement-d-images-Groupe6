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
 *  [x]  3. passe_bas              Filtre passe-bas fréquentiel (chap. 4)
 *          Supprime les hautes fréquences (lissage).
 *          paramètres : coupure:float:0.2:Fréquence de coupure (fraction de Nyquist)|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)
 *  [x]  4. passe_haut             Filtre passe-haut fréquentiel (chap. 4)
 *          Supprime les basses fréquences (contours).
 *          paramètres : coupure:float:0.1:Fréquence de coupure (fraction de Nyquist)|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)
 *  [x]  5. passe_bande            Filtre passe-bande fréquentiel (chap. 4)
 *          Garde une couronne de fréquences.
 *          paramètres : coupure_basse:float:0.1:Coupure basse|coupure_haute:float:0.4:Coupure haute|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)
 *  [x]  6. coupe_bande            Filtre coupe-bande (bruit périodique) (chap. 4)
 *          Annule des pics précis du spectre.
 *          paramètres : points:texte:20,0:Points u,v à supprimer (ex. 20,0;0,15)|rayon:int:3:Rayon des trous
 *  [x]  7. rehaussement_freq      Rehaussement fréquentiel (haute fréquence) (chap. 4)
 *          H = 1 + gain x passe-haut.
 *          paramètres : coupure:float:0.1:Fréquence de coupure|gain:float:1.0:Gain
 *  [x]  8. seuil                  Seuillage global simple (chap. 6)
 *          >= T -> 255, sinon 0.
 *          paramètres : seuil:int:128:Seuil T
 *  [x]  9. multi_seuils           Seuillage multiple (chap. 6)
 *          n seuils -> n+1 classes.
 *          paramètres : seuils:texte:85,170:Seuils croissants séparés par des virgules
 *  [x] 10. otsu                   Seuillage automatique d'Otsu (chap. 6)
 *          Minimise la variance intra-classes.
 *          paramètres : aucun
 *  [x] 11. isodata                Seuillage itératif (isodata) (chap. 6)
 *          T = (moyenne1 + moyenne2) / 2 jusqu'à convergence.
 *          paramètres : max_iter:int:100:Itérations maximum
 *  [x] 12. seuil_optimal          Seuillage optimal (deux gaussiennes) (chap. 6)
 *          Minimise la probabilité d'erreur P1 E1 + P2 E2.
 *          paramètres : aucun
 *  [x] 13. seuil_adaptatif        Seuillage local adaptatif (chap. 6)
 *          Seuil calculé autour de chaque pixel (éclairage non uniforme).
 *          paramètres : fenetre:int:15:Taille de la fenêtre (impaire)|methode:enum(moyenne/bradley/niblack):moyenne:Méthode|k:float:10:Constante (moyenne : T = m + k ; bradley : T = m(1 + k/100) ; niblack : T = m + (k/10) sigma)
 *  [x] 14. kmeans                 Segmentation par k-moyennes (chap. 6)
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

/* Coordonnées centrées d'un indice de fréquence (équivaut au fft_shift) */
static int freq_centree(int k, int n) { return k < n / 2 ? k : k - n; }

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

/* ---- Fonctions de transfert H(u,v) ---- */
enum { F_IDEAL, F_GAUSS, F_BUTTER };

typedef struct {
    int type, ordre, passe_haut;
    double fc, fc2;            /* fréquences de coupure (fraction de Nyquist) */
    int bande;                 /* 1 = passe-bande entre fc et fc2 */
    int npts; int px[32], py[32]; int rayon;   /* coupe-bande (notch) */
    double gain;               /* rehaussement : 1 + gain * passe-haut */
    int rehausse;
} Filtre;

static double h_passe_bas(int type, int ordre, double d, double fc) {
    if (fc <= 0) return 0;
    if (type == F_IDEAL) return d <= fc ? 1 : 0;
    if (type == F_GAUSS) return exp(-(d * d) / (2 * fc * fc));
    return 1.0 / (1.0 + pow(d / fc, 2.0 * ordre));
}

static double transfert(const Filtre *f, int u, int v, int W, int H) {
    if (f->npts) {                         /* coupe-bande : trous autour des points */
        for (int i = 0; i < f->npts; i++) {
            double d1 = hypot(u - f->px[i], v - f->py[i]);
            double d2 = hypot(u + f->px[i], v + f->py[i]);   /* point symétrique */
            if (d1 <= f->rayon || d2 <= f->rayon) return 0;
        }
        return 1;
    }
    double du = u / (W / 2.0), dv = v / (H / 2.0);
    double d = sqrt(du * du + dv * dv);    /* 1 = fréquence de Nyquist sur un axe */
    double bas = h_passe_bas(f->type, f->ordre, d, f->fc);
    if (f->bande) return h_passe_bas(f->type, f->ordre, d, f->fc2) - bas;
    if (f->rehausse) return 1.0 + f->gain * (1.0 - bas);
    return f->passe_haut ? 1.0 - bas : bas;
}

/* Applique le filtre à chaque canal ; produit résultat, masque et spectre filtré */
static int filtrer_frequentiel(const Image *in, const Filtre *f, Sorties *s) {
    Image *r = img_new(in->w, in->h, in->c);
    Image *masque = NULL, *spec = NULL;
    for (int c = 0; c < in->c; c++) {
        Plan *pl = plan_depuis_image(in, c);
        Spectre *S = spectre_de(pl);
        if (!masque) masque = img_new(S->w, S->h, 1);
        for (int y = 0; y < S->h; y++)
            for (int x = 0; x < S->w; x++) {
                int u = freq_centree(x, S->w), v = freq_centree(y, S->h);
                double hv = transfert(f, u, v, S->w, S->h);
                size_t i = (size_t)y * S->w + x;
                S->re[i] *= hv; S->im[i] *= hv;
                if (c == 0) PIX(masque, u + S->w / 2, v + S->h / 2, 0) =
                    clamp8(255.0 * (f->rehausse ? hv / (1 + f->gain) : hv));
            }
        if (c == 0) spec = image_module(S);
        Plan *o = plan_de(S, in->w, in->h);
        if (f->passe_haut && !f->rehausse && !f->npts)
            for (int i = 0; i < in->w * in->h; i++) o->d[i] = fabs(o->d[i]);
        plan_vers_canal(o, r, c);
        plan_free(pl); plan_free(o); spectre_free(S);
    }
    sortie_ajouter(s, "resultat", r);
    sortie_ajouter(s, "masque", masque);
    sortie_ajouter(s, "spectre_filtre", spec);
    return 0;
}

static int type_filtre(const Params *p) {
    const char *t = par_str(p, "type", "butterworth");
    return !strcmp(t, "ideal") ? F_IDEAL : !strcmp(t, "gaussien") ? F_GAUSS : F_BUTTER;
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

static int a_passe_bas(const Image *in, const Params *p, Sorties *s) {
    Filtre f = {0};
    f.type = type_filtre(p); f.ordre = par_int(p, "ordre", 2); f.fc = par_float(p, "coupure", 0.2);
    if (f.fc <= 0 || f.fc > 1.5) { erreur("coupure entre 0.01 et 1.5"); return 1; }
    return filtrer_frequentiel(in, &f, s);
}

static int a_passe_haut(const Image *in, const Params *p, Sorties *s) {
    Filtre f = {0};
    f.type = type_filtre(p); f.ordre = par_int(p, "ordre", 2); f.fc = par_float(p, "coupure", 0.1);
    f.passe_haut = 1;
    if (f.fc <= 0 || f.fc > 1.5) { erreur("coupure entre 0.01 et 1.5"); return 1; }
    return filtrer_frequentiel(in, &f, s);
}

static int a_passe_bande(const Image *in, const Params *p, Sorties *s) {
    Filtre f = {0};
    f.type = type_filtre(p); f.ordre = par_int(p, "ordre", 2);
    f.fc = par_float(p, "coupure_basse", 0.1); f.fc2 = par_float(p, "coupure_haute", 0.4);
    f.bande = 1;
    if (f.fc <= 0 || f.fc >= f.fc2) { erreur("il faut 0 < coupure_basse < coupure_haute"); return 1; }
    return filtrer_frequentiel(in, &f, s);
}

static int a_coupe_bande(const Image *in, const Params *p, Sorties *s) {
    Filtre f = {0};
    f.rayon = par_int(p, "rayon", 3);
    const char *t = par_str(p, "points", "");
    const char *c = t;
    while (*c && f.npts < 32) {
        int x, y, n;
        if (sscanf(c, " %d , %d%n", &x, &y, &n) != 2) break;
        f.px[f.npts] = x; f.py[f.npts] = y; f.npts++;
        c += n;
        while (*c == ';' || *c == ' ') c++;
    }
    if (!f.npts) {
        erreur("donnez au moins un point 'u,v' (coordonnées par rapport au centre du spectre, "
               "ex. 20,0;0,15). Regardez d'abord le module avec l'algorithme 'spectre'.");
        return 1;
    }
    return filtrer_frequentiel(in, &f, s);
}

static int a_rehaussement_freq(const Image *in, const Params *p, Sorties *s) {
    Filtre f = {0};
    f.type = F_GAUSS; f.fc = par_float(p, "coupure", 0.1); f.gain = par_float(p, "gain", 1.0);
    f.rehausse = 1;
    return filtrer_frequentiel(in, &f, s);
}

/* ===================================================== PARTIE SEUILLAGE */

static Image *seuiller(const Image *g, int t) {
    Image *r = img_new(g->w, g->h, 1);
    for (int i = 0; i < g->w * g->h; i++) r->px[i] = g->px[i] >= t ? 255 : 0;
    return r;
}

static int a_seuil(const Image *in, const Params *p, Sorties *s) {
    Image *g = img_gris(in);
    sortie_ajouter(s, "resultat", seuiller(g, par_int(p, "seuil", 128)));
    img_free(g);
    return 0;
}

static int a_multi_seuils(const Image *in, const Params *p, Sorties *s) {
    int T[64], n = 0;
    const char *c = par_str(p, "seuils", "85,170");
    while (*c && n < 64) {
        char *fin;
        long v = strtol(c, &fin, 10);
        if (fin == c) break;
        T[n++] = (int)v; c = fin;
        while (*c == ',' || *c == ' ' || *c == ';') c++;
    }
    if (!n) { erreur("aucun seuil lu"); return 1; }
    for (int i = 1; i < n; i++) if (T[i] <= T[i - 1]) { erreur("les seuils doivent être croissants"); return 1; }
    Image *g = img_gris(in), *r = img_new(in->w, in->h, 1);
    for (int i = 0; i < g->w * g->h; i++) {
        int cl = 0;
        while (cl < n && g->px[i] >= T[cl]) cl++;
        r->px[i] = clamp8(255.0 * cl / n);
    }
    printf("  %d classes\n", n + 1);
    sortie_ajouter(s, "resultat", r);
    img_free(g);
    return 0;
}

int seuil_otsu(const long h[256]);   /* aussi utilisé par d'autres lots */
int seuil_otsu(const long h[256]) {
    double N = 0, total = 0;
    for (int k = 0; k < 256; k++) { N += h[k]; total += (double)k * h[k]; }
    double w1 = 0, s1 = 0, meilleur = -1;
    int T = 0;
    /* minimiser la variance intra-classes = maximiser la variance inter-classes */
    for (int t = 0; t < 256; t++) {
        w1 += h[t]; s1 += (double)t * h[t];
        double w2 = N - w1;
        if (w1 == 0 || w2 == 0) continue;
        double m1 = s1 / w1, m2 = (total - s1) / w2;
        double inter = w1 * w2 * (m1 - m2) * (m1 - m2);
        if (inter > meilleur + 1e-9) { meilleur = inter; T = t + 1; }
    }
    return T;   /* pixels >= T -> objet */
}

static int a_otsu(const Image *in, const Params *p, Sorties *s) {
    (void)p;
    Image *g = img_gris(in);
    long h[256];
    histogramme(g, 0, h);
    int T = seuil_otsu(h);
    printf("  Seuil d'Otsu trouvé : T = %d\n", T);
    sortie_ajouter(s, "resultat", seuiller(g, T));
    img_free(g);
    return 0;
}

static int a_isodata(const Image *in, const Params *p, Sorties *s) {
    int maxit = par_int(p, "max_iter", 100);
    Image *g = img_gris(in);
    long h[256];
    histogramme(g, 0, h);
    double N = 0, S = 0;
    for (int k = 0; k < 256; k++) { N += h[k]; S += (double)k * h[k]; }
    double T = S / N, ancien;
    int it = 0;
    do {
        ancien = T;
        double n1 = 0, s1 = 0, n2 = 0, s2 = 0;
        for (int k = 0; k < 256; k++)
            if (k < T) { n1 += h[k]; s1 += (double)k * h[k]; } else { n2 += h[k]; s2 += (double)k * h[k]; }
        double m1 = n1 ? s1 / n1 : 0, m2 = n2 ? s2 / n2 : 255;
        T = (m1 + m2) / 2;
        it++;
    } while (fabs(T - ancien) >= 1 && it < maxit);
    int Ti = (int)ceil(T);
    printf("  Seuil itératif : T = %d (%d itérations)\n", Ti, it);
    sortie_ajouter(s, "resultat", seuiller(g, Ti));
    img_free(g);
    return 0;
}

/* Seuil optimal : modèle à deux gaussiennes, minimise P1 E1 + P2 E2 */
static int a_seuil_optimal(const Image *in, const Params *p, Sorties *s) {
    (void)p;
    Image *g = img_gris(in);
    long h[256];
    histogramme(g, 0, h);
    int T = seuil_otsu(h);
    double N = (double)g->w * g->h;
    for (int it = 0; it < 50; it++) {
        double n1 = 0, s1 = 0, q1 = 0, n2 = 0, s2 = 0, q2 = 0;
        for (int k = 0; k < 256; k++)
            if (k < T) { n1 += h[k]; s1 += (double)k * h[k]; q1 += (double)k * k * h[k]; }
            else       { n2 += h[k]; s2 += (double)k * h[k]; q2 += (double)k * k * h[k]; }
        if (!n1 || !n2) break;
        double P1 = n1 / N, P2 = n2 / N, m1 = s1 / n1, m2 = s2 / n2;
        double v1 = q1 / n1 - m1 * m1, v2 = q2 / n2 - m2 * m2;
        double sg1 = sqrt(v1 > 1 ? v1 : 1), sg2 = sqrt(v2 > 1 ? v2 : 1);
        /* erreur(t) = P1 * P(x >= t | fond) + P2 * P(x < t | objet) */
        double best = 1e9;
        int nT = T;
        for (int t = (int)m1; t <= (int)m2; t++) {
            double e = P1 * 0.5 * erfc((t - m1) / (sg1 * 1.41421356237309504880)) + P2 * 0.5 * erfc((m2 - t) / (sg2 * 1.41421356237309504880));
            if (e < best) { best = e; nT = t; }
        }
        if (it == 0 || nT != T)
            printf("  Itération %d : fond N(%.1f, %.1f²) P=%.2f, objet N(%.1f, %.1f²) P=%.2f -> T=%d, P(err)=%.4f\n",
                   it + 1, m1, sg1, P1, m2, sg2, P2, nT, best);
        if (nT == T) break;
        T = nT;
    }
    printf("  Seuil optimal : T = %d\n", T);
    sortie_ajouter(s, "resultat", seuiller(g, T));
    img_free(g);
    return 0;
}

static int a_seuil_adaptatif(const Image *in, const Params *p, Sorties *s) {
    int w = par_int(p, "fenetre", 15);
    const char *meth = par_str(p, "methode", "moyenne");
    double k = par_float(p, "k", 10);
    if (w < 3 || w % 2 == 0) { erreur("fenêtre impaire >= 3"); return 1; }
    Image *g = img_gris(in), *r = img_new(in->w, in->h, 1);
    int W = g->w, H = g->h, R = w / 2;
    /* images intégrales (somme et somme des carrés) */
    double *I = calloc((size_t)(W + 1) * (H + 1), sizeof(double));
    double *I2 = calloc((size_t)(W + 1) * (H + 1), sizeof(double));
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            double v = PIX(g, x, y, 0);
            size_t i = (size_t)(y + 1) * (W + 1) + x + 1;
            I[i] = v + I[i - 1] + I[i - (W + 1)] - I[i - (W + 2)];
            I2[i] = v * v + I2[i - 1] + I2[i - (W + 1)] - I2[i - (W + 2)];
        }
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int x0 = x - R < 0 ? 0 : x - R, x1 = x + R >= W ? W - 1 : x + R;
            int y0 = y - R < 0 ? 0 : y - R, y1 = y + R >= H ? H - 1 : y + R;
            double n = (double)(x1 - x0 + 1) * (y1 - y0 + 1);
#define AIRE(T) (T[(size_t)(y1 + 1) * (W + 1) + x1 + 1] - T[(size_t)y0 * (W + 1) + x1 + 1] \
               - T[(size_t)(y1 + 1) * (W + 1) + x0] + T[(size_t)y0 * (W + 1) + x0])
            double m = AIRE(I) / n, var = AIRE(I2) / n - m * m;
            double T;
            /* objet = pixel nettement plus clair que son voisinage */
            if (!strcmp(meth, "bradley")) T = m * (1 + k / 100.0);       /* k en % de la moyenne */
            else if (!strcmp(meth, "niblack")) T = m + (k / 10.0) * sqrt(var > 0 ? var : 0); /* k/10 écart-types */
            else T = m + k;                                                /* moyenne + C */
            PIX(r, x, y, 0) = PIX(g, x, y, 0) > T ? 255 : 0;
        }
    free(I); free(I2); img_free(g);
    sortie_ajouter(s, "resultat", r);
    return 0;
}

static double dist2(const unsigned char *px, const double *c, int D) {
    double s = 0;
    for (int d = 0; d < D; d++) { double e = px[d] - c[d]; s += e * e; }
    return s;
}

/* k-moyennes sur l'intensité ou la couleur, initialisation k-means++ */
static int a_kmeans(const Image *in, const Params *p, Sorties *s) {
    int K = par_int(p, "k", 3), maxit = par_int(p, "max_iter", 50);
    int couleur = !strcmp(par_str(p, "espace", "intensite"), "couleur") && in->c == 3;
    if (K < 2 || K > 16) { erreur("k entre 2 et 16"); return 1; }
    alea_init((unsigned long)par_int(p, "graine", 1234));
    Image *src = couleur ? img_copy(in) : img_gris(in);
    int D = src->c, N = src->w * src->h;
    double ctr[16][3];
    int *lab = malloc(sizeof(int) * N);
    double *dist = malloc(sizeof(double) * N);
#define DIST2(i, k) dist2(src->px + (size_t)(i) * D, ctr[k], D)
    /* k-means++ : 1er centre au hasard, puis proportionnel à la distance² */
    int i0 = (int)(alea_uniforme() * N);
    for (int d = 0; d < D; d++) ctr[0][d] = src->px[(size_t)i0 * D + d];
    for (int k = 1; k < K; k++) {
        double tot = 0;
        for (int i = 0; i < N; i++) {
            double m = 1e300;
            for (int j = 0; j < k; j++) { double e = DIST2(i, j); if (e < m) m = e; }
            dist[i] = m; tot += m;
        }
        double r = alea_uniforme() * tot;
        int ch = N - 1;
        for (int i = 0; i < N; i++) { r -= dist[i]; if (r <= 0) { ch = i; break; } }
        for (int d = 0; d < D; d++) ctr[k][d] = src->px[(size_t)ch * D + d];
    }
    for (int i = 0; i < N; i++) lab[i] = -1;
    int it;
    for (it = 0; it < maxit; it++) {
        int change = 0;
        for (int i = 0; i < N; i++) {           /* affectation */
            int b = 0; double m = 1e300;
            for (int k = 0; k < K; k++) { double e = DIST2(i, k); if (e < m) { m = e; b = k; } }
            if (lab[i] != b) { lab[i] = b; change++; }
        }
        if (!change) break;
        double sm[16][3] = {{0}}; int cnt[16] = {0};
        for (int i = 0; i < N; i++) {           /* mise à jour des centres */
            cnt[lab[i]]++;
            for (int d = 0; d < D; d++) sm[lab[i]][d] += src->px[(size_t)i * D + d];
        }
        for (int k = 0; k < K; k++) if (cnt[k]) for (int d = 0; d < D; d++) ctr[k][d] = sm[k][d] / cnt[k];
    }
    printf("  Convergence en %d itérations. Centres :\n", it + 1);
    for (int k = 0; k < K; k++) {
        printf("   classe %d :", k);
        for (int d = 0; d < D; d++) printf(" %.1f", ctr[k][d]);
        printf("\n");
    }
    /* image résultat : chaque pixel prend la couleur de son centre */
    Image *r = img_new(src->w, src->h, D);
    for (int i = 0; i < N; i++) for (int d = 0; d < D; d++) r->px[(size_t)i * D + d] = clamp8(ctr[lab[i]][d]);
    sortie_ajouter(s, "resultat", r);
    free(lab); free(dist); img_free(src);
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
    {"passe_bas", "Filtre passe-bas fréquentiel", 4,
     "coupure:float:0.2:Fréquence de coupure (fraction de Nyquist)|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)",
     "Supprime les hautes fréquences (lissage).", a_passe_bas},
    {"passe_haut", "Filtre passe-haut fréquentiel", 4,
     "coupure:float:0.1:Fréquence de coupure (fraction de Nyquist)|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)",
     "Supprime les basses fréquences (contours).", a_passe_haut},
    {"passe_bande", "Filtre passe-bande fréquentiel", 4,
     "coupure_basse:float:0.1:Coupure basse|coupure_haute:float:0.4:Coupure haute|type:enum(ideal/gaussien/butterworth):butterworth:Type de filtre|ordre:int:2:Ordre (Butterworth)",
     "Garde une couronne de fréquences.", a_passe_bande},
    {"coupe_bande", "Filtre coupe-bande (bruit périodique)", 4,
     "points:texte:20,0:Points u,v à supprimer (ex. 20,0;0,15)|rayon:int:3:Rayon des trous",
     "Annule des pics précis du spectre.", a_coupe_bande},
    {"rehaussement_freq", "Rehaussement fréquentiel (haute fréquence)", 4,
     "coupure:float:0.1:Fréquence de coupure|gain:float:1.0:Gain",
     "H = 1 + gain x passe-haut.", a_rehaussement_freq},
    {"seuil", "Seuillage global simple", 6,
     "seuil:int:128:Seuil T",
     ">= T -> 255, sinon 0.", a_seuil},
    {"multi_seuils", "Seuillage multiple", 6,
     "seuils:texte:85,170:Seuils croissants séparés par des virgules",
     "n seuils -> n+1 classes.", a_multi_seuils},
    {"otsu", "Seuillage automatique d'Otsu", 6,
     "",
     "Minimise la variance intra-classes.", a_otsu},
    {"isodata", "Seuillage itératif (isodata)", 6,
     "max_iter:int:100:Itérations maximum",
     "T = (moyenne1 + moyenne2) / 2 jusqu'à convergence.", a_isodata},
    {"seuil_optimal", "Seuillage optimal (deux gaussiennes)", 6,
     "",
     "Minimise la probabilité d'erreur P1 E1 + P2 E2.", a_seuil_optimal},
    {"seuil_adaptatif", "Seuillage local adaptatif", 6,
     "fenetre:int:15:Taille de la fenêtre (impaire)|methode:enum(moyenne/bradley/niblack):moyenne:Méthode|k:float:10:Constante (moyenne : T = m + k ; bradley : T = m(1 + k/100) ; niblack : T = m + (k/10) sigma)",
     "Seuil calculé autour de chaque pixel (éclairage non uniforme).", a_seuil_adaptatif},
    {"kmeans", "Segmentation par k-moyennes", 6,
     "k:int:3:Nombre de classes|espace:enum(intensite/couleur):intensite:Espace|max_iter:int:50:Itérations max|graine:int:1234:Graine",
     "Regroupe les pixels en k classes (k-means++).", a_kmeans},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};

const Lot LOT4 = {4, "Fourier, filtrage fréquentiel et seuillage", ALGOS, NB_ELEM(ALGOS) - 1};
