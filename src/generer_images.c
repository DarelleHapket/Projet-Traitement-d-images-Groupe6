/* ===========================================================================
 * generer_images.c — Crée des images de test adaptées à chaque chapitre
 * ========================================================================= */
#include "image.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int generer_images(const char *dossier);

static void sauver(const char *dossier, const char *nom, Image *im) {
    char ch[1024];
    snprintf(ch, sizeof ch, "%s/%s", dossier, nom);
    if (img_write(ch, im)) printf("  créée : %s (%dx%d)\n", ch, im->w, im->h);
    else printf("  ERREUR : impossible d'écrire %s\n", ch);
    img_free(im);
}

static void disque(Image *im, int cx, int cy, int r, int v) {
    for (int y = cy - r; y <= cy + r; y++)
        for (int x = cx - r; x <= cx + r; x++)
            if (x >= 0 && y >= 0 && x < im->w && y < im->h && (x - cx) * (x - cx) + (y - cy) * (y - cy) <= r * r)
                for (int c = 0; c < im->c; c++) PIX(im, x, y, c) = (unsigned char)v;
}

static void rect(Image *im, int x0, int y0, int x1, int y1, int v) {
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (x >= 0 && y >= 0 && x < im->w && y < im->h)
                for (int c = 0; c < im->c; c++) PIX(im, x, y, c) = (unsigned char)v;
}

int generer_images(const char *dossier) {
    const int N = 256;
    alea_init(42);

    /* 1. Scène en niveaux de gris : formes + dégradé (usage général) */
    Image *a = img_new(N, N, 1);
    for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) PIX(a, x, y, 0) = (unsigned char)(40 + x * 60 / N + y * 40 / N);
    rect(a, 30, 30, 110, 100, 200);
    disque(a, 180, 70, 40, 60);
    disque(a, 80, 180, 45, 230);
    rect(a, 150, 150, 230, 230, 20);
    disque(a, 190, 190, 18, 160);
    sauver(dossier, "scene.pgm", a);

    /* 2. Image peu contrastée (histogramme resserré) : étirement, égalisation */
    Image *b = img_new(N, N, 1);
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            double v = 100 + 25 * sin(x / 18.0) * cos(y / 25.0) + 10 * ((x / 32 + y / 32) % 2);
            PIX(b, x, y, 0) = clamp8(v + 4 * alea_gauss());
        }
    sauver(dossier, "peu_contraste.pgm", b);

    /* 3. Image sombre : correction gamma */
    Image *c = img_new(N, N, 1);
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            double v = 255 * pow((x + y) / (2.0 * N), 3);
            PIX(c, x, y, 0) = clamp8(v);
        }
    disque(c, 128, 128, 30, 70);
    rect(c, 20, 200, 80, 240, 40);
    sauver(dossier, "sombre.pgm", c);

    /* 4. Formes binaires : étiquetage, morphologie, Freeman, distance */
    Image *d = img_new(N, N, 1);
    rect(d, 20, 20, 90, 80, 255);
    rect(d, 45, 40, 60, 55, 0);                 /* un trou */
    disque(d, 170, 60, 35, 255);
    rect(d, 30, 140, 120, 150, 255);            /* barre fine */
    disque(d, 180, 180, 45, 255);
    rect(d, 178, 130, 182, 230, 0);             /* fissure */
    for (int k = 0; k < 120; k++) {             /* petits points parasites */
        int x = (int)(alea_uniforme() * N), y = (int)(alea_uniforme() * N);
        PIX(d, x, y, 0) = 255;
    }
    sauver(dossier, "formes_binaires.pgm", d);

    /* 5. Droites : Hough */
    Image *e = img_new(N, N, 1);
    for (int t = 0; t < N; t++) {
        int y1 = 20 + t * 2 / 3, x2 = 200 - t / 4;
        if (y1 < N) PIX(e, t, y1, 0) = 255;
        if (x2 >= 0 && x2 < N) PIX(e, x2, t, 0) = 255;
        PIX(e, t, 200, 0) = 255;
    }
    for (int k = 0; k < 300; k++) PIX(e, (int)(alea_uniforme() * N), (int)(alea_uniforme() * N), 0) = 255;
    sauver(dossier, "droites.pgm", e);

    /* 6. Cercles : Hough cercles */
    Image *f = img_new(N, N, 1);
    for (int a2 = 0; a2 < 1440; a2++) {
        double t = a2 * M_PI / 720;
        int pts[3][3] = {{70, 70, 30}, {170, 100, 45}, {100, 190, 25}};
        for (int k = 0; k < 3; k++) {
            int x = (int)floor(pts[k][0] + pts[k][2] * cos(t) + 0.5), y = (int)floor(pts[k][1] + pts[k][2] * sin(t) + 0.5);
            if (x >= 0 && y >= 0 && x < N && y < N) PIX(f, x, y, 0) = 255;
        }
    }
    sauver(dossier, "cercles.pgm", f);

    /* 7. Bruit poivre et sel : filtre médian */
    Image *g = img_new(N, N, 1);
    {
        Image *src = img_new(N, N, 1);
        for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) PIX(src, x, y, 0) = (unsigned char)(60 + x * 120 / N);
        rect(src, 60, 60, 190, 190, 210);
        disque(src, 128, 128, 40, 40);
        for (int i = 0; i < N * N; i++) {
            double u = alea_uniforme();
            g->px[i] = u < 0.04 ? 0 : u < 0.08 ? 255 : src->px[i];
        }
        img_free(src);
    }
    sauver(dossier, "bruit_sel_poivre.pgm", g);

    /* 8. Bruit périodique : filtre coupe-bande (Fourier) */
    Image *h = img_new(N, N, 1);
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            double v = 120 + 50 * ((x / 64 + y / 64) % 2) + 40 * sin(2 * M_PI * 20 * x / N);
            PIX(h, x, y, 0) = clamp8(v);
        }
    sauver(dossier, "bruit_periodique.pgm", h);

    /* 9. Éclairage non uniforme : seuillage adaptatif */
    Image *k = img_new(N, N, 1);
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            int obj = ((x / 20) % 3 == 0 && (y / 20) % 3 == 0);
            double fond = 40 + 180.0 * x / N;
            PIX(k, x, y, 0) = clamp8(fond + (obj ? 35 : 0) + 3 * alea_gauss());
        }
    sauver(dossier, "eclairage_variable.pgm", k);

    /* 10. Image couleur : canaux, k-moyennes, filtres couleur */
    Image *m = img_new(N, N, 3);
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            PIX(m, x, y, 0) = (unsigned char)(x);
            PIX(m, x, y, 1) = (unsigned char)(y);
            PIX(m, x, y, 2) = (unsigned char)(128);
        }
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
            int dx = x - 80, dy = y - 90, ex = x - 180, ey = y - 170;
            if (dx * dx + dy * dy < 45 * 45) { PIX(m, x, y, 0) = 230; PIX(m, x, y, 1) = 30; PIX(m, x, y, 2) = 30; }
            if (ex * ex + ey * ey < 50 * 50) { PIX(m, x, y, 0) = 30; PIX(m, x, y, 1) = 60; PIX(m, x, y, 2) = 220; }
            if (x > 150 && x < 230 && y > 30 && y < 100) { PIX(m, x, y, 0) = 240; PIX(m, x, y, 1) = 220; PIX(m, x, y, 2) = 40; }
        }
    sauver(dossier, "couleur.ppm", m);

    /* 11. Deux images proches : soustraction (détection de mouvement) */
    Image *n1 = img_new(N, N, 1), *n2 = img_new(N, N, 1);
    for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) PIX(n1, x, y, 0) = PIX(n2, x, y, 0) = (unsigned char)(90 + (x ^ y) % 40);
    disque(n1, 90, 128, 30, 220);
    disque(n2, 130, 128, 30, 220);
    sauver(dossier, "mouvement_1.pgm", n1);
    sauver(dossier, "mouvement_2.pgm", n2);

    /* 12. Contours à faible contraste par endroits : fermeture des contours */
    Image *q = img_new(N, N, 1);
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) PIX(q, x, y, 0) = (x >= 40 && x < 216 && y >= 40 && y < 216) ? 200 : 30;
    int trous[4][2] = {{40, 110}, {130, 215}, {215, 80}, {160, 40}};
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++)
            for (int t = 0; t < 4; t++)
                if (abs(x - trous[t][0]) <= 8 && abs(y - trous[t][1]) <= 8)
                    PIX(q, x, y, 0) = clamp8(0.85 * 115 + 0.15 * PIX(q, x, y, 0));
    sauver(dossier, "contours_troues.pgm", q);
    return 0;
}
