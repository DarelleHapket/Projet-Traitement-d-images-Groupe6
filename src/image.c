/* ===========================================================================
 * image.c — Socle commun : Image, I/O PGM/PPM, Plan, convolution, outils
 * ========================================================================= */
#include "image.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

/* ------------------------------------------------------------------ Image */
Image *img_new(int w, int h, int c) {
    if (w <= 0 || h <= 0 || (c != 1 && c != 3)) return NULL;
    Image *im = malloc(sizeof *im);
    if (!im) return NULL;
    im->w = w; im->h = h; im->c = c;
    im->px = calloc((size_t)w * h * c, 1);
    if (!im->px) { free(im); return NULL; }
    return im;
}

Image *img_copy(const Image *im) {
    if (!im) return NULL;
    Image *r = img_new(im->w, im->h, im->c);
    if (r) memcpy(r->px, im->px, (size_t)im->w * im->h * im->c);
    return r;
}

void img_free(Image *im) {
    if (im) { free(im->px); free(im); }
}

int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

unsigned char clamp8(double v) {
    if (v != v) return 0;               /* NaN */
    if (v <= 0) return 0;
    if (v >= 255) return 255;
    return (unsigned char)(v + 0.5);
}

/* Lit un entier d'en-tête PNM en sautant blancs et commentaires (#...) */
static int pnm_entier(FILE *f, int *v) {
    int ch;
    for (;;) {
        ch = fgetc(f);
        if (ch == EOF) return 0;
        if (ch == '#') { while ((ch = fgetc(f)) != '\n' && ch != EOF) ; continue; }
        if (!isspace(ch)) break;
    }
    int n = 0, lu = 0;
    while (ch != EOF && isdigit(ch)) { n = n * 10 + (ch - '0'); lu = 1; ch = fgetc(f); }
    if (!lu) return 0;
    *v = n;
    return 1;
}

Image *img_read(const char *chemin) {
    FILE *f = fopen(chemin, "rb");
    if (!f) return NULL;
    char m[3] = {0};
    if (fread(m, 1, 2, f) != 2 || m[0] != 'P') { fclose(f); return NULL; }
    int type = m[1] - '0';
    if (type != 2 && type != 3 && type != 5 && type != 6) { fclose(f); return NULL; }
    int w, h, maxv;
    if (!pnm_entier(f, &w) || !pnm_entier(f, &h) || !pnm_entier(f, &maxv)
        || w <= 0 || h <= 0 || maxv <= 0 || maxv > 65535) { fclose(f); return NULL; }
    int c = (type == 3 || type == 6) ? 3 : 1;
    Image *im = img_new(w, h, c);
    if (!im) { fclose(f); return NULL; }
    size_t n = (size_t)w * h * c;
    for (size_t i = 0; i < n; i++) {
        int v;
        if (type == 2 || type == 3) {
            if (!pnm_entier(f, &v)) { img_free(im); fclose(f); return NULL; }
        } else if (maxv < 256) {
            int b = fgetc(f);
            if (b == EOF) { img_free(im); fclose(f); return NULL; }
            v = b;
        } else {
            int b1 = fgetc(f), b2 = fgetc(f);
            if (b2 == EOF) { img_free(im); fclose(f); return NULL; }
            v = (b1 << 8) | b2;
        }
        im->px[i] = (unsigned char)(maxv == 255 ? v : (v * 255 + maxv / 2) / maxv);
    }
    fclose(f);
    return im;
}

int img_write(const char *chemin, const Image *im) {
    if (!im) return 0;
    FILE *f = fopen(chemin, "wb");
    if (!f) return 0;
    fprintf(f, "P%d\n%d %d\n255\n", im->c == 3 ? 6 : 5, im->w, im->h);
    size_t n = (size_t)im->w * im->h * im->c;
    int ok = fwrite(im->px, 1, n, f) == n;
    fclose(f);
    return ok;
}

/* ------------------------------------------------------------------ Bords */
int bord_indice(int i, int n, int mode) {
    if (i >= 0 && i < n) return i;
    if (mode == BORD_ZERO) return -1;
    if (mode == BORD_MIROIR && n > 1) {
        int p = 2 * (n - 1);
        i %= p; if (i < 0) i += p;
        return i < n ? i : p - i;
    }
    return i < 0 ? 0 : n - 1;
}

unsigned char img_at(const Image *im, int x, int y, int ch) {
    x = clampi(x, 0, im->w - 1);
    y = clampi(y, 0, im->h - 1);
    return PIX(im, x, y, ch);
}

/* ------------------------------------------------------------ Conversions */
Image *img_gris(const Image *im) {
    if (!im) return NULL;
    if (im->c == 1) return img_copy(im);
    Image *g = img_new(im->w, im->h, 1);
    if (!g) return NULL;
    for (int i = 0; i < im->w * im->h; i++) {
        const unsigned char *p = im->px + (size_t)i * 3;
        g->px[i] = clamp8(0.299 * p[0] + 0.587 * p[1] + 0.114 * p[2]);
    }
    return g;
}

Image *img_binariser(const Image *im, int seuil) {
    Image *g = img_gris(im);
    if (!g) return NULL;
    for (int i = 0; i < g->w * g->h; i++) g->px[i] = g->px[i] >= seuil ? 255 : 0;
    return g;
}

int img_meme_taille(const Image *a, const Image *b) {
    return a && b && a->w == b->w && a->h == b->h;
}

/* ----------------------------------------------------------- Histogramme */
void histogramme(const Image *im, int canal, long h[256]) {
    memset(h, 0, 256 * sizeof(long));
    if (canal < 0 || canal >= im->c) canal = 0;
    for (int i = 0; i < im->w * im->h; i++) h[im->px[(size_t)i * im->c + canal]]++;
}

Image *histogramme_image(const long h[256], int hauteur) {
    Image *r = img_new(256, hauteur, 1);
    if (!r) return NULL;
    memset(r->px, 255, (size_t)256 * hauteur);
    long mx = 1;
    for (int k = 0; k < 256; k++) if (h[k] > mx) mx = h[k];
    for (int k = 0; k < 256; k++) {
        int barre = (int)((double)h[k] / mx * (hauteur - 1) + 0.5);
        for (int y = hauteur - barre; y < hauteur; y++) PIX(r, k, y, 0) = 0;
    }
    return r;
}

/* ------------------------------------------------------------------ Plan */
Plan *plan_new(int w, int h) {
    if (w <= 0 || h <= 0) return NULL;
    Plan *p = malloc(sizeof *p);
    if (!p) return NULL;
    p->w = w; p->h = h;
    p->d = calloc((size_t)w * h, sizeof(double));
    if (!p->d) { free(p); return NULL; }
    return p;
}

Plan *plan_copy(const Plan *p) {
    Plan *r = plan_new(p->w, p->h);
    if (r) memcpy(r->d, p->d, (size_t)p->w * p->h * sizeof(double));
    return r;
}

void plan_free(Plan *p) { if (p) { free(p->d); free(p); } }

Plan *plan_depuis_image(const Image *im, int canal) {
    Plan *p = plan_new(im->w, im->h);
    if (!p) return NULL;
    for (int i = 0; i < im->w * im->h; i++) p->d[i] = im->px[(size_t)i * im->c + canal];
    return p;
}

Plan *plan_depuis_gris(const Image *im) {
    Image *g = img_gris(im);
    if (!g) return NULL;
    Plan *p = plan_depuis_image(g, 0);
    img_free(g);
    return p;
}

double plan_at(const Plan *p, int x, int y, int mode) {
    int xx = bord_indice(x, p->w, mode), yy = bord_indice(y, p->h, mode);
    if (xx < 0 || yy < 0) return 0.0;
    return PL(p, xx, yy);
}

Image *plan_vers_image(const Plan *p) {
    Image *r = img_new(p->w, p->h, 1);
    if (r) for (int i = 0; i < p->w * p->h; i++) r->px[i] = clamp8(p->d[i]);
    return r;
}

Image *plan_vers_image_norm(const Plan *p) {
    Image *r = img_new(p->w, p->h, 1);
    if (!r) return NULL;
    double mn = p->d[0], mx = p->d[0];
    for (int i = 0; i < p->w * p->h; i++) {
        if (p->d[i] < mn) mn = p->d[i];
        if (p->d[i] > mx) mx = p->d[i];
    }
    double e = mx - mn;
    for (int i = 0; i < p->w * p->h; i++)
        r->px[i] = e > 1e-12 ? clamp8((p->d[i] - mn) * 255.0 / e) : 0;
    return r;
}

Image *plan_vers_image_abs(const Plan *p) {
    Image *r = img_new(p->w, p->h, 1);
    if (r) for (int i = 0; i < p->w * p->h; i++) r->px[i] = clamp8(fabs(p->d[i]));
    return r;
}

Image *plan_vers_image_decal(const Plan *p) {
    Image *r = img_new(p->w, p->h, 1);
    if (r) for (int i = 0; i < p->w * p->h; i++) r->px[i] = clamp8(p->d[i] + 128.0);
    return r;
}

void plan_vers_canal(const Plan *p, Image *dst, int canal) {
    for (int i = 0; i < p->w * p->h; i++) dst->px[(size_t)i * dst->c + canal] = clamp8(p->d[i]);
}

Plan *plan_convoluer(const Plan *p, const double *k, int kw, int kh, int mode) {
    Plan *r = plan_new(p->w, p->h);
    if (!r) return NULL;
    int rx = kw / 2, ry = kh / 2;
    for (int y = 0; y < p->h; y++)
        for (int x = 0; x < p->w; x++) {
            double s = 0;
            for (int j = 0; j < kh; j++)
                for (int i = 0; i < kw; i++)
                    s += k[j * kw + i] * plan_at(p, x + i - rx, y + j - ry, mode);
            PL(r, x, y) = s;
        }
    return r;
}

double *noyau_gaussien(int ksize, double sigma) {
    if (ksize < 1) ksize = 1;
    if (sigma <= 0) sigma = 0.1;
    double *k = malloc(sizeof(double) * ksize * ksize);
    if (!k) return NULL;
    int r = ksize / 2;
    double s = 0;
    for (int v = -r; v <= r; v++)
        for (int u = -r; u <= r; u++) {
            double g = exp(-(u * u + v * v) / (2 * sigma * sigma));
            k[(v + r) * ksize + (u + r)] = g;
            s += g;
        }
    for (int i = 0; i < ksize * ksize; i++) k[i] /= s;
    return k;
}

Plan *plan_gaussien(const Plan *p, int ksize, double sigma) {
    if (ksize < 1) ksize = 1;
    if (sigma <= 0) sigma = 0.1;
    double *k1 = malloc(sizeof(double) * ksize);
    if (!k1) return NULL;
    int r = ksize / 2;
    double s = 0;
    for (int u = -r; u <= r; u++) { k1[u + r] = exp(-(u * u) / (2 * sigma * sigma)); s += k1[u + r]; }
    for (int i = 0; i < ksize; i++) k1[i] /= s;
    Plan *t = plan_convoluer(p, k1, ksize, 1, BORD_REPLIQUE);
    Plan *o = t ? plan_convoluer(t, k1, 1, ksize, BORD_REPLIQUE) : NULL;
    plan_free(t);
    free(k1);
    return o;
}

/* ------------------------------------------------------------- Aléatoire */
static unsigned long long etat_alea = 88172645463325252ULL;

void alea_init(unsigned long graine) {
    etat_alea = 88172645463325252ULL ^ ((unsigned long long)graine * 2654435761ULL);
    if (!etat_alea) etat_alea = 1;
}

double alea_uniforme(void) {               /* xorshift64 */
    etat_alea ^= etat_alea << 13;
    etat_alea ^= etat_alea >> 7;
    etat_alea ^= etat_alea << 17;
    return (double)(etat_alea >> 11) / 9007199254740992.0;
}

double alea_gauss(void) {
    double u1 = alea_uniforme(), u2 = alea_uniforme();
    if (u1 < 1e-300) u1 = 1e-300;
    return sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
}
