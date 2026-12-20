/* ===========================================================================
 * LOT 1 — Socle, statistiques, histogramme et transformations ponctuelles
 * Chapitres 1 et 2 du cours
 * Responsable : ____________________ (branche lot1)
 * ========================================================================= */
#include "algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* ===========================================================================
 * TRAVAIL À FAIRE : écrire les 18 algorithmes ci-dessous.
 * Les spécifications détaillées (formules, paramètres, sorties) sont dans
 * CAHIER_DES_CHARGES_6_MEMBRES.md, section « Lot 1 ».
 *
 * Pour chaque algorithme :
 *   1. écrire la fonction   static int a_xxx(const Image *in, const Params *p, Sorties *s)
 *   2. l'activer dans le tableau ALGOS[] en bas du fichier : ses lignes sont
 *      déjà prêtes, il suffit d'enlever les "//" au début de chacune
 *   3. compiler (make) et tester : ./traitimg <id> images/scene.pgm
 *   4. commit + push sur votre branche lot1
 *
 * Liste (identifiant — nom — paramètres "nom:type:défaut:libellé") :
 *  [ ]  1. info                   Informations sur l'image (chap. 1)
 *          Dimensions, canaux, min/max, taille mémoire.
 *          paramètres : aucun
 *  [ ]  2. histogramme            Histogramme (nombre de pixels par niveau) (chap. 2)
 *          H(k) = nombre de pixels de niveau k, + histogramme cumulé.
 *          paramètres : canal:enum(gris/r/v/b):gris:Canal
 *  [ ]  3. stats                  Statistiques (luminance, contraste, médiane) (chap. 2)
 *          Moyenne, écart-type, min, max, dynamique, médiane.
 *          paramètres : canal:enum(gris/r/v/b):gris:Canal
 *  [ ]  4. gris                   Conversion couleur -> niveaux de gris (chap. 2)
 *          Y = 0.299 R + 0.587 G + 0.114 B.
 *          paramètres : aucun
 *  [ ]  5. canal                  Extraction d'un canal R, V ou B (chap. 2)
 *          Garde une seule composante couleur.
 *          paramètres : canal:enum(r/v/b):r:Canal
 *  [ ]  6. quantification         Quantification (réduction des niveaux) (chap. 1)
 *          Ramène l'image à 2^bits niveaux de gris.
 *          paramètres : bits:int:4:Nombre de bits (1 à 8)
 *  [ ]  7. sous_echantillonnage   Sous-échantillonnage (échantillonnage spatial) (chap. 1)
 *          Réduit la résolution spatiale.
 *          paramètres : facteur:int:2:Facteur (garde 1 pixel sur f)
 *  [ ]  8. luminosite             Modification de la luminosité (chap. 2)
 *          out = in + d (décale l'histogramme).
 *          paramètres : decalage:int:50:Valeur ajoutée (-255 à 255)
 *  [ ]  9. negatif                Négatif (inversion) (chap. 2)
 *          out = 255 - in.
 *          paramètres : aucun
 *  [ ] 10. etirement              Étirement linéaire de l'histogramme (chap. 2)
 *          [min, max] -> [0, 255].
 *          paramètres : aucun
 *  [ ] 11. saturation             Transformation linéaire avec saturation (chap. 2)
 *          < Smin -> 0, > Smax -> 255, linéaire entre les deux.
 *          paramètres : smin:int:50:Smin|smax:int:200:Smax
 *  [ ] 12. morceaux               Transformation linéaire par morceaux (chap. 2)
 *          Courbe passant par (0,0), P1, P2, (255,255).
 *          paramètres : p1x:int:64:Point 1 x|p1y:int:32:Point 1 y|p2x:int:192:Point 2 x|p2y:int:224:Point 2 y
 *  [ ] 13. gamma                  Correction gamma (chap. 2)
 *          out = 255 (in/255)^gamma.
 *          paramètres : gamma:float:0.5:Gamma (<1 éclaircit, >1 assombrit)
 *  [ ] 14. egalisation            Égalisation d'histogramme globale (chap. 2)
 *          Histogramme -> normalisation -> cumul -> transformation.
 *          paramètres : aucun
 *  [ ] 15. egalisation_locale     Égalisation d'histogramme locale (chap. 2)
 *          Égalisation dans une fenêtre glissante.
 *          paramètres : fenetre:int:7:Taille de la fenêtre (impaire)
 *  [ ] 16. specification          Spécification d'histogramme (chap. 2)
 *          Donne à l'image l'histogramme de l'image de référence.
 *          paramètres : ref:image::Image de référence
 *  [ ] 17. lut                    Transformation par LUT personnalisée (chap. 2)
 *          Applique une table de correspondance.
 *          paramètres : table:texte::256 valeurs séparées par des virgules (vide = exemple)
 *  [ ] 18. etirement_auto         Étirement robuste par percentiles (chap. 2)
 *          Ignore les pixels extrêmes puis étire.
 *          paramètres : bas:float:1:Percentile bas (%)|haut:float:99:Percentile haut (%)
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
static const Algo ALGOS[] = {
//  {"info", "Informations sur l'image", 1,
//   "",
//   "Dimensions, canaux, min/max, taille mémoire.", a_info},
//  {"histogramme", "Histogramme (nombre de pixels par niveau)", 2,
//   "canal:enum(gris/r/v/b):gris:Canal",
//   "H(k) = nombre de pixels de niveau k, + histogramme cumulé.", a_histogramme},
//  {"stats", "Statistiques (luminance, contraste, médiane)", 2,
//   "canal:enum(gris/r/v/b):gris:Canal",
//   "Moyenne, écart-type, min, max, dynamique, médiane.", a_stats},
//  {"gris", "Conversion couleur -> niveaux de gris", 2,
//   "",
//   "Y = 0.299 R + 0.587 G + 0.114 B.", a_gris},
//  {"canal", "Extraction d'un canal R, V ou B", 2,
//   "canal:enum(r/v/b):r:Canal",
//   "Garde une seule composante couleur.", a_canal},
//  {"quantification", "Quantification (réduction des niveaux)", 1,
//   "bits:int:4:Nombre de bits (1 à 8)",
//   "Ramène l'image à 2^bits niveaux de gris.", a_quantifier},
//  {"sous_echantillonnage", "Sous-échantillonnage (échantillonnage spatial)", 1,
//   "facteur:int:2:Facteur (garde 1 pixel sur f)",
//   "Réduit la résolution spatiale.", a_sous_echantillonner},
//  {"luminosite", "Modification de la luminosité", 2,
//   "decalage:int:50:Valeur ajoutée (-255 à 255)",
//   "out = in + d (décale l'histogramme).", a_luminosite},
//  {"negatif", "Négatif (inversion)", 2,
//   "",
//   "out = 255 - in.", a_negatif},
//  {"etirement", "Étirement linéaire de l'histogramme", 2,
//   "",
//   "[min, max] -> [0, 255].", a_etirement},
//  {"saturation", "Transformation linéaire avec saturation", 2,
//   "smin:int:50:Smin|smax:int:200:Smax",
//   "< Smin -> 0, > Smax -> 255, linéaire entre les deux.", a_saturation},
//  {"morceaux", "Transformation linéaire par morceaux", 2,
//   "p1x:int:64:Point 1 x|p1y:int:32:Point 1 y|p2x:int:192:Point 2 x|p2y:int:224:Point 2 y",
//   "Courbe passant par (0,0), P1, P2, (255,255).", a_morceaux},
//  {"gamma", "Correction gamma", 2,
//   "gamma:float:0.5:Gamma (<1 éclaircit, >1 assombrit)",
//   "out = 255 (in/255)^gamma.", a_gamma},
//  {"egalisation", "Égalisation d'histogramme globale", 2,
//   "",
//   "Histogramme -> normalisation -> cumul -> transformation.", a_egalisation},
//  {"egalisation_locale", "Égalisation d'histogramme locale", 2,
//   "fenetre:int:7:Taille de la fenêtre (impaire)",
//   "Égalisation dans une fenêtre glissante.", a_egalisation_locale},
//  {"specification", "Spécification d'histogramme", 2,
//   "ref:image::Image de référence",
//   "Donne à l'image l'histogramme de l'image de référence.", a_specification},
//  {"lut", "Transformation par LUT personnalisée", 2,
//   "table:texte::256 valeurs séparées par des virgules (vide = exemple)",
//   "Applique une table de correspondance.", a_lut},
//  {"etirement_auto", "Étirement robuste par percentiles", 2,
//   "bas:float:1:Percentile bas (%)|haut:float:99:Percentile haut (%)",
//   "Ignore les pixels extrêmes puis étire.", a_etirement_auto},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};

const Lot LOT1 = {1, "Histogramme et transformations ponctuelles", ALGOS, NB_ELEM(ALGOS) - 1};
