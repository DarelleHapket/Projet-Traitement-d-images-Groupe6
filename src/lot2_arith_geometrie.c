
/* ===========================================================================
 * LOT 2 — Opérations arithmétiques / logiques et géométrie
 * Branche : lot2
 * =========================================================================== */

#include "algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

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

    {NULL, NULL, 0, NULL, NULL, NULL}
};

/* Déclaration du lot 2 */
const Lot LOT2 = {
    2,
    "Opérations arithmétiques, logiques et géométrie",
    ALGOS,
    NB_ELEM(ALGOS) - 1
};
