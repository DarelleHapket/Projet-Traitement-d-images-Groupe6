/* ===========================================================================
 * image.h — Socle commun du projet (NE PAS MODIFIER sans prévenir l'équipe)
 *
 * Contient :
 *   - la structure Image (8 bits, 1 canal = gris, 3 canaux = RVB)
 *   - la lecture / écriture PGM (P2/P5) et PPM (P3/P6)
 *   - la structure Plan (image en nombres réels, pour les calculs)
 *   - des outils partagés : conversion en gris, histogramme, convolution,
 *     gestion des bords, générateur aléatoire.
 * ========================================================================= */
#ifndef IMAGE_H
#define IMAGE_H

#include <stddef.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* ---------- Image 8 bits ----------
 * index d'un pixel = (y * w + x) * c + canal
 * origine en haut à gauche, x = colonne, y = ligne */
typedef struct {
    int w, h, c;            /* largeur, hauteur, nombre de canaux (1 ou 3) */
    unsigned char *px;      /* pixels */
} Image;

Image *img_new(int w, int h, int c);
Image *img_copy(const Image *im);
void   img_free(Image *im);
Image *img_read(const char *chemin);              /* NULL si erreur */
int    img_write(const char *chemin, const Image *im); /* 1 si succès */

#define PIX(im, x, y, ch) ((im)->px[((size_t)(y) * (im)->w + (x)) * (im)->c + (ch)])

int           clampi(int v, int lo, int hi);
unsigned char clamp8(double v);                  /* arrondi + bornage 0..255 */

/* ---------- Gestion des bords ---------- */
enum { BORD_ZERO = 0, BORD_REPLIQUE = 1, BORD_MIROIR = 2 };
/* Renvoie l'indice corrigé dans [0, n-1], ou -1 si BORD_ZERO et hors image */
int    bord_indice(int i, int n, int mode);
/* Valeur du pixel avec bord "réplique" */
unsigned char img_at(const Image *im, int x, int y, int ch);

/* ---------- Conversions ---------- */
Image *img_gris(const Image *im);                 /* BT.601, copie si déjà gris */
Image *img_binariser(const Image *im, int seuil); /* gris -> 0/255 (>= seuil = 255) */
int    img_meme_taille(const Image *a, const Image *b);

/* ---------- Histogramme (NOMBRE DE PIXELS par niveau, pas normalisé) ---------- */
void histogramme(const Image *im, int canal, long h[256]);
/* Dessine un histogramme dans une image grise 256 x hauteur (barres noires sur blanc) */
Image *histogramme_image(const long h[256], int hauteur);

/* ---------- Plan de réels (calculs intermédiaires) ---------- */
typedef struct {
    int w, h;
    double *d;              /* d[y*w + x] */
} Plan;

Plan  *plan_new(int w, int h);
Plan  *plan_copy(const Plan *p);
void   plan_free(Plan *p);
Plan  *plan_depuis_image(const Image *im, int canal);   /* canal d'une image */
Plan  *plan_depuis_gris(const Image *im);               /* convertit en gris */
#define PL(p, x, y) ((p)->d[(size_t)(y) * (p)->w + (x)])
double plan_at(const Plan *p, int x, int y, int mode);  /* avec gestion des bords */

/* Conversions Plan -> Image grise */
Image *plan_vers_image(const Plan *p);           /* arrondi + bornage */
Image *plan_vers_image_norm(const Plan *p);      /* min..max -> 0..255 */
Image *plan_vers_image_abs(const Plan *p);       /* |v| borné */
Image *plan_vers_image_decal(const Plan *p);     /* v + 128 borné (valeurs signées) */
void   plan_vers_canal(const Plan *p, Image *dst, int canal);

/* Corrélation (masque non retourné) d'un plan par un noyau kw x kh */
Plan *plan_convoluer(const Plan *p, const double *k, int kw, int kh, int mode);
/* Noyau gaussien normalisé (taille impaire ksize) : renvoie un tableau malloc */
double *noyau_gaussien(int ksize, double sigma);
/* Lissage gaussien séparable d'un plan */
Plan *plan_gaussien(const Plan *p, int ksize, double sigma);

/* ---------- Générateur aléatoire reproductible (seed) ---------- */
void   alea_init(unsigned long graine);
double alea_uniforme(void);                       /* [0, 1[ */
double alea_gauss(void);                          /* N(0,1), Box-Muller */

#endif
