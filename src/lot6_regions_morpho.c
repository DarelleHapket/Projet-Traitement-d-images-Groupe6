/* ===========================================================================
 * LOT 6 — Segmentation en régions, images binaires, morphologie mathématique
 * Chapitres 6 et 7 du cours
 * Responsable : ____________________ (branche lot6)
 * ========================================================================= */
#include "algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* ===========================================================================
 * TRAVAIL À FAIRE : écrire les 18 algorithmes ci-dessous.
 * Les spécifications détaillées (formules, paramètres, sorties) sont dans
 * CAHIER_DES_CHARGES_6_MEMBRES.md, section « Lot 6 ».
 *
 * Pour chaque algorithme :
 *   1. écrire la fonction   static int a_xxx(const Image *in, const Params *p, Sorties *s)
 *   2. l'activer dans le tableau ALGOS[] en bas du fichier : ses lignes sont
 *      déjà prêtes, il suffit d'enlever les "//" au début de chacune
 *   3. compiler (make) et tester : ./traitimg <id> images/scene.pgm
 *   4. commit + push sur votre branche lot6
 *
 * Liste (identifiant — nom — paramètres "nom:type:défaut:libellé") :
 *  [ ]  1. division_fusion        Division-fusion (split and merge) (chap. 6)
 *          Découpe en quadtree puis fusionne les régions voisines homogènes.
 *          paramètres : seuil_variance:float:100:Variance max d'une région homogène|taille_min:int:4:Taille min d'un bloc
 *  [ ]  2. croissance_regions     Croissance de régions (chap. 6)
 *          Fait grandir des régions à partir de germes.
 *          paramètres : tolerance:float:20:Écart max à la moyenne de la région|germes:texte::Germes x,y;x,y (vide = automatique)
 *  [ ]  3. etiquetage             Étiquetage des composantes connexes (2 parcours) (chap. 7)
 *          Numérote chaque objet : 1er parcours + table d'équivalence.
 *          paramètres : connexite:enum(4/8):8:Connexité|seuil:int:128:Seuil de binarisation
 *  [ ]  4. etiquetage_1_parcours  Étiquetage des composantes connexes (1 parcours) (chap. 7)
 *          Propagation immédiate de chaque nouvel objet.
 *          paramètres : connexite:enum(4/8):8:Connexité|seuil:int:128:Seuil de binarisation
 *  [ ]  5. contours_binaires      Étiquetage des contours d'objets (chap. 7)
 *          Pixels objet touchant le fond, étiquetés en 8-connexité.
 *          paramètres : seuil:int:128:Seuil de binarisation
 *  [ ]  6. freeman                Codage de Freeman du contour (chap. 7)
 *          Chaîne de directions 0-7 du contour du premier objet.
 *          paramètres : connexite:enum(4/8):8:Connexité|seuil:int:128:Seuil de binarisation
 *  [ ]  7. hysteresis             Seuillage par hystérésis (chap. 7)
 *          Garde les pixels > haut et ceux > bas qui leur sont connectés.
 *          paramètres : seuil_bas:int:30:Seuil bas|seuil_haut:int:80:Seuil haut
 *  [ ]  8. distance               Transformée de distance (chap. 7)
 *          Distance de chaque pixel objet au fond.
 *          paramètres : distance:enum(d4/d8):d8:Distance D4 (Manhattan) ou D8 (échiquier)|seuil:int:128:Seuil de binarisation
 *  [ ]  9. erosion                Érosion (chap. 7)
 *          Rétrécit les objets.
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation
 *  [ ] 10. dilatation             Dilatation (chap. 7)
 *          Grossit les objets, bouche les trous.
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation
 *  [ ] 11. ouverture              Ouverture (chap. 7)
 *          Érosion puis dilatation : enlève les petits objets.
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation
 *  [ ] 12. fermeture              Fermeture (chap. 7)
 *          Dilatation puis érosion : bouche les trous.
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation
 *  [ ] 13. gradient_interne       Gradient morphologique interne (chap. 7)
 *          Image - érodée.
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation
 *  [ ] 14. gradient_externe       Gradient morphologique externe (chap. 7)
 *          Dilatée - image.
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation
 *  [ ] 15. gradient_morpho        Gradient morphologique (chap. 7)
 *          Dilatée - érodée.
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation
 *  [ ] 16. chapeau_blanc          Chapeau haut-de-forme blanc (top-hat) (chap. 7)
 *          Image - ouverture : petits objets clairs.
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation
 *  [ ] 17. chapeau_noir           Chapeau haut-de-forme noir (black-hat) (chap. 7)
 *          Fermeture - image : petits détails sombres.
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation
 *  [ ] 18. squelette              Squelette morphologique (chap. 7)
 *          Union des (érodée - ouverture de l'érodée).
 *          paramètres : element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|seuil:int:128:Seuil de binarisation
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
//  {"division_fusion", "Division-fusion (split and merge)", 6,
//   "seuil_variance:float:100:Variance max d'une région homogène|taille_min:int:4:Taille min d'un bloc",
//   "Découpe en quadtree puis fusionne les régions voisines homogènes.", a_division_fusion},
//  {"croissance_regions", "Croissance de régions", 6,
//   "tolerance:float:20:Écart max à la moyenne de la région|germes:texte::Germes x,y;x,y (vide = automatique)",
//   "Fait grandir des régions à partir de germes.", a_croissance},
//  {"etiquetage", "Étiquetage des composantes connexes (2 parcours)", 7,
//   "connexite:enum(4/8):8:Connexité|seuil:int:128:Seuil de binarisation",
//   "Numérote chaque objet : 1er parcours + table d'équivalence.", a_etiquetage},
//  {"etiquetage_1_parcours", "Étiquetage des composantes connexes (1 parcours)", 7,
//   "connexite:enum(4/8):8:Connexité|seuil:int:128:Seuil de binarisation",
//   "Propagation immédiate de chaque nouvel objet.", a_etiquetage_1p},
//  {"contours_binaires", "Étiquetage des contours d'objets", 7,
//   "seuil:int:128:Seuil de binarisation",
//   "Pixels objet touchant le fond, étiquetés en 8-connexité.", a_contours_binaires},
//  {"freeman", "Codage de Freeman du contour", 7,
//   "connexite:enum(4/8):8:Connexité|seuil:int:128:Seuil de binarisation",
//   "Chaîne de directions 0-7 du contour du premier objet.", a_freeman},
//  {"hysteresis", "Seuillage par hystérésis", 7,
//   "seuil_bas:int:30:Seuil bas|seuil_haut:int:80:Seuil haut",
//   "Garde les pixels > haut et ceux > bas qui leur sont connectés.", a_hysteresis},
//  {"distance", "Transformée de distance", 7,
//   "distance:enum(d4/d8):d8:Distance D4 (Manhattan) ou D8 (échiquier)|seuil:int:128:Seuil de binarisation",
//   "Distance de chaque pixel objet au fond.", a_distance},
//  {"erosion", "Érosion", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation",
//   "Rétrécit les objets.", a_erosion},
//  {"dilatation", "Dilatation", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation",
//   "Grossit les objets, bouche les trous.", a_dilatation},
//  {"ouverture", "Ouverture", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation",
//   "Érosion puis dilatation : enlève les petits objets.", a_ouverture},
//  {"fermeture", "Fermeture", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation",
//   "Dilatation puis érosion : bouche les trous.", a_fermeture},
//  {"gradient_interne", "Gradient morphologique interne", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation",
//   "Image - érodée.", a_grad_int},
//  {"gradient_externe", "Gradient morphologique externe", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation",
//   "Dilatée - image.", a_grad_ext},
//  {"gradient_morpho", "Gradient morphologique", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation",
//   "Dilatée - érodée.", a_grad_morpho},
//  {"chapeau_blanc", "Chapeau haut-de-forme blanc (top-hat)", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation",
//   "Image - ouverture : petits objets clairs.", a_chapeau_blanc},
//  {"chapeau_noir", "Chapeau haut-de-forme noir (black-hat)", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|mode:enum(binaire/gris):binaire:Image binaire (seuil 128) ou niveaux de gris|seuil:int:128:Seuil de binarisation",
//   "Fermeture - image : petits détails sombres.", a_chapeau_noir},
//  {"squelette", "Squelette morphologique", 7,
//   "element:enum(croix/carre/disque):croix:Élément structurant|taille:int:3:Taille (impaire)|seuil:int:128:Seuil de binarisation",
//   "Union des (érodée - ouverture de l'érodée).", a_squelette},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};

const Lot LOT6 = {6, "Régions, images binaires et morphologie", ALGOS, NB_ELEM(ALGOS) - 1};
