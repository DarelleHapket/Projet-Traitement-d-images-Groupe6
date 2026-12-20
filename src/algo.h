/* ===========================================================================
 * algo.h — Interface commune à tous les algorithmes (NE PAS MODIFIER seul)
 *
 * Chaque lot déclare un tableau d'Algo (voir lot1_histogramme.c pour un
 * exemple). Le programme principal lit ces tableaux pour construire les menus.
 *
 * Signature d'un algorithme :
 *     int mon_algo(const Image *in, const Params *p, Sorties *s);
 *   - in : image d'entrée (jamais modifiée)
 *   - p  : paramètres saisis par l'utilisateur (lire avec par_int, par_float…)
 *   - s  : on y ajoute les images résultats avec sortie_ajouter()
 *   - renvoie 0 si tout va bien, sinon appelle erreur(...) et renvoie 1.
 *   - le texte (statistiques, seuils trouvés…) est affiché avec printf.
 * ========================================================================= */
#ifndef ALGO_H
#define ALGO_H

#include "image.h"

/* ---------- Paramètres ---------- */
#define MAX_PARAMS 24
typedef struct { char nom[32]; char val[1200]; } Param;
typedef struct { Param t[MAX_PARAMS]; int n; } Params;

void        par_definir(Params *p, const char *nom, const char *val);
const char *par_str(const Params *p, const char *nom, const char *def);
int         par_int(const Params *p, const char *nom, int def);
double      par_float(const Params *p, const char *nom, double def);
int         par_bool(const Params *p, const char *nom, int def);
/* Charge l'image dont le chemin est dans le paramètre (NULL + erreur sinon) */
Image      *par_image(const Params *p, const char *nom);

/* ---------- Sorties ---------- */
#define MAX_SORTIES 6
typedef struct {
    Image *img[MAX_SORTIES];
    char   nom[MAX_SORTIES][40];   /* ex. "resultat", "module", "masque" */
    int    n;
} Sorties;

void sortie_ajouter(Sorties *s, const char *nom, Image *im);
void sorties_liberer(Sorties *s);

/* ---------- Erreurs ---------- */
void        erreur(const char *fmt, ...);
const char *derniere_erreur(void);

/* ---------- Description d'un algorithme ----------
 * params : liste "nom:type:défaut:Libellé" séparés par '|'
 *   types : int, float, bool, texte, image, images (liste de chemins séparés
 *           par des virgules), enum(a/b/c)
 *   ex.  "ksize:int:3:Taille du noyau (impair)|sigma:float:1.0:Écart-type" */
typedef int (*AlgoFn)(const Image *in, const Params *p, Sorties *s);

typedef struct {
    const char *id;          /* identifiant court, sans espace */
    const char *nom;         /* libellé affiché dans le menu */
    int         chapitre;    /* chapitre du cours */
    const char *params;      /* description des paramètres (voir ci-dessus) */
    const char *aide;        /* une phrase d'explication */
    AlgoFn      fn;
} Algo;

typedef struct {
    int          numero;
    const char  *titre;
    const Algo  *algos;
    int          nb;
} Lot;

/* Tableaux définis dans chaque fichier lotN_*.c */
extern const Lot LOT1, LOT2, LOT3, LOT4, LOT5, LOT6;

#define NB_LOTS 6
extern const Lot *const LOTS[NB_LOTS];
const Algo *algo_trouver(const char *id, int *lot);

/* Remplit p avec les valeurs par défaut décrites dans a->params */
void params_defaut(const Algo *a, Params *p);

/* Petite macro pour les tableaux : nombre d'éléments */
#define NB_ELEM(t) ((int)(sizeof(t) / sizeof((t)[0])))

#endif
