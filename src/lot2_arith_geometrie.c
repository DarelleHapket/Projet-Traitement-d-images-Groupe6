
/* ===========================================================================
 * LOT 2 — Opérations arithmétiques / logiques et géométrie
 * Branche : lot2
 * =========================================================================== */

#include "algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

/* ============================================================
 * 1. ET LOGIQUE : intersection de deux images
 * ============================================================ */
static int a_et(const Image *in, const Params *p, Sorties *s) {
    Image *b = par_image(p, "ref");
    if (!b) return 1;

    if (in->w != b->w || in->h != b->h || in->c != b->c) {
        erreur("Les deux images doivent avoir les mêmes dimensions et canaux.");
        img_free(b);
        return 1;
    }

    int seuil = par_int(p, "seuil", 128);
    Image *r = img_new(in->w, in->h, in->c);

    if (!r) {
        erreur("Mémoire insuffisante.");
        img_free(b);
        return 1;
    }

    size_t n = (size_t)in->w * in->h * in->c;

    for (size_t i = 0; i < n; i++) {
        int a_blanc = in->px[i] >= seuil;
        int b_blanc = b->px[i] >= seuil;

        r->px[i] = (a_blanc && b_blanc) ? 255 : 0;
    }

    img_free(b);
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ============================================================
 * 2. OU LOGIQUE : union de deux images
 * ============================================================ */
static int a_ou(const Image *in, const Params *p, Sorties *s) {
    Image *b = par_image(p, "ref");
    if (!b) return 1;

    if (in->w != b->w || in->h != b->h || in->c != b->c) {
        erreur("Les deux images doivent avoir les mêmes dimensions et canaux.");
        img_free(b);
        return 1;
    }

    int seuil = par_int(p, "seuil", 128);
    Image *r = img_new(in->w, in->h, in->c);

    if (!r) {
        erreur("Mémoire insuffisante.");
        img_free(b);
        return 1;
    }

    size_t n = (size_t)in->w * in->h * in->c;

    for (size_t i = 0; i < n; i++) {
        int a_blanc = in->px[i] >= seuil;
        int b_blanc = b->px[i] >= seuil;

        r->px[i] = (a_blanc || b_blanc) ? 255 : 0;
    }

    img_free(b);
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ============================================================
 * 3. XOU LOGIQUE : OU exclusif
 * ============================================================ */
static int a_xou(const Image *in, const Params *p, Sorties *s) {
    Image *b = par_image(p, "ref");
    if (!b) return 1;

    if (in->w != b->w || in->h != b->h || in->c != b->c) {
        erreur("Les deux images doivent avoir les mêmes dimensions et canaux.");
        img_free(b);
        return 1;
    }

    int seuil = par_int(p, "seuil", 128);
    Image *r = img_new(in->w, in->h, in->c);

    if (!r) {
        erreur("Mémoire insuffisante.");
        img_free(b);
        return 1;
    }

    size_t n = (size_t)in->w * in->h * in->c;

    for (size_t i = 0; i < n; i++) {
        int a_blanc = in->px[i] >= seuil;
        int b_blanc = b->px[i] >= seuil;

        r->px[i] = (a_blanc != b_blanc) ? 255 : 0;
    }

    img_free(b);
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ============================================================
 * 4. NON LOGIQUE : complément d'une image
 * ============================================================ */
static int a_non(const Image *in, const Params *p, Sorties *s) {
    int seuil = par_int(p, "seuil", 128);

    Image *r = img_new(in->w, in->h, in->c);

    if (!r) {
        erreur("Mémoire insuffisante.");
        return 1;
    }

    size_t n = (size_t)in->w * in->h * in->c;

    for (size_t i = 0; i < n; i++) {
        r->px[i] = (in->px[i] >= seuil) ? 0 : 255;
    }

    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ============================================================
 * 5. ADDITION : addition de deux images
 * Formule : min(a + b, 255)
 * ============================================================ */
static int a_addition(const Image *in, const Params *p, Sorties *s) {
    Image *b = par_image(p, "ref");
    if (!b) return 1;

    if (in->w != b->w || in->h != b->h || in->c != b->c) {
        erreur("Les deux images doivent avoir les mêmes dimensions et canaux.");
        img_free(b);
        return 1;
    }

    Image *r = img_new(in->w, in->h, in->c);

    if (!r) {
        erreur("Mémoire insuffisante.");
        img_free(b);
        return 1;
    }

    size_t n = (size_t)in->w * in->h * in->c;

    for (size_t i = 0; i < n; i++) {
        int somme = in->px[i] + b->px[i];
        r->px[i] = clamp8(somme);
    }

    img_free(b);
    sortie_ajouter(s, "resultat", r);
    return 0;
}


/* ============================================================
 * 6. SOUSTRACTION : soustraction de deux images
 * Formule normale : max(a - b, 0)
 * Formule absolue : |a - b|
 * ============================================================ */
static int a_soustraction(const Image *in, const Params *p, Sorties *s) {
    Image *b = par_image(p, "ref");
    if (!b) return 1;

    if (in->w != b->w || in->h != b->h || in->c != b->c) {
        erreur("Les deux images doivent avoir les mêmes dimensions et canaux.");
        img_free(b);
        return 1;
    }

    int absolu = par_bool(p, "absolu", 0);

    Image *r = img_new(in->w, in->h, in->c);

    if (!r) {
        erreur("Mémoire insuffisante.");
        img_free(b);
        return 1;
    }

    size_t n = (size_t)in->w * in->h * in->c;

    for (size_t i = 0; i < n; i++) {
        int difference = (int)in->px[i] - (int)b->px[i];

        if (absolu) {
            difference = abs(difference);
        } else if (difference < 0) {
            difference = 0;
        }

        r->px[i] = clamp8(difference);
    }

    img_free(b);
    sortie_ajouter(s, "resultat", r);
    return 0;
}



/* ============================================================
 * 7. MULTIPLICATION : multiplication d'une image par un ratio
 * Formule : min(a * ratio, 255)
 * ============================================================ */
static int a_multiplication(const Image *in, const Params *p, Sorties *s) {
    double ratio = par_float(p, "ratio", 1.5);

    if (ratio < 0) {
        erreur("Le ratio doit être positif ou nul.");
        return 1;
    }

    Image *r = img_new(in->w, in->h, in->c);

    if (!r) {
        erreur("Mémoire insuffisante.");
        return 1;
    }

    size_t n = (size_t)in->w * in->h * in->c;

    for (size_t i = 0; i < n; i++) {
        double valeur = in->px[i] * ratio;
        r->px[i] = clamp8(valeur);
    }

    sortie_ajouter(s, "resultat", r);
    return 0;
}


/* ============================================================
 * 8. MELANGE : fusion de deux images
 * Formule : alpha * A + (1 - alpha) * B
 * ============================================================ */
static int a_melange(const Image *in, const Params *p, Sorties *s) {
    Image *b = par_image(p, "ref");
    if (!b) return 1;

    if (in->w != b->w || in->h != b->h || in->c != b->c) {
        erreur("Les deux images doivent avoir les mêmes dimensions et canaux.");
        img_free(b);
        return 1;
    }

    double alpha = par_float(p, "alpha", 0.5);

    if (alpha < 0.0 || alpha > 1.0) {
        erreur("Alpha doit être compris entre 0 et 1.");
        img_free(b);
        return 1;
    }

    Image *r = img_new(in->w, in->h, in->c);

    if (!r) {
        erreur("Mémoire insuffisante.");
        img_free(b);
        return 1;
    }

    size_t n = (size_t)in->w * in->h * in->c;

    for (size_t i = 0; i < n; i++) {
        double valeur = alpha * in->px[i]
                      + (1.0 - alpha) * b->px[i];

        r->px[i] = clamp8(valeur);
    }

    img_free(b);
    sortie_ajouter(s, "resultat", r);
    return 0;
}


/* ============================================================
 * 9. MOYENNE : moyenne de plusieurs images
 * Formule : R = (I1 + I2 + ... + In) / n
 * L'image courante est I1.
 * ============================================================ */
static int a_moyenne_images(const Image *in, const Params *p, Sorties *s) {
    const char *liste = par_str(p, "refs", "");

    if (!liste || !*liste) {
        erreur("Veuillez fournir les chemins des images supplementaires.");
        return 1;
    }

    char *copie = malloc(strlen(liste) + 1);
    if (!copie) {
        erreur("Memoire insuffisante.");
        return 1;
    }
    strcpy(copie, liste);

    size_t n = (size_t)in->w * in->h * in->c;
    double *somme = calloc(n, sizeof(double));

    if (!somme) {
        erreur("Memoire insuffisante.");
        free(copie);
        return 1;
    }

    /* Ajouter les pixels de l'image courante */
    for (size_t i = 0; i < n; i++) {
        somme[i] = in->px[i];
    }

    int nb_images = 1;
    char *chemin = strtok(copie, ",");

    while (chemin) {
        /* Ignorer les espaces au debut du chemin */
        while (isspace((unsigned char)*chemin)) {
            chemin++;
        }

        /* Ignorer les espaces a la fin du chemin */
        char *fin = chemin + strlen(chemin);
        while (fin > chemin && isspace((unsigned char)fin[-1])) {
            *--fin = '\0';
        }

        if (*chemin) {
            Image *im = img_read(chemin);

            if (!im) {
                erreur("Impossible de lire l'image : %s", chemin);
                free(somme);
                free(copie);
                return 1;
            }

            if (!img_meme_taille(in, im)) {
                erreur("Les images doivent avoir les memes dimensions et canaux.");
                img_free(im);
                free(somme);
                free(copie);
                return 1;
            }

            for (size_t i = 0; i < n; i++) {
                somme[i] += im->px[i];
            }

            nb_images++;
            img_free(im);
        }

        chemin = strtok(NULL, ",");
    }

    if (nb_images < 2) {
        erreur("Il faut au moins deux images.");
        free(somme);
        free(copie);
        return 1;
    }

    Image *r = img_new(in->w, in->h, in->c);

    if (!r) {
        erreur("Impossible de creer l'image resultat.");
        free(somme);
        free(copie);
        return 1;
    }

    for (size_t i = 0; i < n; i++) {
        r->px[i] = clamp8(somme[i] / nb_images);
    }

    free(somme);
    free(copie);

    sortie_ajouter(s, "moyenne", r);
    return 0;
}


/* ============================================================
 * 10. ZOOM PPV : zoom au plus proche voisin
 * Le pixel source le plus proche est recopie.
 * ============================================================ */
static int a_zoom_ppv(const Image *in, const Params *p, Sorties *s) {
    double facteur = par_float(p, "facteur", 2.0);

    if (!isfinite(facteur) || facteur <= 0.0) {
        erreur("Le facteur de zoom doit etre strictement positif.");
        return 1;
    }

    double largeur = in->w * facteur;
    double hauteur = in->h * facteur;

    if (!isfinite(largeur) || !isfinite(hauteur)
        || largeur > 2147483647.0 || hauteur > 2147483647.0) {
        erreur("Dimensions du zoom trop grandes.");
        return 1;
    }

    int nw = (int)(largeur + 0.5);
    int nh = (int)(hauteur + 0.5);

    if (nw < 1) nw = 1;
    if (nh < 1) nh = 1;

    Image *r = img_new(nw, nh, in->c);

    if (!r) {
        erreur("Impossible de creer l'image agrandie.");
        return 1;
    }

    for (int y = 0; y < nh; y++) {
        for (int x = 0; x < nw; x++) {

            /* Trouver le pixel source le plus proche */
            int sx = (int)(((double)x + 0.5) * in->w / nw);
            int sy = (int)(((double)y + 0.5) * in->h / nh);

            if (sx >= in->w) sx = in->w - 1;
            if (sy >= in->h) sy = in->h - 1;

            for (int c = 0; c < in->c; c++) {
                size_t source = ((size_t)sy * in->w + sx) * in->c + c;
                size_t destination = ((size_t)y * nw + x) * in->c + c;

                r->px[destination] = in->px[source];
            }
        }
    }

    sortie_ajouter(s, "zoom_ppv", r);
    return 0;
}


/* ============================================================
 * 11. ZOOM BILINEAIRE
 * Interpolation a partir des 4 pixels voisins.
 * ============================================================ */
static int a_zoom_bilineaire(const Image *in, const Params *p, Sorties *s) {
    double facteur = par_float(p, "facteur", 2.0);

    if (!isfinite(facteur) || facteur <= 0.0) {
        erreur("Le facteur de zoom doit etre strictement positif.");
        return 1;
    }

    double largeur = in->w * facteur;
    double hauteur = in->h * facteur;

    if (!isfinite(largeur) || !isfinite(hauteur)
        || largeur > 2147483647.0 || hauteur > 2147483647.0) {
        erreur("Dimensions du zoom trop grandes.");
        return 1;
    }

    int nw = (int)(largeur + 0.5);
    int nh = (int)(hauteur + 0.5);

    if (nw < 1) nw = 1;
    if (nh < 1) nh = 1;

    Image *r = img_new(nw, nh, in->c);

    if (!r) {
        erreur("Impossible de creer l'image agrandie.");
        return 1;
    }

    for (int y = 0; y < nh; y++) {
        for (int x = 0; x < nw; x++) {

            /* Position correspondante dans l'image originale */
            double sx = ((double)x + 0.5) * in->w / nw - 0.5;
            double sy = ((double)y + 0.5) * in->h / nh - 0.5;

            /* Ne pas sortir des limites de l'image */
            if (sx < 0.0) sx = 0.0;
            if (sy < 0.0) sy = 0.0;
            if (sx > in->w - 1) sx = in->w - 1;
            if (sy > in->h - 1) sy = in->h - 1;

            int x0 = (int)floor(sx);
            int y0 = (int)floor(sy);

            int x1 = x0 + 1;
            int y1 = y0 + 1;

            if (x1 >= in->w) x1 = in->w - 1;
            if (y1 >= in->h) y1 = in->h - 1;

            double dx = sx - x0;
            double dy = sy - y0;

            for (int c = 0; c < in->c; c++) {

                double p00 = in->px[((size_t)y0 * in->w + x0) * in->c + c];
                double p10 = in->px[((size_t)y0 * in->w + x1) * in->c + c];
                double p01 = in->px[((size_t)y1 * in->w + x0) * in->c + c];
                double p11 = in->px[((size_t)y1 * in->w + x1) * in->c + c];

                double haut = p00 * (1.0 - dx) + p10 * dx;
                double bas  = p01 * (1.0 - dx) + p11 * dx;

                double valeur = haut * (1.0 - dy) + bas * dy;

                size_t destination =
                    ((size_t)y * nw + x) * in->c + c;

                r->px[destination] = clamp8(valeur);
            }
        }
    }

    sortie_ajouter(s, "zoom_bilineaire", r);
    return 0;
}


/* ============================================================
 * 12. ZOOM BICUBIQUE : interpolation sur 16 pixels voisins
 * ============================================================ */

/* Fonction de poids bicubique */
static double poids_bicubique(double x) {
    x = fabs(x);

    if (x <= 1.0) {
        return 1.5 * x * x * x - 2.5 * x * x + 1.0;
    }

    if (x < 2.0) {
        return -0.5 * x * x * x + 2.5 * x * x
               - 4.0 * x + 2.0;
    }

    return 0.0;
}

static int a_zoom_bicubique(const Image *in, const Params *p, Sorties *s) {
    double facteur = par_float(p, "facteur", 2.0);

    if (!isfinite(facteur) || facteur <= 0.0) {
        erreur("Le facteur de zoom doit etre strictement positif.");
        return 1;
    }

    double largeur = in->w * facteur;
    double hauteur = in->h * facteur;

    if (!isfinite(largeur) || !isfinite(hauteur)
        || largeur > 2147483647.0 || hauteur > 2147483647.0) {
        erreur("Dimensions du zoom trop grandes.");
        return 1;
    }

    int nw = (int)(largeur + 0.5);
    int nh = (int)(hauteur + 0.5);

    if (nw < 1) nw = 1;
    if (nh < 1) nh = 1;

    Image *r = img_new(nw, nh, in->c);

    if (!r) {
        erreur("Impossible de creer l'image resultat.");
        return 1;
    }

    for (int y = 0; y < nh; y++) {
        for (int x = 0; x < nw; x++) {

            double sx = ((double)x + 0.5) * in->w / nw - 0.5;
            double sy = ((double)y + 0.5) * in->h / nh - 0.5;

            int ix = (int)floor(sx);
            int iy = (int)floor(sy);

            for (int c = 0; c < in->c; c++) {
                double somme = 0.0;
                double poids_total = 0.0;

                /* Parcourir les 16 pixels voisins */
                for (int j = -1; j <= 2; j++) {
                    for (int i = -1; i <= 2; i++) {

                        int px = ix + i;
                        int py = iy + j;

                        /* Gestion des bords */
                        if (px < 0) px = 0;
                        if (py < 0) py = 0;
                        if (px >= in->w) px = in->w - 1;
                        if (py >= in->h) py = in->h - 1;

                        double wx = poids_bicubique(sx - (ix + i));
                        double wy = poids_bicubique(sy - (iy + j));
                        double poids = wx * wy;

                        size_t index =
                            ((size_t)py * in->w + px) * in->c + c;

                        somme += in->px[index] * poids;
                        poids_total += poids;
                    }
                }

                double valeur = (poids_total != 0.0)
                    ? somme / poids_total : 0.0;

                size_t destination =
                    ((size_t)y * nw + x) * in->c + c;

                r->px[destination] = clamp8(valeur);
            }
        }
    }

    sortie_ajouter(s, "zoom_bicubique", r);
    return 0;
}




/* ============================================================
 * REGISTRE DES ALGORITHMES
 * ============================================================ */
static const Algo ALGOS[] = {

    {"et", "ET logique (intersection)", 2,
     "ref:image::Seconde image|seuil:int:128:Seuil de binarisation",
     "Pixel à 1 si 1 dans les deux images.", a_et},

    {"ou", "OU logique (union)", 2,
     "ref:image::Seconde image|seuil:int:128:Seuil de binarisation",
     "Pixel à 1 si 1 dans au moins une image.", a_ou},

    {"xou", "OU exclusif", 2,
     "ref:image::Seconde image|seuil:int:128:Seuil de binarisation",
     "Pixel à 1 si 1 dans une seule des images.", a_xou},

    {"non", "NON logique (complément)", 2,
     "seuil:int:128:Seuil de binarisation",
     "Inverse un masque binaire.", a_non},

    {"addition", "Addition de deux images", 2,
     "ref:image::Seconde image",
     "min(a + b, 255).", a_addition},

    {"soustraction", "Soustraction de deux images", 2,
     "ref:image::Seconde image|absolu:bool:false:Valeur absolue",
     "max(a - b, 0), ou valeur absolue de la différence.", a_soustraction},


    {"multiplication", "Multiplication par un ratio", 2,
     "ratio:float:1.5:Facteur multiplicateur",
     "Multiplie chaque pixel par le ratio, avec limitation à 255.",
     a_multiplication},

    {"melange", "Mélange de deux images", 2,
     "ref:image::Seconde image|alpha:float:0.5:Proportion de la première image",
     "Fusionne deux images selon alpha*A + (1-alpha)*B.",
     a_melange},

    {"moyenne_images", "Moyenne de plusieurs images", 2,
     "refs:images::Chemins des images supplementaires separes par des virgules",
     "Calcule la moyenne pixel par pixel de plusieurs images.",
     a_moyenne_images},

    {"zoom_ppv", "Zoom au plus proche voisin", 2,
     "facteur:float:2.0:Facteur de zoom",
     "Agrandit ou reduit une image en recopiant le pixel source le plus proche.",
     a_zoom_ppv},

    {"zoom_bilineaire", "Zoom bilineaire", 2,
     "facteur:float:2.0:Facteur de zoom",
     "Agrandit ou reduit une image par interpolation bilineaire.",
     a_zoom_bilineaire},

    {"zoom_bicubique", "Zoom bicubique", 2,
     "facteur:float:2.0:Facteur de zoom",
     "Agrandit ou reduit une image par interpolation bicubique sur 16 pixels voisins.",
     a_zoom_bicubique},

    {NULL, NULL, 0, NULL, NULL, NULL}
};

/* Déclaration du lot 2 */
const Lot LOT2 = {
    2,
    "Opérations arithmétiques, logiques et géométrie",
    ALGOS,
    NB_ELEM(ALGOS) - 1
};
