/* ===========================================================================
 * LOT 3 — Convolution, filtres linéaires, filtres non linéaires et bruit
 * Chapitre 3 du cours
 * Responsable : ____________________ (branche lot3)
 *
 * Tous les filtres traitent les images couleur canal par canal.
 * ========================================================================= */
#include "algo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* ===========================================================================
 * TRAVAIL À FAIRE : écrire les 12 algorithmes ci-dessous.
 * Les spécifications détaillées (formules, paramètres, sorties) sont dans
 * CAHIER_DES_CHARGES_6_MEMBRES.md, section « Lot 3 ».
 *
 * Pour chaque algorithme :
 *   1. écrire la fonction   static int a_xxx(const Image *in, const Params *p, Sorties *s)
 *   2. l'activer dans le tableau ALGOS[] en bas du fichier : ses lignes sont
 *      déjà prêtes, il suffit d'enlever les "//" au début de chacune
 *   3. compiler (make) et tester : ./traitimg <id> images/scene.pgm
 *   4. commit + push sur votre branche lot3
 *
 * Liste (identifiant — nom — paramètres "nom:type:défaut:libellé") :
 *  [ ]  1. convolution            Convolution avec un noyau au choix (chap. 3)
 *          Filtre linéaire spatial générique (masque non retourné).
 *          paramètres : noyau_predefini:enum(perso/identite/moyenne3/gauss3/sobel_x/sobel_y/prewitt_x/prewitt_y/laplacien4/laplacien8/rehausseur):perso:Noyau prédéfini|noyau:texte:0,0,0,0,1,0,0,0,0:Coefficients (k x k, ligne par ligne) si perso|normaliser:bool:false:Diviser par la somme des coefficients|bord:enum(replique/miroir/zero):replique:Gestion des bords
 *  [ ]  2. moyenneur              Filtre moyenneur (chap. 3)
 *          Coefficients 1/k² : lisse et floute.
 *          paramètres : taille:int:3:Taille du noyau (impaire)
 *  [ ]  3. gaussien               Filtre gaussien (chap. 3)
 *          G(u,v) = exp(-(u²+v²)/2σ²) normalisé.
 *          paramètres : taille:int:5:Taille du noyau (impaire)|sigma:float:1.0:Écart-type sigma
 *  [ ]  4. gaussien_separable     Filtre gaussien séparable (2 passes 1D) (chap. 3)
 *          Même résultat, plus rapide.
 *          paramètres : taille:int:5:Taille du noyau (impaire)|sigma:float:1.0:Écart-type sigma
 *  [ ]  5. rehaussement           Rehaussement des contours (masque flou) (chap. 3)
 *          out = in + a (in - flou).
 *          paramètres : intensite:float:1.0:Intensité|taille:int:5:Taille du flou|sigma:float:1.0:Sigma du flou
 *  [ ]  6. relief                 Effet de relief (emboss) (chap. 3)
 *          Noyau directionnel + 128.
 *          paramètres : aucun
 *  [ ]  7. median                 Filtre médian (chap. 3)
 *          Médiane du voisinage : supprime le bruit poivre et sel.
 *          paramètres : taille:int:3:Taille de la fenêtre (impaire)|bord:enum(replique/miroir/zero):replique:Gestion des bords
 *  [ ]  8. min                    Filtre minimum (chap. 3)
 *          Supprime les points blancs.
 *          paramètres : taille:int:3:Taille de la fenêtre (impaire)|bord:enum(replique/miroir/zero):replique:Gestion des bords
 *  [ ]  9. max                    Filtre maximum (chap. 3)
 *          Supprime les points noirs.
 *          paramètres : taille:int:3:Taille de la fenêtre (impaire)|bord:enum(replique/miroir/zero):replique:Gestion des bords
 *  [ ] 10. rang                   Filtre de rang (chap. 3)
 *          Généralise min, médian et max.
 *          paramètres : taille:int:3:Taille de la fenêtre (impaire)|rang:float:0.5:Rang (0=min, 0.5=médian, 1=max)|bord:enum(replique/miroir/zero):replique:Gestion des bords
 *  [ ] 11. bruit_sel_poivre       Ajout de bruit poivre et sel (chap. 3)
 *          Pour tester le filtre médian.
 *          paramètres : densite:float:0.05:Proportion de pixels touchés|part_noirs:float:0.5:Part de pixels noirs|graine:int:1234:Graine aléatoire
 *  [ ] 12. bruit_gaussien         Ajout de bruit gaussien (chap. 3)
 *          Bruit N(moyenne, sigma²) (Box-Muller).
 *          paramètres : sigma:float:20:Écart-type|moyenne:float:0:Moyenne|graine:int:1234:Graine aléatoire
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
//  {"convolution", "Convolution avec un noyau au choix", 3,
//   "noyau_predefini:enum(perso/identite/moyenne3/gauss3/sobel_x/sobel_y/prewitt_x/prewitt_y/laplacien4/laplacien8/rehausseur):perso:Noyau prédéfini|noyau:texte:0,0,0,0,1,0,0,0,0:Coefficients (k x k, ligne par ligne) si perso|normaliser:bool:false:Diviser par la somme des coefficients|bord:enum(replique/miroir/zero):replique:Gestion des bords",
//   "Filtre linéaire spatial générique (masque non retourné).", a_convolution},
//  {"moyenneur", "Filtre moyenneur", 3,
//   "taille:int:3:Taille du noyau (impaire)",
//   "Coefficients 1/k² : lisse et floute.", a_moyenneur},
//  {"gaussien", "Filtre gaussien", 3,
//   "taille:int:5:Taille du noyau (impaire)|sigma:float:1.0:Écart-type sigma",
//   "G(u,v) = exp(-(u²+v²)/2σ²) normalisé.", a_gaussien},
//  {"gaussien_separable", "Filtre gaussien séparable (2 passes 1D)", 3,
//   "taille:int:5:Taille du noyau (impaire)|sigma:float:1.0:Écart-type sigma",
//   "Même résultat, plus rapide.", a_gaussien_separable},
//  {"rehaussement", "Rehaussement des contours (masque flou)", 3,
//   "intensite:float:1.0:Intensité|taille:int:5:Taille du flou|sigma:float:1.0:Sigma du flou",
//   "out = in + a (in - flou).", a_rehaussement},
//  {"relief", "Effet de relief (emboss)", 3,
//   "",
//   "Noyau directionnel + 128.", a_relief},
//  {"median", "Filtre médian", 3,
//   "taille:int:3:Taille de la fenêtre (impaire)|bord:enum(replique/miroir/zero):replique:Gestion des bords",
//   "Médiane du voisinage : supprime le bruit poivre et sel.", a_median},
//  {"min", "Filtre minimum", 3,
//   "taille:int:3:Taille de la fenêtre (impaire)|bord:enum(replique/miroir/zero):replique:Gestion des bords",
//   "Supprime les points blancs.", a_min},
//  {"max", "Filtre maximum", 3,
//   "taille:int:3:Taille de la fenêtre (impaire)|bord:enum(replique/miroir/zero):replique:Gestion des bords",
//   "Supprime les points noirs.", a_max},
//  {"rang", "Filtre de rang", 3,
//   "taille:int:3:Taille de la fenêtre (impaire)|rang:float:0.5:Rang (0=min, 0.5=médian, 1=max)|bord:enum(replique/miroir/zero):replique:Gestion des bords",
//   "Généralise min, médian et max.", a_rang},
//  {"bruit_sel_poivre", "Ajout de bruit poivre et sel", 3,
//   "densite:float:0.05:Proportion de pixels touchés|part_noirs:float:0.5:Part de pixels noirs|graine:int:1234:Graine aléatoire",
//   "Pour tester le filtre médian.", a_bruit_sel_poivre},
//  {"bruit_gaussien", "Ajout de bruit gaussien", 3,
//   "sigma:float:20:Écart-type|moyenne:float:0:Moyenne|graine:int:1234:Graine aléatoire",
//   "Bruit N(moyenne, sigma²) (Box-Muller).", a_bruit_gaussien},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};

const Lot LOT3 = {3, "Convolution, filtres et bruit", ALGOS, NB_ELEM(ALGOS) - 1};
