/* ===========================================================================
 * LOT 2 — Opérations arithmétiques / logiques et géométrie (interpolation)
 * Chapitre 2 du cours
 * Responsable : ____________________ (branche lot2)
 * ========================================================================= */
#include "algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* ===========================================================================
 * TRAVAIL À FAIRE : écrire les 16 algorithmes ci-dessous.
 * Les spécifications détaillées (formules, paramètres, sorties) sont dans
 * CAHIER_DES_CHARGES_6_MEMBRES.md, section « Lot 2 ».
 *
 * Pour chaque algorithme :
 *   1. écrire la fonction   static int a_xxx(const Image *in, const Params *p, Sorties *s)
 *   2. l'activer dans le tableau ALGOS[] en bas du fichier : ses lignes sont
 *      déjà prêtes, il suffit d'enlever les "//" au début de chacune
 *   3. compiler (make) et tester : ./traitimg <id> images/scene.pgm
 *   4. commit + push sur votre branche lot2
 *
 * Liste (identifiant — nom — paramètres "nom:type:défaut:libellé") :
 *  [ ]  1. et                     ET logique (intersection) (chap. 2)
 *          Pixel à 1 si 1 dans les deux images.
 *          paramètres : ref:image::Seconde image|seuil:int:128:Seuil de binarisation
 *  [ ]  2. ou                     OU logique (union) (chap. 2)
 *          Pixel à 1 si 1 dans au moins une image.
 *          paramètres : ref:image::Seconde image|seuil:int:128:Seuil de binarisation
 *  [ ]  3. xou                    OU exclusif (chap. 2)
 *          Pixel à 1 si 1 dans une seule des images.
 *          paramètres : ref:image::Seconde image|seuil:int:128:Seuil de binarisation
 *  [ ]  4. non                    NON logique (complément) (chap. 2)
 *          Inverse un masque binaire.
 *          paramètres : seuil:int:128:Seuil de binarisation
 *  [ ]  5. addition               Addition de deux images (chap. 2)
 *          min(a + b, 255).
 *          paramètres : ref:image::Seconde image
 *  [ ]  6. soustraction           Soustraction de deux images (chap. 2)
 *          max(a - b, 0) : détection de mouvement / défauts.
 *          paramètres : ref:image::Seconde image|absolu:bool:false:Valeur absolue |a-b|
 *  [ ]  7. multiplication         Multiplication par un ratio (chap. 2)
 *          min(a x ratio, 255).
 *          paramètres : ratio:float:1.5:Ratio
 *  [ ]  8. melange                Mélange pondéré de deux images (chap. 2)
 *          alpha a + (1 - alpha) b.
 *          paramètres : ref:image::Seconde image|alpha:float:0.5:Poids alpha (0 à 1)
 *  [ ]  9. moyenne_images         Moyenne de N images (réduction du bruit) (chap. 2)
 *          (1/N) somme des images.
 *          paramètres : refs:images::Autres images (chemins séparés par des virgules)
 *  [ ] 10. zoom_ppv               Redimensionnement plus proche voisin (chap. 2)
 *          Duplication des pixels (effet d'escalier).
 *          paramètres : echelle:float:2.0:Facteur d'échelle
 *  [ ] 11. zoom_bilineaire        Redimensionnement bilinéaire (chap. 2)
 *          Interpolation sur 4 voisins.
 *          paramètres : echelle:float:2.0:Facteur d'échelle
 *  [ ] 12. zoom_bicubique         Redimensionnement bicubique (chap. 2)
 *          Interpolation sur 16 voisins (noyau cubique).
 *          paramètres : echelle:float:2.0:Facteur d'échelle
 *  [ ] 13. miroir                 Miroir (symétrie) (chap. 2)
 *          Retournement horizontal, vertical ou les deux.
 *          paramètres : axe:enum(h/v/les_deux):h:Axe
 *  [ ] 14. rotation90             Rotation de 90, 180 ou 270 degrés (chap. 2)
 *          Rotation exacte par multiples de 90 degrés.
 *          paramètres : quarts:int:1:Nombre de quarts de tour (sens horaire)
 *  [ ] 15. rotation               Rotation d'un angle quelconque (chap. 2)
 *          Rotation autour du centre, interpolation bilinéaire.
 *          paramètres : angle:float:30:Angle en degrés|fond:int:0:Valeur du fond
 *  [ ] 16. recadrage              Recadrage (zone d'intérêt) (chap. 2)
 *          Extrait un rectangle de l'image.
 *          paramètres : x:int:0:x du coin|y:int:0:y du coin|largeur:int:64:Largeur|hauteur:int:64:Hauteur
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



/* ------------------------------------------------------------- registre
 * Pour activer un algorithme : enlevez les "//" de ses lignes (une fois sa
 * fonction écrite). Ne touchez pas à la dernière ligne {NULL, ...}.
 * ------------------------------------------------------------------------- */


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


 static const Algo ALGOS[] = {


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

    // Les autres algorithmes seront ajoutés après leur implémentation.

    {NULL, NULL, 0, NULL, NULL, NULL}
};
ip
//  {"et", "ET logique (intersection)", 2,
//   "ref:image::Seconde image|seuil:int:128:Seuil de binarisation",
//   "Pixel à 1 si 1 dans les deux images.", a_et},
//  {"ou", "OU logique (union)", 2,
//   "ref:image::Seconde image|seuil:int:128:Seuil de binarisation",
//   "Pixel à 1 si 1 dans au moins une image.", a_ou},
//  {"xou", "OU exclusif", 2,
//   "ref:image::Seconde image|seuil:int:128:Seuil de binarisation",
//   "Pixel à 1 si 1 dans une seule des images.", a_xou},
//  {"non", "NON logique (complément)", 2,
//   "seuil:int:128:Seuil de binarisation",
//   "Inverse un masque binaire.", a_non},
//  {"addition", "Addition de deux images", 2,
//   "ref:image::Seconde image",
//   "min(a + b, 255).", a_addition},
//  {"soustraction", "Soustraction de deux images", 2,
//   "ref:image::Seconde image|absolu:bool:false:Valeur absolue |a-b|",
//   "max(a - b, 0) : détection de mouvement / défauts.", a_soustraction},
//  {"multiplication", "Multiplication par un ratio", 2,
//   "ratio:float:1.5:Ratio",
//   "min(a x ratio, 255).", a_multiplication},
//  {"melange", "Mélange pondéré de deux images", 2,
//   "ref:image::Seconde image|alpha:float:0.5:Poids alpha (0 à 1)",
//   "alpha a + (1 - alpha) b.", a_melange},
//  {"moyenne_images", "Moyenne de N images (réduction du bruit)", 2,
//   "refs:images::Autres images (chemins séparés par des virgules)",
//   "(1/N) somme des images.", a_moyenne},
//  {"zoom_ppv", "Redimensionnement plus proche voisin", 2,
//   "echelle:float:2.0:Facteur d'échelle",
//   "Duplication des pixels (effet d'escalier).", a_ppv},
//  {"zoom_bilineaire", "Redimensionnement bilinéaire", 2,
//   "echelle:float:2.0:Facteur d'échelle",
//   "Interpolation sur 4 voisins.", a_bilin},
//  {"zoom_bicubique", "Redimensionnement bicubique", 2,
//   "echelle:float:2.0:Facteur d'échelle",
//   "Interpolation sur 16 voisins (noyau cubique).", a_bicub},
//  {"miroir", "Miroir (symétrie)", 2,
//   "axe:enum(h/v/les_deux):h:Axe",
//   "Retournement horizontal, vertical ou les deux.", a_miroir},
//  {"rotation90", "Rotation de 90, 180 ou 270 degrés", 2,
//   "quarts:int:1:Nombre de quarts de tour (sens horaire)",
//   "Rotation exacte par multiples de 90 degrés.", a_rotation90},
//  {"rotation", "Rotation d'un angle quelconque", 2,
//   "angle:float:30:Angle en degrés|fond:int:0:Valeur du fond",
//   "Rotation autour du centre, interpolation bilinéaire.", a_rotation},
//  {"recadrage", "Recadrage (zone d'intérêt)", 2,
//   "x:int:0:x du coin|y:int:0:y du coin|largeur:int:64:Largeur|hauteur:int:64:Hauteur",
//   "Extrait un rectangle de l'image.", a_recadrer},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};

const Lot LOT2 = {2, "Opérations arithmétiques, logiques et géométrie", ALGOS, NB_ELEM(ALGOS) - 1};
