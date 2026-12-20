# Cahier des charges — Projet de Traitement d'Images (groupe de 6)

**Répartition des algorithmes du cours en 6 lots + règles de travail en équipe**

Version 1.0 — document de référence de l'équipe. **À lire en entier avant d'écrire la moindre ligne de code.**

---

## Sommaire

1. [Le projet en 30 secondes](#1-le-projet-en-30-secondes)
2. [Architecture du logiciel](#2-architecture-du-logiciel)
3. [Le contrat : comment écrire un algorithme](#3-le-contrat--comment-écrire-un-algorithme)
4. [Les outils du socle commun](#4-les-outils-du-socle-commun)
5. [Organisation du dépôt : qui touche à quoi](#5-organisation-du-dépôt--qui-touche-à-quoi)
6. [Répartition des 6 lots](#6-répartition-des-6-lots)
7. [Fiches détaillées par lot](#7-fiches-détaillées-par-lot)
8. [Workflow Git](#8-workflow-git)
9. [Jalons](#9-jalons)
10. [Tests](#10-tests)
11. [Checklist avant la Pull Request](#11-checklist-avant-la-pull-request)
12. [Pièges classiques et FAQ](#12-pièges-classiques-et-faq)

---

## 1. Le projet en 30 secondes

Nous sommes **6**. Le projet est **un seul logiciel en C**, `traitimg`, qui regroupe **toutes les opérations du cours** (chapitres 1 à 7) : manipulation d'histogramme, transformations ponctuelles, opérations entre images, géométrie, convolution, filtres, Fourier, contours, segmentation, images binaires et morphologie.

- Le **socle commun** (lecture/écriture des images, menu, outils de calcul) est **déjà écrit** et fourni sur `main`.
- Chaque membre prend **un lot** et **implémente lui-même** les algorithmes de ce lot dans **un seul fichier** : `src/lotN_*.c`.
- Chaque membre travaille sur **sa branche** `lotN`, pousse son travail et ouvre une **Pull Request**. Le coordinateur relit et **fusionne** dans `main`.
- Une fois les 6 lots fusionnés, le logiciel contient les **92 algorithmes**, accessibles par un menu.

**Règles d'or :**

> 1. Tu ne modifies **que ton fichier** `src/lotN_*.c`.
> 2. Tu ne pousses **jamais** directement sur `main`.
> 3. Tu respectes **exactement** les identifiants, paramètres et sorties de ta fiche (section 7) : le menu, les tests et la démonstration en dépendent.
> 4. **C uniquement**, aucune bibliothèque externe (seulement la bibliothèque standard et `libm`).

---

## 2. Architecture du logiciel

```
                 ┌──────────────────────────────────────────┐
                 │  main.c : menu interactif + ligne de     │
                 │  commande (charger, choisir, paramètres, │
                 │  enregistrer, enchaîner, annuler)        │
                 └───────────────────┬──────────────────────┘
                                     │ lit les tableaux ALGOS[] des 6 lots
     ┌─────────┬─────────┬───────────┼──────────┬──────────┬─────────┐
     ▼         ▼         ▼           ▼          ▼          ▼
   lot1_     lot2_     lot3_       lot4_      lot5_      lot6_
 histogramme arith_   filtres    fourier_   contours   regions_
            geometrie            seuillage             morpho
     └─────────┴─────────┴───────────┬──────────┴──────────┴─────────┘
                                     │ utilisent
                 ┌───────────────────▼──────────────────────┐
                 │  image.c / algo.c : socle commun         │
                 │  Image, PGM/PPM, Plan, convolution,      │
                 │  histogramme, bords, aléatoire, params   │
                 └──────────────────────────────────────────┘
```

Le menu se construit **automatiquement** à partir du tableau `ALGOS[]` de chaque lot : quand tu ajoutes un algorithme dans ce tableau, il apparaît dans le menu, dans `./traitimg --liste` et dans les tests, **sans rien modifier d'autre**.

---

## 3. Le contrat : comment écrire un algorithme

> Cette section est **normative**. Un algorithme qui ne la respecte pas ne sera pas fusionné.

### 3.1 Signature obligatoire

```c
static int a_mon_algo(const Image *in, const Params *p, Sorties *s);
```

| Élément | Rôle |
|---|---|
| `in` | image d'entrée, **jamais modifiée** (lecture seule) |
| `p` | paramètres saisis par l'utilisateur (ou valeurs par défaut) |
| `s` | on y **ajoute** les images résultats avec `sortie_ajouter(s, "nom", image)` |
| valeur de retour | `0` si succès ; sinon appeler `erreur("message")` et renvoyer `1` |

Le texte destiné à l'utilisateur (seuil trouvé, statistiques, liste de droites…) est affiché avec `printf`, en commençant les lignes par deux espaces.

### 3.2 Déclaration dans le registre

En bas de ton fichier, le tableau `ALGOS[]` contient **déjà** les lignes de tous tes algorithmes, **commentées avec `//`**, suivies d'une ligne de fin `{NULL, ...}`. Quand la fonction d'un algorithme est écrite, **enlève les `//` de ses 3 lignes** : rien d'autre à faire.

```c
static const Algo ALGOS[] = {
    {"median", "Filtre médian", 3,                        /* ← activé : les // sont enlevés */
     "taille:int:3:Taille de la fenêtre (impaire)|bord:enum(replique/miroir/zero):replique:Gestion des bords",
     "Médiane du voisinage : supprime le bruit poivre et sel.", a_median},
//  {"min", "Filtre minimum", 3,                          /* ← pas encore écrit */
//   "taille:int:3:Taille de la fenêtre (impaire)|bord:enum(replique/miroir/zero):replique:Gestion des bords",
//   "Supprime les points blancs.", a_min},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};
```

Format d'une ligne :

```c
{"gaussien", "Filtre gaussien", 3,                                   /* id, nom affiché, chapitre */
 "taille:int:5:Taille du noyau (impaire)|sigma:float:1.0:Écart-type sigma",  /* paramètres */
 "G(u,v) = exp(-(u²+v²)/2σ²) normalisé.", a_gaussien},              /* aide, fonction */
```

**Ne change ni l'`id`, ni les noms des paramètres, ni leurs valeurs par défaut** : ils sont imposés par ta fiche et utilisés par `tests/tester_tout.sh`.

### 3.3 Paramètres

Chaîne `"nom:type:défaut:Libellé"`, avec plusieurs paramètres séparés par `|`.

| Type | Lecture dans le code | Exemple de saisie |
|---|---|---|
| `int` | `par_int(p, "taille", 3)` | `taille=5` |
| `float` | `par_float(p, "sigma", 1.0)` (accepte `1,5` et `1.5`) | `sigma=1.5` |
| `bool` | `par_bool(p, "absolu", 0)` | `absolu=true` |
| `enum(a/b/c)` | `par_str(p, "type", "a")` puis `strcmp` | `type=gaussien` |
| `texte` | `par_str(p, "seuils", "85,170")` | `seuils=60,120,190` |
| `image` | `Image *ref = par_image(p, "ref");` (NULL + message si erreur) | `ref=images/b.pgm` |
| `images` | `par_str(p, "refs", "")` puis découpage aux virgules | `refs=a.pgm,b.pgm` |

**Validation obligatoire** : tout paramètre hors bornes donne `erreur("explication claire"); return 1;`. Le programme ne doit jamais planter.

### 3.4 Sorties

- Noms imposés par ta fiche (`resultat`, `masque`, `histogramme`…). Le programme enregistre `resultats/NNN_<id>_<nom>.pgm` (gris) ou `.ppm` (couleur).
- Une sortie **binaire** vaut **exactement 0 ou 255** (jamais 0/1 : on doit la voir à l'écran).
- Une valeur signée (gradient, Laplacien) s'affiche **décalée de +128** ou **en valeur absolue**.
- Taille de sortie = taille d'entrée, **sauf** pour les opérations géométriques et le spectre (taille paddée).
- `sortie_ajouter` prend possession de l'image : **ne la libère pas** ensuite. Libère par contre toutes tes images intermédiaires (`img_free`, `plan_free`, `free`).

### 3.5 Images couleur

Sauf indication contraire de la fiche :
- filtres et transformations ponctuelles : **canal par canal** (le résultat reste en couleur) ;
- contours, seuillage, Fourier « analyse », binaire et morphologie : **conversion en gris** d'abord (`img_gris`).

### 3.6 Exemple complet

```c
static int a_gamma(const Image *in, const Params *p, Sorties *s) {
    double g = par_float(p, "gamma", 0.5);
    if (g <= 0) { erreur("gamma doit être > 0"); return 1; }
    unsigned char lut[256];
    for (int v = 0; v < 256; v++) lut[v] = clamp8(255.0 * pow(v / 255.0, g));
    Image *r = img_copy(in);
    for (size_t i = 0; i < (size_t)in->w * in->h * in->c; i++) r->px[i] = lut[in->px[i]];
    sortie_ajouter(s, "resultat", r);
    return 0;
}
```

---

## 4. Les outils du socle commun

Déclarés dans `src/image.h` et `src/algo.h`. **Utilise-les au lieu de les réécrire.**

| Outil | Rôle |
|---|---|
| `Image { w, h, c, px }` | image 8 bits, `c` = 1 (gris) ou 3 (RVB) |
| `PIX(im, x, y, c)` | accès direct à un pixel (lecture et écriture) |
| `img_new(w,h,c)`, `img_copy`, `img_free` | création, copie, libération |
| `img_at(im, x, y, c)` | lecture avec bord répliqué (x, y peuvent sortir de l'image) |
| `img_gris(im)` | conversion BT.601 (copie si déjà gris) |
| `img_binariser(im, seuil)` | gris → 0/255 |
| `img_meme_taille(a, b)` | vrai si mêmes dimensions |
| `clamp8(v)`, `clampi(v, lo, hi)` | arrondi + bornage |
| `histogramme(im, canal, h)` | `h[k]` = **nombre** de pixels de niveau k |
| `histogramme_image(h, hauteur)` | dessine un histogramme dans une image 256 × hauteur |
| `Plan { w, h, d }`, `PL(p, x, y)` | image en `double` pour les calculs |
| `plan_depuis_image(im, c)`, `plan_depuis_gris(im)` | Image → Plan |
| `plan_vers_image`, `_norm`, `_abs`, `_decal`, `plan_vers_canal` | Plan → Image (borné, min-max, valeur absolue, +128, dans un canal) |
| `plan_convoluer(p, k, kw, kh, bord)` | corrélation par un noyau kw × kh |
| `noyau_gaussien(k, sigma)`, `plan_gaussien(p, k, sigma)` | noyau gaussien 2D, lissage gaussien séparable |
| `bord_indice(i, n, mode)`, `plan_at(p, x, y, mode)` | gestion des bords `BORD_ZERO`, `BORD_REPLIQUE`, `BORD_MIROIR` |
| `alea_init(graine)`, `alea_uniforme()`, `alea_gauss()` | aléatoire reproductible (**jamais** `rand()` ni `time()`) |
| `par_int`, `par_float`, `par_bool`, `par_str`, `par_image` | lecture des paramètres |
| `sortie_ajouter(s, nom, im)`, `erreur(fmt, ...)` | sorties et message d'erreur |

---

## 5. Organisation du dépôt : qui touche à quoi

```
Projet-Traitement-d-images-Groupe6/
├── README.md                        présentation, compilation, utilisation
├── CAHIER_DES_CHARGES_6_MEMBRES.md  ← ce document
├── CONTRIBUTING.md                  workflow Git pas à pas
├── GITHUB_SETUP.md                  mise en place du dépôt (coordinateur)
├── Makefile                         make / make test / make images / make clean
├── src/
│   ├── image.h  image.c             ┐
│   ├── algo.h   algo.c              │ SOCLE COMMUN — coordinateur uniquement
│   ├── main.c   generer_images.c    ┘
│   ├── lot1_histogramme.c           ← membre du lot 1
│   ├── lot2_arith_geometrie.c       ← membre du lot 2
│   ├── lot3_filtres.c               ← membre du lot 3
│   ├── lot4_fourier_seuillage.c     ← membre du lot 4
│   ├── lot5_contours.c              ← membre du lot 5
│   └── lot6_regions_morpho.c        ← membre du lot 6
├── images/                          images de test (communes)
├── tests/tester_tout.sh             test de tous les lots (ou d'un seul)
└── .github/                         modèle de Pull Request + vérification automatique
```

| Qui | A le droit de modifier |
|---|---|
| Membre du lot N | **uniquement** `src/lotN_*.c` |
| Coordinateur | le socle, les documents, les tests, et la fusion des Pull Requests |

Tu as besoin d'une fonction dans le socle, ou tu trouves un bug dedans ? **Signale-le au coordinateur.** En attendant, écris une fonction `static` dans ton propre fichier.

---

## 6. Répartition des 6 lots

| Lot | Thème | Chapitres | Algos | Difficulté | Branche | Responsable |
|---|---|---|---|---|---|---|
| **1** | Histogramme, statistiques, transformations ponctuelles | 1–2 | 18 | ★★☆ | `lot1` | ______________ |
| **2** | Arithmétique et logique entre images, géométrie et interpolation | 2 | 16 | ★☆☆ | `lot2` | ______________ |
| **3** | Convolution, filtres linéaires et non linéaires, bruit | 3 | 12 | ★★☆ | `lot3` | ______________ |
| **4** | Transformée de Fourier, filtrage fréquentiel, seuillage, k-moyennes | 4, 6 | 14 | ★★★ | `lot4` | ______________ |
| **5** | Contours : gradient, Laplacien, Canny, Hough, fermeture | 5, 7.3 | 14 | ★★★ | `lot5` | ______________ |
| **6** | Régions, images binaires, morphologie mathématique | 6–7 | 18 | ★★★ | `lot6` | ______________ |

**Total : 92 algorithmes, tous obligatoires** (l'enseignant demande toutes les opérations du cours).

> Les lots 4, 5 et 6 sont les plus exigeants. Si tu es moins à l'aise avec les mathématiques, préfère le lot 2 ou le lot 1.

Les lots sont **indépendants** : grâce au socle commun, aucun lot n'a besoin du code d'un autre pour compiler ou être testé. **Tout le monde peut commencer dès le premier jour.**

---

## 7. Fiches détaillées par lot

Les formules viennent des PDF du cours (`01-Introduction.pdf` … `07-Images_binaires.pdf`). Le squelette de chaque fichier de lot contient déjà la liste de ses algorithmes et leurs lignes de registre.

### Lot 1 — Histogramme et transformations ponctuelles

*Responsable : ____________________ — branche `lot1` — fichier `src/lot1_histogramme.c` — 18 algorithmes*

| # | `id` | Ce que l'algorithme doit faire | Paramètres (défaut) | Sorties |
|---|---|---|---|---|
| 1 | `info` | **Informations sur l'image** (ch. 1) — Ne modifie rien. Affiche largeur × hauteur, nombre de canaux (gris/couleur), nombre de pixels, min/max, taille mémoire `b = M × N × K` bits. | — | texte seulement |
| 2 | `histogramme` | **Histogramme (nombre de pixels par niveau)** (ch. 2) — **`H(k)` = NOMBRE de pixels de niveau `k`** (k = 0..255), **pas normalisé** (remarque de l'enseignant). Sur une image couleur : canal choisi, ou conversion en gris. Afficher les niveaux présents avec leur nombre de pixels et un aperçu en barres. Produire l'image de l'histogramme (256 × 200, barres noires sur fond blanc, `histogramme_image()`) et celle de l'histogramme cumulé `C(k) = Σ_{j≤k} H(j)`. | `canal`=gris | `histogramme`, `histogramme_cumule` |
| 3 | `stats` | **Statistiques (luminance, contraste, médiane)** (ch. 2) — Luminance = moyenne ; contraste = écart-type `σ = √(E[I²] − E[I]²)` ; min, max, dynamique `max − min`, médiane (premier niveau où le cumul atteint N/2). Calculer depuis l'histogramme. | `canal`=gris | texte seulement |
| 4 | `gris` | **Conversion couleur -> niveaux de gris** (ch. 2) — `Y = 0,299 R + 0,587 G + 0,114 B` (BT.601), arrondi. Image déjà grise → copie. | — | `resultat` |
| 5 | `canal` | **Extraction d'un canal R, V ou B** (ch. 2) — Extrait la composante R, V (G) ou B d'une image couleur → image grise. Erreur si l'entrée est grise. | `canal`=r | `resultat` |
| 6 | `quantification` | **Quantification (réduction des niveaux)** (ch. 1) — `L = 2^bits` niveaux : `q = floor(v·L/256)` puis `out = q·255/(L−1)`. Erreur si bits ∉ [1, 8]. Afficher le nombre de niveaux conservés. | `bits`=4 | `resultat` |
| 7 | `sous_echantillonnage` | **Sous-échantillonnage (échantillonnage spatial)** (ch. 1) — Garde 1 pixel sur `f` en x et en y : sortie `ceil(w/f) × ceil(h/f)`. Erreur si f < 1. | `facteur`=2 | `resultat` |
| 8 | `luminosite` | **Modification de la luminosité** (ch. 2) — `out = in + d`, borné à [0, 255] (décale l'histogramme). Couleur : tous les canaux. | `decalage`=50 | `resultat` |
| 9 | `negatif` | **Négatif (inversion)** (ch. 2) — `out = 255 − in`. Couleur : tous les canaux. | — | `resultat` |
| 10 | `etirement` | **Étirement linéaire de l'histogramme** (ch. 2) — `out = 255 · (in − min) / (max − min)`, **par canal** sur une image couleur. Si max = min, image inchangée. Afficher [min, max] de chaque canal. | — | `resultat` |
| 11 | `saturation` | **Transformation linéaire avec saturation** (ch. 2) — `in ≤ Smin → 0`, `in ≥ Smax → 255`, sinon `255·(in − Smin)/(Smax − Smin)`. Erreur si `Smin ≥ Smax`. | `smin`=50, `smax`=200 | `resultat` |
| 12 | `morceaux` | **Transformation linéaire par morceaux** (ch. 2) — Fonction affine par morceaux passant par (0,0), (p1x,p1y), (p2x,p2y), (255,255). Erreur si on n'a pas `0 < p1x < p2x < 255`. | `p1x`=64, `p1y`=32, `p2x`=192, `p2y`=224 | `resultat` |
| 13 | `gamma` | **Correction gamma** (ch. 2) — `out = 255 · (in/255)^γ`. γ < 1 éclaircit, γ > 1 assombrit. Erreur si γ ≤ 0. Utiliser une LUT de 256 valeurs. | `gamma`=0.5 | `resultat` |
| 14 | `egalisation` | **Égalisation d'histogramme globale** (ch. 2) — Les 4 étapes du cours, sur l'image en gris : (1) `h(i)` ; (2) `hn(i) = h(i)/Nbp` ; (3) `C(i) = Σ hn(j)` ; (4) `out = C(in)·255`. Sorties : image égalisée + histogrammes avant et après. | — | `resultat`, `histogramme_avant`, `histogramme_apres` |
| 15 | `egalisation_locale` | **Égalisation d'histogramme locale** (ch. 2) — Pour chaque pixel : histogramme de la fenêtre `w × w` centrée (bords répliqués), `out = 255 · (nb de pixels de la fenêtre ≤ in) / w²`. Fenêtre impaire entre 3 et 101, sinon erreur. Conseil : faire glisser l'histogramme le long de la ligne. | `fenetre`=7 | `resultat` |
| 16 | `specification` | **Spécification d'histogramme** (ch. 2) — Transforme l'image pour que son histogramme ressemble à celui de `ref` : pour chaque niveau `k`, `out(k)` = plus petit `j` tel que `C_ref(j) ≥ C_in(k)` (C = histogramme cumulé normalisé). Par canal. Erreur si nombres de canaux différents. Sorties : résultat + histogramme obtenu. | `ref`=∅ | `resultat`, `histogramme` |
| 17 | `lut` | **Transformation par LUT personnalisée** (ch. 2) — Lit 256 entiers séparés par des virgules et applique `out = T[in]`. Table vide → courbe en S d'exemple `255/(1+exp(−(v−128)/25))`. Erreur si le nombre de valeurs ≠ 256. | `table`=∅ | `resultat` |
| 18 | `etirement_auto` | **Étirement robuste par percentiles** (ch. 2) — Cherche `vlo` et `vhi`, niveaux correspondant aux percentiles `bas` et `haut` de l'histogramme cumulé, puis étire `[vlo, vhi] → [0, 255]`. Ignore les pixels extrêmes. Afficher vlo et vhi. | `bas`=1, `haut`=99 | `resultat` |

**Conseils pour ce lot :**

- Toutes les transformations ponctuelles se font avec une **LUT** : `unsigned char lut[256]`, puis `out = lut[in]` (fonction utilitaire conseillée : `appliquer_lut`).
- `histogramme()` du socle compte déjà les pixels : utilisez-le.
- Point d'attention de l'enseignant : **l'histogramme = nombre de pixels**, la normalisation n'est qu'une étape de l'égalisation.

### Lot 2 — Opérations arithmétiques, logiques et géométrie

*Responsable : ____________________ — branche `lot2` — fichier `src/lot2_arith_geometrie.c` — 16 algorithmes*

| # | `id` | Ce que l'algorithme doit faire | Paramètres (défaut) | Sorties |
|---|---|---|---|---|
| 1 | `et` | **ET logique (intersection)** (ch. 2) — Binarise les deux images au seuil (`≥ seuil → 1`) puis `out = a ET b`, sortie 0/255. Même taille obligatoire (sinon erreur, pas de redimensionnement). Nombres de canaux différents → les deux passent en gris. | `ref`=∅, `seuil`=128 | `resultat` |
| 2 | `ou` | **OU logique (union)** (ch. 2) — Comme `et`, avec `a OU b`. | `ref`=∅, `seuil`=128 | `resultat` |
| 3 | `xou` | **OU exclusif** (ch. 2) — Comme `et`, avec `a ≠ b` (pixels présents dans une seule des deux images). | `ref`=∅, `seuil`=128 | `resultat` |
| 4 | `non` | **NON logique (complément)** (ch. 2) — Binarise l'image puis inverse : `out = 255 − b`. | `seuil`=128 | `resultat` |
| 5 | `addition` | **Addition de deux images** (ch. 2) — `out = min(a + b, 255)`, pixel à pixel et canal par canal. Même taille obligatoire. | `ref`=∅ | `resultat` |
| 6 | `soustraction` | **Soustraction de deux images** (ch. 2) — `out = max(a − b, 0)` ; si `absolu = true`, `out = |a − b|` (détection de mouvement ou de défauts). | `ref`=∅, `absolu`=false, `a-b`=∅ | `resultat` |
| 7 | `multiplication` | **Multiplication par un ratio** (ch. 2) — `out = min(a × ratio, 255)`. Erreur si ratio < 0. | `ratio`=1.5 | `resultat` |
| 8 | `melange` | **Mélange pondéré de deux images** (ch. 2) — `out = α·a + (1 − α)·b`. Erreur si α ∉ [0, 1]. | `ref`=∅, `alpha`=0.5 | `resultat` |
| 9 | `moyenne_images` | **Moyenne de N images (réduction du bruit)** (ch. 2) — `out = (1/N)·Σ I_k`, en comptant l'image courante et toutes les images de `refs` (chemins séparés par des virgules). Même taille et même nombre de canaux obligatoires. Afficher N. | `refs`=∅ | `resultat` |
| 10 | `zoom_ppv` | **Redimensionnement plus proche voisin** (ch. 2) — Taille `round(w·e) × round(h·e)`. Pour chaque pixel de sortie, centre projeté `sx = (x + 0,5)/e − 0,5`, puis on prend le pixel source le plus proche (effet d'escalier). | `echelle`=2.0 | `resultat` |
| 11 | `zoom_bilineaire` | **Redimensionnement bilinéaire** (ch. 2) — Même projection ; interpolation bilinéaire sur les 4 voisins : `(1−dx)(1−dy)·a + dx(1−dy)·b + (1−dx)dy·c + dx·dy·d`. | `echelle`=2.0 | `resultat` |
| 12 | `zoom_bicubique` | **Redimensionnement bicubique** (ch. 2) — Même projection ; 16 voisins pondérés par le noyau cubique (a = −0,5) : `(a+2)|t|³ − (a+3)|t|² + 1` si |t| ≤ 1, `a|t|³ − 5a|t|² + 8a|t| − 4a` si 1 < |t| < 2. Bords répliqués. | `echelle`=2.0 | `resultat` |
| 13 | `miroir` | **Miroir (symétrie)** (ch. 2) — Symétrie horizontale (`x → w−1−x`), verticale (`y → h−1−y`) ou les deux. | `axe`=h | `resultat` |
| 14 | `rotation90` | **Rotation de 90, 180 ou 270 degrés** (ch. 2) — Rotation exacte d'un quart de tour × n, dans le sens horaire : la largeur et la hauteur s'échangent si n est impair. | `quarts`=1 | `resultat` |
| 15 | `rotation` | **Rotation d'un angle quelconque** (ch. 2) — Rotation d'un angle quelconque autour du centre. Rotation **inverse** pour trouver le point source, puis interpolation bilinéaire ; hors de l'image → valeur `fond`. Taille de sortie inchangée. | `angle`=30, `fond`=0 | `resultat` |
| 16 | `recadrage` | **Recadrage (zone d'intérêt)** (ch. 2) — Copie du rectangle (x, y, largeur, hauteur). Erreur si le rectangle sort de l'image (pas de rognage implicite). | `x`=0, `y`=0, `largeur`=64, `hauteur`=64 | `resultat` |

**Conseils pour ce lot :**

- Opérations entre deux images : charger la seconde avec `par_image(p, "ref")` ; vérifier `img_meme_taille()` (erreur sinon) ; si les nombres de canaux diffèrent, passer les deux en gris.
- Géométrie : toujours partir du pixel de **sortie** et calculer sa position dans la source (transformation inverse), pour ne laisser aucun trou.
- Les sorties de zoom, rotation90 et recadrage changent de taille : c'est normal.

### Lot 3 — Convolution, filtres et bruit

*Responsable : ____________________ — branche `lot3` — fichier `src/lot3_filtres.c` — 12 algorithmes*

| # | `id` | Ce que l'algorithme doit faire | Paramètres (défaut) | Sorties |
|---|---|---|---|---|
| 1 | `convolution` | **Convolution avec un noyau au choix** (ch. 3) — Corrélation (masque non retourné) : `out(x,y) = Σ k(i,j)·in(x+i, y+j)`. Noyau perso k×k (k impair, sinon erreur), éventuellement divisé par sa somme. Noyaux prédéfinis : identite, moyenne3, gauss3 (1-2-1/16), sobel_x/y, prewitt_x/y, laplacien4/8, rehausseur. Les noyaux de dérivée (Sobel, Prewitt, Laplacien) affichent `|valeur|` sur l'image en gris. Bords : zéro, réplique ou miroir. Afficher le noyau utilisé. | `noyau_predefini`=perso, `noyau`=0,0,0,0,1,0,0,0,0, `normaliser`=false, `bord`=replique | `resultat` |
| 2 | `moyenneur` | **Filtre moyenneur** (ch. 3) — Noyau k×k de coefficients `1/k²`, bords répliqués, par canal. Taille impaire entre 3 et 31. | `taille`=3 | `resultat` |
| 3 | `gaussien` | **Filtre gaussien** (ch. 3) — Noyau `G(u,v) = exp(−(u²+v²)/(2σ²))` normalisé (somme = 1), `noyau_gaussien()`. Par canal. Conseil : `taille ≈ 6σ + 1`. | `taille`=5, `sigma`=1.0 | `resultat` |
| 4 | `gaussien_separable` | **Filtre gaussien séparable (2 passes 1D)** (ch. 3) — Même filtre en 2 passes 1D (horizontale puis verticale), `plan_gaussien()`. Doit donner le même résultat que `gaussien` à ±1 niveau près. Afficher le gain : `2k` opérations par pixel au lieu de `k²`. | `taille`=5, `sigma`=1.0 | `resultat` |
| 5 | `rehaussement` | **Rehaussement des contours (masque flou)** (ch. 3) — Masque flou : `out = in + a·(in − gauss(in))`. Par canal. | `intensite`=1.0, `taille`=5, `sigma`=1.0 | `resultat` |
| 6 | `relief` | **Effet de relief (emboss)** (ch. 3) — Noyau `[[-2,-1,0],[-1,1,1],[0,1,2]]` sur l'image en gris, + 128 pour l'affichage. | — | `resultat` |
| 7 | `median` | **Filtre médian** (ch. 3) — Médiane du voisinage k×k (non linéaire). Élimine le bruit poivre et sel. Conseil : histogramme de 256 cases sur la fenêtre, plutôt qu'un tri. | `taille`=3, `bord`=replique | `resultat` |
| 8 | `min` | **Filtre minimum** (ch. 3) — Minimum du voisinage (érosion en niveaux de gris) : supprime les points blancs. | `taille`=3, `bord`=replique | `resultat` |
| 9 | `max` | **Filtre maximum** (ch. 3) — Maximum du voisinage (dilatation en niveaux de gris) : supprime les points noirs. | `taille`=3, `bord`=replique | `resultat` |
| 10 | `rang` | **Filtre de rang** (ch. 3) — Valeur de rang `round(r·(k²−1))` dans le voisinage trié : r = 0 → min, 0,5 → médiane, 1 → max. Erreur si r ∉ [0, 1]. | `taille`=3, `rang`=0.5, `bord`=replique | `resultat` |
| 11 | `bruit_sel_poivre` | **Ajout de bruit poivre et sel** (ch. 3) — Chaque pixel est touché avec une probabilité `densite` ; il devient alors noir avec une probabilité `part_noirs`, blanc sinon. Générateur `alea_init(graine)` + `alea_uniforme()` : **même graine = même image**. | `densite`=0.05, `part_noirs`=0.5, `graine`=1234 | `resultat` |
| 12 | `bruit_gaussien` | **Ajout de bruit gaussien** (ch. 3) — `out = in + moyenne + σ·N(0,1)` (Box-Muller, `alea_gauss()`), borné à [0, 255]. Graine reproductible. | `sigma`=20, `moyenne`=0, `graine`=1234 | `resultat` |

**Conseils pour ce lot :**

- Le socle fournit `plan_convoluer()`, `noyau_gaussien()` et `plan_gaussien()` : utilisez-les, ne les recopiez pas.
- Image couleur : traiter **chaque canal** séparément (`plan_depuis_image(in, c)` puis `plan_vers_canal()`).
- Les bruits doivent être **reproductibles** : `alea_init(graine)` au début, jamais `rand()` ni `time()`.

### Lot 4 — Fourier, filtrage fréquentiel et seuillage

*Responsable : ____________________ — branche `lot4` — fichier `src/lot4_fourier_seuillage.c` — 14 algorithmes*

| # | `id` | Ce que l'algorithme doit faire | Paramètres (défaut) | Sorties |
|---|---|---|---|---|
| 1 | `spectre` | **Transformée de Fourier : module et phase** (ch. 4) — FFT 2D radix-2 (lignes puis colonnes), après **zero-padding** à la puissance de 2 supérieure. Sorties : module `log(1 + |F|)` normalisé sur 0-255 et **centré** (fréquence nulle au milieu = fft_shift), et phase `(arg F + π)·255/2π`. Afficher la taille paddée et F(0,0). | — | `module`, `phase` |
| 2 | `fft_aller_retour` | **FFT puis FFT inverse (vérification)** (ch. 4) — FFT puis FFT inverse, recadrage à la taille d'origine : afficher l'erreur max et l'erreur moyenne (doivent être < 1e−9), et sortir l'image reconstruite. | — | `reconstruction` |
| 3 | `passe_bas` | **Filtre passe-bas fréquentiel** (ch. 4) — Multiplie le spectre par H(D), avec D = distance au centre normalisée (1 = Nyquist sur un axe) et fc = coupure : idéal `D ≤ fc` ; gaussien `exp(−D²/2fc²)` ; Butterworth `1/(1 + (D/fc)^{2n})`. Puis FFT inverse. Par canal. Sorties : résultat, masque H (0-255), spectre filtré. | `coupure`=0.2, `type`=butterworth, `ordre`=2 | `resultat`, `masque`, `spectre_filtre` |
| 4 | `passe_haut` | **Filtre passe-haut fréquentiel** (ch. 4) — `H = 1 − H_passe-bas`. On affiche la valeur absolue du résultat (contours). | `coupure`=0.1, `type`=butterworth, `ordre`=2 | `resultat`, `masque`, `spectre_filtre` |
| 5 | `passe_bande` | **Filtre passe-bande fréquentiel** (ch. 4) — `H = H_bas(fc_haute) − H_bas(fc_basse)` : garde une couronne de fréquences. Erreur si `coupure_basse ≥ coupure_haute`. | `coupure_basse`=0.1, `coupure_haute`=0.4, `type`=butterworth, `ordre`=2 | `resultat`, `masque`, `spectre_filtre` |
| 6 | `coupe_bande` | **Filtre coupe-bande (bruit périodique)** (ch. 4) — Annule le spectre dans un disque de rayon `rayon` autour de chaque point (u, v) donné, et autour de son symétrique (−u, −v). Coordonnées par rapport au centre du spectre (lisibles sur le module de `spectre`). Supprime un bruit périodique. Erreur si aucun point n'est donné. | `points`=20,0, `rayon`=3 | `resultat`, `masque`, `spectre_filtre` |
| 7 | `rehaussement_freq` | **Rehaussement fréquentiel (haute fréquence)** (ch. 4) — `H = 1 + gain·(1 − H_gauss(fc))` : renforce les hautes fréquences en gardant l'image. | `coupure`=0.1, `gain`=1.0 | `resultat`, `masque`, `spectre_filtre` |
| 8 | `seuil` | **Seuillage global simple** (ch. 6) — `out = 255` si `in ≥ T`, sinon 0 (sur l'image en gris). | `seuil`=128 | `resultat` |
| 9 | `multi_seuils` | **Seuillage multiple** (ch. 6) — n seuils croissants → n+1 classes ; classe c → valeur `255·c/n`. Erreur si les seuils ne sont pas strictement croissants. | `seuils`=85,170 | `resultat` |
| 10 | `otsu` | **Seuillage automatique d'Otsu** (ch. 6) — Pour chaque T : poids, moyennes des 2 classes ; on garde le T qui **maximise la variance inter-classes** `w1·w2·(μ1 − μ2)²` (ce qui revient à minimiser la variance intra-classes). En cas d'égalité, le plus petit T. Afficher T. | — | `resultat` |
| 11 | `isodata` | **Seuillage itératif (isodata)** (ch. 6) — `T0` = moyenne ; puis `T_{k+1} = (μ1 + μ2)/2` jusqu'à `|ΔT| < 1` ou `max_iter`. Afficher T et le nombre d'itérations. | `max_iter`=100 | `resultat` |
| 12 | `seuil_optimal` | **Seuillage optimal (deux gaussiennes)** (ch. 6) — Modèle à 2 gaussiennes (fond, objet) : on estime `P, μ, σ` de chaque classe, puis on choisit le T qui minimise `P(err) = P1·P(x ≥ T | fond) + P2·P(x < T | objet)` (avec erfc). On itère jusqu'à stabilité, en partant du seuil d'Otsu. Afficher les paramètres et T. | — | `resultat` |
| 13 | `seuil_adaptatif` | **Seuillage local adaptatif** (ch. 6) — Seuil local calculé sur une fenêtre w×w (images intégrales conseillées) : moyenne `T = m + k` ; Bradley `T = m·(1 + k/100)` ; Niblack `T = m + (k/10)·σ`. Objet = pixel > T. Doit réussir sur `eclairage_variable.pgm`, là où Otsu échoue. | `fenetre`=15, `methode`=moyenne, `k`=10 | `resultat` |
| 14 | `kmeans` | **Segmentation par k-moyennes** (ch. 6) — k-moyennes sur l'intensité (1D) ou la couleur (3D) : initialisation k-means++ (graine), puis affectation au centre le plus proche et recalcul des centres, jusqu'à ce qu'aucune étiquette ne change ou `max_iter`. Sortie : chaque pixel prend la valeur de son centre. Afficher les centres. | `k`=3, `espace`=intensite, `max_iter`=50, `graine`=1234 | `resultat` |

**Conseils pour ce lot :**

- Lot le plus mathématique : commencez par la FFT 1D, vérifiez-la avec `fft_aller_retour` (erreur ≈ 1e−12), puis la 2D, puis les filtres.
- La FFT radix-2 exige des tailles en puissances de 2 : faire un **zero-padding**, puis recadrer après l'inverse.
- Centrer le spectre pour l'affichage (indice `k ≥ n/2` → fréquence `k − n`).
- Le seuillage se fait sur l'image en gris ; les sorties binaires valent exactement 0 ou 255.

### Lot 5 — Détection de contours

*Responsable : ____________________ — branche `lot5` — fichier `src/lot5_contours.c` — 14 algorithmes*

| # | `id` | Ce que l'algorithme doit faire | Paramètres (défaut) | Sorties |
|---|---|---|---|---|
| 1 | `derivee` | **Dérivée discrète 1D** (ch. 5) — Masque `[-1, 0, 1]` (centré) ou `[-1, 1]` (simple) selon x ou y, sortie `|valeur|`. | `axe`=x, `masque`=centre | `resultat` |
| 2 | `roberts` | **Gradient de Roberts** (ch. 5) — `Gx = [[1,0],[0,−1]]`, `Gy = [[0,1],[−1,0]]`, sortie `√(Gx² + Gy²)` bornée. | — | `resultat` |
| 3 | `prewitt` | **Gradient de Prewitt** (ch. 5) — `Gx = [[−1,0,1]] × 3 lignes`, `Gy` = transposé ; norme. | — | `resultat` |
| 4 | `sobel` | **Gradient de Sobel** (ch. 5) — `Gx = [[−1,0,1],[−2,0,2],[−1,0,1]]`, `Gy` = transposé ; norme. | — | `resultat` |
| 5 | `isotrope` | **Gradient isotrope** (ch. 5) — Comme Sobel, avec √2 à la place de 2 ; norme. | — | `resultat` |
| 6 | `gradient` | **Gradient complet (Gx, Gy, norme, direction)** (ch. 5) — Opérateur au choix ; 4 sorties : norme, gx + 128, gy + 128, direction `atan2(gy, gx)·127/π + 128`. | `operateur`=sobel | `norme`, `gx`, `gy`, `direction` |
| 7 | `seuil_gradient` | **Seuillage du gradient** (ch. 5) — Contour (255) si `|G| > seuil`, sinon 0. | `operateur`=sobel, `seuil`=60 | `resultat` |
| 8 | `canny` | **Détecteur de Canny** (ch. 5) — (1) lissage gaussien σ (taille `2⌈3σ⌉ + 1`) ; (2) Sobel ; (3) **suppression des non-maxima** dans la direction du gradient (4 directions) ; (4) **hystérésis** : pixels ≥ haut, plus ceux ≥ bas connectés en 8-connexité. Contours de 1 pixel. Erreur si bas > haut. | `sigma`=1.4, `seuil_bas`=30, `seuil_haut`=80 | `resultat`, `norme_gradient` |
| 9 | `laplacien` | **Laplacien** (ch. 5) — Masque 4 voisins `[[0,1,0],[1,−4,1],[0,1,0]]` ou 8 voisins `[[1,1,1],[1,−8,1],[1,1,1]]`. Affichage décalé (+128) ou en valeur absolue. | `masque`=4, `affichage`=decale | `resultat` |
| 10 | `passage_zero` | **Passages par zéro du Laplacien** (ch. 5) — Laplacien, puis contour là où un voisin (droite, bas, diagonales) a le signe opposé avec `|v − u| > seuil`. | `masque`=4, `seuil`=20 | `resultat` |
| 11 | `log` | **Laplacien de gaussienne (LoG / Marr-Hildreth)** (ch. 5) — Laplacien de gaussienne (Marr-Hildreth) : lissage gaussien σ, puis Laplacien, puis passages par zéro. Sorties : contours + LoG (+128). | `sigma`=2.0, `seuil`=2 | `resultat`, `laplacien_gaussienne` |
| 12 | `hough_droites` | **Transformée de Hough : droites** (ch. 5) — Image binaire telle quelle, sinon carte |Sobel| ≥ seuil_contour. Chaque point vote dans l'accumulateur `ρ = x·cosθ + y·sinθ` (θ de 0 à 179°). On prend les pics successifs ≥ votes_min (en effaçant le voisinage de chaque pic). Sorties : droites dessinées en rouge, accumulateur, contours utilisés. Afficher θ, ρ et les votes. Doit retrouver les 3 droites de `droites.pgm`. | `votes_min`=50, `max_droites`=10, `seuil_contour`=100 | `droites`, `accumulateur`, `contours_utilises` |
| 13 | `hough_cercles` | **Transformée de Hough : cercles** (ch. 5) — Accumulateur 3D (a, b, r) pour r de rmin à rmax : chaque point de contour vote pour les centres possibles. On garde un pic si la part du cercle couverte ≥ taux_votes. Cercles dessinés en rouge. Doit retrouver les 3 cercles de `cercles.pgm`. | `rmin`=10, `rmax`=40, `taux_votes`=0.4, `max_cercles`=5, `seuil_contour`=100 | `cercles` |
| 14 | `fermeture_contours` | **Fermeture des contours (meilleur chemin)** (ch. 7) — Contours fins (non-maxima de Sobel > seuil). Depuis chaque extrémité (pixel à 1 voisin), suivre le meilleur chemin dans le gradient (voisin de plus forte norme, en avançant) sur au plus `longueur_max` pixels. Garder le chemin seulement s'il rejoint un autre contour. Sorties : résultat, visualisation (ajouts en rouge), contours avant fermeture. | `seuil`=80, `longueur_max`=15 | `resultat`, `visualisation`, `avant_fermeture` |

**Conseils pour ce lot :**

- Écrire une fonction commune `gradient_xy(plan, operateur, &gx, &gy)`, réutilisée par roberts, prewitt, sobel, isotrope, gradient, seuil_gradient, canny…
- La suppression des non-maxima doit **départager les égalités** (`>` d'un côté, `>=` de l'autre), sinon les contours restent épais de 2 pixels.
- Valeurs signées (gx, gy, Laplacien) : afficher avec un décalage de +128 (`plan_vers_image_decal`).

### Lot 6 — Régions, images binaires et morphologie

*Responsable : ____________________ — branche `lot6` — fichier `src/lot6_regions_morpho.c` — 18 algorithmes*

| # | `id` | Ce que l'algorithme doit faire | Paramètres (défaut) | Sorties |
|---|---|---|---|---|
| 1 | `division_fusion` | **Division-fusion (split and merge)** (ch. 6) — **Division** : découpage récursif en 4 de tout bloc dont la variance > seuil (et de côté > taille_min). **Fusion** : réunir deux régions adjacentes si la variance de leur union ≤ seuil (union-find). Sorties : image des moyennes, régions en couleur, découpage (frontières des blocs). Afficher le nombre de blocs et de régions. | `seuil_variance`=100, `taille_min`=4 | `resultat`, `regions`, `decoupage` |
| 2 | `croissance_regions` | **Croissance de régions** (ch. 6) — Depuis chaque germe `x,y;x,y`, ajouter les voisins-4 dont `|v − moyenne de la région| ≤ tolerance` (moyenne mise à jour). Sans germe : chaque pixel non affecté (ordre de balayage) démarre une nouvelle région. Sorties : moyennes + régions en couleur. | `tolerance`=20, `germes`=∅ | `resultat`, `regions` |
| 3 | `etiquetage` | **Étiquetage des composantes connexes (2 parcours)** (ch. 7) — **Deux parcours** : (1) haut→bas, gauche→droite, étiquette provisoire = min des voisins déjà vus (gauche, haut, + diagonales en 8-connexité), en notant les équivalences ; (2) remplacer chaque étiquette par sa représentante, numérotée dans l'ordre de balayage. Afficher le nombre d'objets, puis l'aire, la boîte englobante et le centre de chacun. Couleur déterministe par étiquette. | `connexite`=8, `seuil`=128 | `resultat` |
| 4 | `etiquetage_1_parcours` | **Étiquetage des composantes connexes (1 parcours)** (ch. 7) — Un seul balayage : à chaque nouveau pixel objet non étiqueté, on propage immédiatement l'étiquette à tout l'objet (pile). Doit donner **les mêmes numéros** que `etiquetage`. | `connexite`=8, `seuil`=128 | `resultat` |
| 5 | `contours_binaires` | **Étiquetage des contours d'objets** (ch. 7) — Contour = pixel objet ayant au moins un voisin-4 de fond (ou le bord de l'image). Puis étiquetage des contours en 8-connexité. Sorties : contours (0/255) + contours étiquetés en couleur. | `seuil`=128 | `resultat`, `contours_etiquetes` |
| 6 | `freeman` | **Codage de Freeman du contour** (ch. 7) — On garde le plus grand objet ; départ = son premier pixel en balayage ; suivi du contour extérieur, codes `3 2 1 / 4 x 0 / 5 6 7` (8-connexité) ou 0-3 (4-connexité). Arrêt au retour au départ avec le même premier pas. Afficher le départ, la chaîne, sa longueur et le périmètre (1 par pas droit, √2 par pas diagonal). Sortie : contour en rouge, départ en vert. | `connexite`=8, `seuil`=128 | `contour` |
| 7 | `hysteresis` | **Seuillage par hystérésis** (ch. 7) — Pixels > haut = contours sûrs ; on ajoute ceux > bas connectés en 8-connexité (pile). Erreur si bas > haut. | `seuil_bas`=30, `seuil_haut`=80 | `resultat` |
| 8 | `distance` | **Transformée de distance** (ch. 7) — Transformée de distance D4 (Manhattan) ou D8 (échiquier) en 2 passes (avant puis arrière). Sortie normalisée 0-255 ; afficher la distance max. | `distance`=d8, `seuil`=128 | `resultat` |
| 9 | `erosion` | **Érosion** (ch. 7) — Min sur l'élément structurant (croix, carré ou disque de taille impaire) : un seul pixel de fond sous l'élément → fond. Mode binaire (seuil) ou niveaux de gris. | `element`=croix, `taille`=3, `mode`=binaire, `seuil`=128 | `resultat` |
| 10 | `dilatation` | **Dilatation** (ch. 7) — Max sur l'élément structurant (élément réfléchi) : au moins un pixel objet → objet. | `element`=croix, `taille`=3, `mode`=binaire, `seuil`=128 | `resultat` |
| 11 | `ouverture` | **Ouverture** (ch. 7) — Érosion puis dilatation : enlève les petits objets et les pointes. | `element`=croix, `taille`=3, `mode`=binaire, `seuil`=128 | `resultat` |
| 12 | `fermeture` | **Fermeture** (ch. 7) — Dilatation puis érosion : bouche les trous et les fissures. | `element`=croix, `taille`=3, `mode`=binaire, `seuil`=128 | `resultat` |
| 13 | `gradient_interne` | **Gradient morphologique interne** (ch. 7) — `image − érodée` (contour intérieur). | `element`=croix, `taille`=3, `mode`=binaire, `seuil`=128 | `resultat` |
| 14 | `gradient_externe` | **Gradient morphologique externe** (ch. 7) — `dilatée − image` (contour extérieur). | `element`=croix, `taille`=3, `mode`=binaire, `seuil`=128 | `resultat` |
| 15 | `gradient_morpho` | **Gradient morphologique** (ch. 7) — `dilatée − érodée` (contour épais). | `element`=croix, `taille`=3, `mode`=binaire, `seuil`=128 | `resultat` |
| 16 | `chapeau_blanc` | **Chapeau haut-de-forme blanc (top-hat)** (ch. 7) — `image − ouverture` : petits objets clairs (en mode gris). | `element`=croix, `taille`=3, `mode`=binaire, `seuil`=128 | `resultat` |
| 17 | `chapeau_noir` | **Chapeau haut-de-forme noir (black-hat)** (ch. 7) — `fermeture − image` : petits détails sombres. | `element`=croix, `taille`=3, `mode`=binaire, `seuil`=128 | `resultat` |
| 18 | `squelette` | **Squelette morphologique** (ch. 7) — Squelette de Lantuéjoul : `S = ∪_k [E^k(X) − ouverture(E^k(X))]`, en érodant jusqu'à ce que l'image soit vide. Afficher le nombre d'érosions. | `element`=croix, `taille`=3, `seuil`=128 | `resultat` |

**Conseils pour ce lot :**

- Binariser l'entrée au seuil donné (`img_binariser`) : objet = 255, fond = 0.
- Union-find (`trouver` / `unir`) : utile pour l'étiquetage en 2 parcours et pour la division-fusion.
- Couleur d'une étiquette `l` (déterministe) : `R = 37·l % 200 + 55`, `V = 97·l % 200 + 55`, `B = 151·l % 200 + 55`, fond noir.
- Morphologie : une seule fonction `morpho(image, élément, dilatation?)` (min ou max), et toutes les opérations se combinent à partir d'elle.


---

## 8. Workflow Git

### 8.1 Branches

```
main                 toujours compilable — seul le coordinateur y fusionne
 ├── lot1            une branche par membre
 ├── lot2
 ├── lot3
 ├── lot4
 ├── lot5
 └── lot6
```

- Tu travailles **uniquement** sur ta branche `lotN`.
- Tu pousses souvent (`git push origin lotN`), au moins à chaque algorithme terminé.
- Tu ouvres une **Pull Request `lotN → main`** quand ton lot est terminé (ou dès le jalon S3 pour une première revue).
- Le coordinateur relit, lance les tests et **fusionne**.

Le pas à pas complet (clone, branche, commit, push, Pull Request, résolution de problèmes) est dans **[CONTRIBUTING.md](CONTRIBUTING.md)**.

### 8.2 Messages de commit

Format : `lotN: verbe + algorithme`. Un commit = une intention.

```
lot3: ajoute le filtre median
lot3: corrige la gestion des bords du moyenneur
lot3: ajoute les tests du bruit gaussien
```

Interdit : `update`, `fix`, `modif`, `aaa`.

### 8.3 Ce qu'il ne faut jamais commiter

L'exécutable `traitimg`, le dossier `build/`, les fichiers `*.o` et le dossier `resultats/`. Le `.gitignore` les exclut déjà.

---

## 9. Jalons

| Semaine | Date de fin | Objectif | Livrable |
|---|---|---|---|
| **S1** | *(à fixer)* | Lecture du cahier des charges, choix du lot, clone, branche `lotN`, `make` qui fonctionne | 1er push sur `lotN` avec **1 algorithme** qui marche |
| **S2** | S1 + 7 j | Algorithmes simples du lot | ≥ 30 % des algorithmes |
| **S3** | S1 + 14 j | Algorithmes centraux | ≥ 70 % des algorithmes, 1re Pull Request pour revue |
| **S4** | S1 + 21 j | Fin du lot + préparation de la démonstration | 100 %, `./tests/tester_tout.sh N` sans échec, PR prête |
| **S5** | S1 + 28 j | Fusion, corrections, répétition de la soutenance | logiciel complet sur `main` |

**Le coordinateur fixe la date de S1 et la communique dès le début.**

Retard au jalon S3 : préviens **immédiatement** le coordinateur, qui pourra déplacer un algorithme vers un lot plus léger (lot 2 ou lot 3).

---

## 10. Tests

```bash
make                          # compile (aucun avertissement accepté)
./tests/tester_tout.sh 3      # teste SEULEMENT le lot 3
./tests/tester_tout.sh        # teste tous les lots
./traitimg median images/bruit_sel_poivre.pgm taille=3   # test manuel
./traitimg                    # menu interactif
```

Le script lance chaque algorithme sur une image adaptée, avec les paramètres de la fiche, et affiche :
- `OK` : l'algorithme a fonctionné ;
- `ECHEC` : il a renvoyé une erreur (voir `resultats/tests/<id>.log`) ;
- `A FAIRE` : il n'est pas encore dans ton tableau `ALGOS[]`.

**Vérifie aussi visuellement** les images de `resultats/tests/` : le test vérifie que l'algorithme ne plante pas, pas qu'il est juste. Pour chaque algorithme, compare avec le comportement attendu dans ta fiche et avec le cours.

---

## 11. Checklist avant la Pull Request

- [ ] Je n'ai modifié **que** `src/lotN_*.c` (`git status` et `git diff main --stat` le confirment)
- [ ] `make clean && make` : **aucun avertissement**
- [ ] `./tests/tester_tout.sh N` : tous mes algorithmes sont `OK`, aucun `A FAIRE`
- [ ] Les `id`, noms et valeurs par défaut des paramètres sont **exactement** ceux de ma fiche
- [ ] Les sorties portent les noms de ma fiche ; les sorties binaires valent 0 ou 255
- [ ] Un paramètre invalide affiche un message clair (pas de plantage)
- [ ] Aucune modification de l'image d'entrée, aucune fuite mémoire évidente (chaque `malloc` a son `free`)
- [ ] Aucun `rand()` ni `time()` ; même entrée et mêmes paramètres = même résultat
- [ ] Le code est commenté (formule du cours au-dessus de chaque algorithme)
- [ ] Je sais **expliquer et démontrer** chaque algorithme de mon lot

---

## 12. Pièges classiques et FAQ

**Mon algorithme n'apparaît pas dans le menu.** Ses lignes sont encore commentées (`//`) dans `ALGOS[]`.

**`error: 'a_xxx' undeclared`.** Tu as activé dans le registre un algorithme dont la fonction n'est pas encore écrite (ou porte un autre nom). Remets ses `//`.

**`warning: 'a_xxx' defined but not used`.** La fonction existe, mais ses lignes du registre sont encore commentées.

**J'ai supprimé la ligne `{NULL, ...}` par erreur.** Remets-la en dernière position du tableau : le programme en a besoin pour compter tes algorithmes.

**Débordement en calculant `a + b`.** Calcule en `int` ou en `double`, puis borne avec `clamp8()` : `unsigned char` revient à 0 après 255.

**Mon image est toute noire ou toute blanche.** Valeurs en dehors de 0-255 : normalise (`plan_vers_image_norm`) ou décale (`plan_vers_image_decal`) avant l'affichage.

**Accès hors de l'image (plantage).** Utilise `img_at()`, `plan_at()` ou `bord_indice()` pour les voisinages.

**Convertir une photo en PGM/PPM.** `convert photo.jpg photo.pgm` (ImageMagick) ou GIMP → Exporter sous.

**J'ai besoin d'une fonction d'un autre lot** (par exemple Otsu dans le lot 6). Recopie-la en `static` dans ton fichier, ou demande au coordinateur de la déplacer dans le socle.

**Conflit Git à la fusion.** Il ne devrait pas y en avoir, puisque chacun a son fichier. Si `git` en signale un, c'est que tu as modifié un fichier qui n'est pas le tien : voir CONTRIBUTING.md, section « Problèmes ».
