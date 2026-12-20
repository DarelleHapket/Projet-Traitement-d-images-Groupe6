# Logiciel de traitement d'images en C — TP 5GI-SI (groupe de 6)

Projet d'équipe : un **logiciel en C** (sans bibliothèque externe) qui regroupe **toutes les opérations du cours** de traitement d'images (chapitres 1 à 7), soit **92 algorithmes répartis en 6 lots**.

- Le **socle commun** est fourni : lecture et écriture des images PGM/PPM, menu interactif, ligne de commande, outils de calcul (convolution, histogramme, lissage gaussien, gestion des bords…), images de test et script de test.
- **Chaque étudiant choisit un lot et écrit lui-même les algorithmes de ce lot**, sur sa propre branche Git, puis ouvre une Pull Request. On fusionne ensuite les 6 lots dans `main`.

## 📚 Documents à lire (dans cet ordre)

| Document | Contenu | Pour qui |
|---|---|---|
| **README.md** (ce fichier) | présentation des lots pour **choisir le sien**, compilation, utilisation | tout le monde |
| **[CAHIER_DES_CHARGES_6_MEMBRES.md](CAHIER_DES_CHARGES_6_MEMBRES.md)** | **document principal, à lire en entier** : contrat à respecter, outils du socle, fiche détaillée de chaque algorithme (formules, paramètres, sorties), jalons, checklist | tout le monde |
| **[CONTRIBUTING.md](CONTRIBUTING.md)** | Git pas à pas : clone, branche `lotN`, commits, push, Pull Request, problèmes courants | tout le monde |
| [GITHUB_SETUP.md](GITHUB_SETUP.md) | création du dépôt GitHub, invitation des membres, protection de `main` | coordinateur |

---

## 1. Choisir son lot

Lis la description des 6 lots (section 2), puis **inscris ton nom** dans ce tableau (ou annonce ton choix au coordinateur, qui le remplira). **Un lot = une personne.**

| Lot | Thème | Chapitres | Algos | Difficulté | Fichier à écrire | Branche | Responsable |
|---|---|---|---|---|---|---|---|
| **1** | Histogramme, statistiques, transformations ponctuelles | 1–2 | 18 | ★★☆ | `src/lot1_histogramme.c` | `lot1` | François-Charles ATANGA |
| **2** | Arithmétique et logique entre images, géométrie | 2 | 16 | ★☆☆ | `src/lot2_arith_geometrie.c` | `lot2` | _____________ |
| **3** | Convolution, filtres, bruit | 3 | 12 | ★★☆ | `src/lot3_filtres.c` | `lot3` | _____________ |
| **4** | Fourier, filtrage fréquentiel, seuillage, k-moyennes | 4, 6 | 14 | ★★★ | `src/lot4_fourier_seuillage.c` | `lot4` | _____________ |
| **5** | Détection de contours (gradient, Canny, Hough) | 5 | 14 | ★★★ | `src/lot5_contours.c` | `lot5` | _____________ |
| **6** | Régions, images binaires, morphologie | 6–7 | 18 | ★★★ | `src/lot6_regions_morpho.c` | `lot6` | _____________ |

### État d'avancement

| Lot | Algorithmes écrits | Pull Request | Fusionné dans `main` |
|---|---|---|---|
| 1 | 18 / 18 | — | ☐ |
| 2 | 0 / 16 | — | ☐ |
| 3 | 0 / 12 | — | ☐ |
| 4 | 0 / 14 | — | ☐ |
| 5 | 0 / 14 | — | ☐ |
| 6 | 0 / 18 | — | ☐ |

---

## 2. Description des lots

Clique sur « Voir les algorithmes » pour afficher la liste détaillée d'un lot. Les paramètres exacts et les sorties imposées sont dans le [cahier des charges](CAHIER_DES_CHARGES_6_MEMBRES.md#7-fiches-détaillées-par-lot).

### Lot 1 — Histogramme et transformations ponctuelles

**18 algorithmes · difficulté ★★☆ · branche `lot1`**

Tout ce qui touche à **l'histogramme** et aux **transformations pixel par pixel** : calcul de l'histogramme (nombre de pixels par niveau), statistiques, conversions, quantification, étirement, saturation, gamma, égalisation globale et locale, spécification d'histogramme. Lot central du chapitre 2. Mathématiques simples, mais beaucoup d'algorithmes.

<details>
<summary><b>Voir les 18 algorithmes du lot 1</b></summary>

| # | Algorithme | Ce qu'il doit faire |
|---|---|---|
| 1 | **Informations sur l'image** <br>`info` · chap. 1 | Ne modifie rien. Affiche largeur × hauteur, nombre de canaux (gris/couleur), nombre de pixels, min/max, taille mémoire `b = M × N × K` bits. |
| 2 | **Histogramme (nombre de pixels par niveau)** <br>`histogramme` · chap. 2 | **`H(k)` = NOMBRE de pixels de niveau `k`** (k = 0..255), **pas normalisé** (remarque de l'enseignant). Sur une image couleur : canal choisi, ou conversion en gris. Afficher les niveaux présents avec leur nombre de pixels et un aperçu en barres. Produire l'image de l'histogramme (256 × 200, barres noires sur fond blanc, `histogramme_image()`) et celle de l'histogramme cumulé `C(k) = Σ_{j≤k} H(j)`. |
| 3 | **Statistiques (luminance, contraste, médiane)** <br>`stats` · chap. 2 | Luminance = moyenne ; contraste = écart-type `σ = √(E[I²] − E[I]²)` ; min, max, dynamique `max − min`, médiane (premier niveau où le cumul atteint N/2). Calculer depuis l'histogramme. |
| 4 | **Conversion couleur -> niveaux de gris** <br>`gris` · chap. 2 | `Y = 0,299 R + 0,587 G + 0,114 B` (BT.601), arrondi. Image déjà grise → copie. |
| 5 | **Extraction d'un canal R, V ou B** <br>`canal` · chap. 2 | Extrait la composante R, V (G) ou B d'une image couleur → image grise. Erreur si l'entrée est grise. |
| 6 | **Quantification (réduction des niveaux)** <br>`quantification` · chap. 1 | `L = 2^bits` niveaux : `q = floor(v·L/256)` puis `out = q·255/(L−1)`. Erreur si bits ∉ [1, 8]. Afficher le nombre de niveaux conservés. |
| 7 | **Sous-échantillonnage (échantillonnage spatial)** <br>`sous_echantillonnage` · chap. 1 | Garde 1 pixel sur `f` en x et en y : sortie `ceil(w/f) × ceil(h/f)`. Erreur si f < 1. |
| 8 | **Modification de la luminosité** <br>`luminosite` · chap. 2 | `out = in + d`, borné à [0, 255] (décale l'histogramme). Couleur : tous les canaux. |
| 9 | **Négatif (inversion)** <br>`negatif` · chap. 2 | `out = 255 − in`. Couleur : tous les canaux. |
| 10 | **Étirement linéaire de l'histogramme** <br>`etirement` · chap. 2 | `out = 255 · (in − min) / (max − min)`, **par canal** sur une image couleur. Si max = min, image inchangée. Afficher [min, max] de chaque canal. |
| 11 | **Transformation linéaire avec saturation** <br>`saturation` · chap. 2 | `in ≤ Smin → 0`, `in ≥ Smax → 255`, sinon `255·(in − Smin)/(Smax − Smin)`. Erreur si `Smin ≥ Smax`. |
| 12 | **Transformation linéaire par morceaux** <br>`morceaux` · chap. 2 | Fonction affine par morceaux passant par (0,0), (p1x,p1y), (p2x,p2y), (255,255). Erreur si on n'a pas `0 < p1x < p2x < 255`. |
| 13 | **Correction gamma** <br>`gamma` · chap. 2 | `out = 255 · (in/255)^γ`. γ < 1 éclaircit, γ > 1 assombrit. Erreur si γ ≤ 0. Utiliser une LUT de 256 valeurs. |
| 14 | **Égalisation d'histogramme globale** <br>`egalisation` · chap. 2 | Les 4 étapes du cours, sur l'image en gris : (1) `h(i)` ; (2) `hn(i) = h(i)/Nbp` ; (3) `C(i) = Σ hn(j)` ; (4) `out = C(in)·255`. Sorties : image égalisée + histogrammes avant et après. |
| 15 | **Égalisation d'histogramme locale** <br>`egalisation_locale` · chap. 2 | Pour chaque pixel : histogramme de la fenêtre `w × w` centrée (bords répliqués), `out = 255 · (nb de pixels de la fenêtre ≤ in) / w²`. Fenêtre impaire entre 3 et 101, sinon erreur. Conseil : faire glisser l'histogramme le long de la ligne. |
| 16 | **Spécification d'histogramme** <br>`specification` · chap. 2 | Transforme l'image pour que son histogramme ressemble à celui de `ref` : pour chaque niveau `k`, `out(k)` = plus petit `j` tel que `C_ref(j) ≥ C_in(k)` (C = histogramme cumulé normalisé). Par canal. Erreur si nombres de canaux différents. Sorties : résultat + histogramme obtenu. |
| 17 | **Transformation par LUT personnalisée** <br>`lut` · chap. 2 | Lit 256 entiers séparés par des virgules et applique `out = T[in]`. Table vide → courbe en S d'exemple `255/(1+exp(−(v−128)/25))`. Erreur si le nombre de valeurs ≠ 256. |
| 18 | **Étirement robuste par percentiles** <br>`etirement_auto` · chap. 2 | Cherche `vlo` et `vhi`, niveaux correspondant aux percentiles `bas` et `haut` de l'histogramme cumulé, puis étire `[vlo, vhi] → [0, 255]`. Ignore les pixels extrêmes. Afficher vlo et vhi. |

</details>

### Lot 2 — Opérations arithmétiques, logiques et géométrie

**16 algorithmes · difficulté ★☆☆ · branche `lot2`**

Les **opérations entre deux images** (ET, OU, XOU, NON, addition, soustraction, multiplication, mélange, moyenne de N images) et la **géométrie** (zoom au plus proche voisin, bilinéaire et bicubique, miroir, rotations, recadrage). Lot le plus abordable : idéal si l'on débute en C.

<details>
<summary><b>Voir les 16 algorithmes du lot 2</b></summary>

| # | Algorithme | Ce qu'il doit faire |
|---|---|---|
| 1 | **ET logique (intersection)** <br>`et` · chap. 2 | Binarise les deux images au seuil (`≥ seuil → 1`) puis `out = a ET b`, sortie 0/255. Même taille obligatoire (sinon erreur, pas de redimensionnement). Nombres de canaux différents → les deux passent en gris. |
| 2 | **OU logique (union)** <br>`ou` · chap. 2 | Comme `et`, avec `a OU b`. |
| 3 | **OU exclusif** <br>`xou` · chap. 2 | Comme `et`, avec `a ≠ b` (pixels présents dans une seule des deux images). |
| 4 | **NON logique (complément)** <br>`non` · chap. 2 | Binarise l'image puis inverse : `out = 255 − b`. |
| 5 | **Addition de deux images** <br>`addition` · chap. 2 | `out = min(a + b, 255)`, pixel à pixel et canal par canal. Même taille obligatoire. |
| 6 | **Soustraction de deux images** <br>`soustraction` · chap. 2 | `out = max(a − b, 0)` ; si `absolu = true`, `out = |a − b|` (détection de mouvement ou de défauts). |
| 7 | **Multiplication par un ratio** <br>`multiplication` · chap. 2 | `out = min(a × ratio, 255)`. Erreur si ratio < 0. |
| 8 | **Mélange pondéré de deux images** <br>`melange` · chap. 2 | `out = α·a + (1 − α)·b`. Erreur si α ∉ [0, 1]. |
| 9 | **Moyenne de N images (réduction du bruit)** <br>`moyenne_images` · chap. 2 | `out = (1/N)·Σ I_k`, en comptant l'image courante et toutes les images de `refs` (chemins séparés par des virgules). Même taille et même nombre de canaux obligatoires. Afficher N. |
| 10 | **Redimensionnement plus proche voisin** <br>`zoom_ppv` · chap. 2 | Taille `round(w·e) × round(h·e)`. Pour chaque pixel de sortie, centre projeté `sx = (x + 0,5)/e − 0,5`, puis on prend le pixel source le plus proche (effet d'escalier). |
| 11 | **Redimensionnement bilinéaire** <br>`zoom_bilineaire` · chap. 2 | Même projection ; interpolation bilinéaire sur les 4 voisins : `(1−dx)(1−dy)·a + dx(1−dy)·b + (1−dx)dy·c + dx·dy·d`. |
| 12 | **Redimensionnement bicubique** <br>`zoom_bicubique` · chap. 2 | Même projection ; 16 voisins pondérés par le noyau cubique (a = −0,5) : `(a+2)|t|³ − (a+3)|t|² + 1` si |t| ≤ 1, `a|t|³ − 5a|t|² + 8a|t| − 4a` si 1 < |t| < 2. Bords répliqués. |
| 13 | **Miroir (symétrie)** <br>`miroir` · chap. 2 | Symétrie horizontale (`x → w−1−x`), verticale (`y → h−1−y`) ou les deux. |
| 14 | **Rotation de 90, 180 ou 270 degrés** <br>`rotation90` · chap. 2 | Rotation exacte d'un quart de tour × n, dans le sens horaire : la largeur et la hauteur s'échangent si n est impair. |
| 15 | **Rotation d'un angle quelconque** <br>`rotation` · chap. 2 | Rotation d'un angle quelconque autour du centre. Rotation **inverse** pour trouver le point source, puis interpolation bilinéaire ; hors de l'image → valeur `fond`. Taille de sortie inchangée. |
| 16 | **Recadrage (zone d'intérêt)** <br>`recadrage` · chap. 2 | Copie du rectangle (x, y, largeur, hauteur). Erreur si le rectangle sort de l'image (pas de rognage implicite). |

</details>

### Lot 3 — Convolution, filtres et bruit

**12 algorithmes · difficulté ★★☆ · branche `lot3`**

Le **filtrage spatial** : convolution générique, moyenneur, gaussien (2D et séparable), rehaussement, relief, puis les **filtres non linéaires** (médian, min, max, rang) et la **génération de bruit** (poivre et sel, gaussien) pour les tester.

<details>
<summary><b>Voir les 12 algorithmes du lot 3</b></summary>

| # | Algorithme | Ce qu'il doit faire |
|---|---|---|
| 1 | **Convolution avec un noyau au choix** <br>`convolution` · chap. 3 | Corrélation (masque non retourné) : `out(x,y) = Σ k(i,j)·in(x+i, y+j)`. Noyau perso k×k (k impair, sinon erreur), éventuellement divisé par sa somme. Noyaux prédéfinis : identite, moyenne3, gauss3 (1-2-1/16), sobel_x/y, prewitt_x/y, laplacien4/8, rehausseur. Les noyaux de dérivée (Sobel, Prewitt, Laplacien) affichent `|valeur|` sur l'image en gris. Bords : zéro, réplique ou miroir. Afficher le noyau utilisé. |
| 2 | **Filtre moyenneur** <br>`moyenneur` · chap. 3 | Noyau k×k de coefficients `1/k²`, bords répliqués, par canal. Taille impaire entre 3 et 31. |
| 3 | **Filtre gaussien** <br>`gaussien` · chap. 3 | Noyau `G(u,v) = exp(−(u²+v²)/(2σ²))` normalisé (somme = 1), `noyau_gaussien()`. Par canal. Conseil : `taille ≈ 6σ + 1`. |
| 4 | **Filtre gaussien séparable (2 passes 1D)** <br>`gaussien_separable` · chap. 3 | Même filtre en 2 passes 1D (horizontale puis verticale), `plan_gaussien()`. Doit donner le même résultat que `gaussien` à ±1 niveau près. Afficher le gain : `2k` opérations par pixel au lieu de `k²`. |
| 5 | **Rehaussement des contours (masque flou)** <br>`rehaussement` · chap. 3 | Masque flou : `out = in + a·(in − gauss(in))`. Par canal. |
| 6 | **Effet de relief (emboss)** <br>`relief` · chap. 3 | Noyau `[[-2,-1,0],[-1,1,1],[0,1,2]]` sur l'image en gris, + 128 pour l'affichage. |
| 7 | **Filtre médian** <br>`median` · chap. 3 | Médiane du voisinage k×k (non linéaire). Élimine le bruit poivre et sel. Conseil : histogramme de 256 cases sur la fenêtre, plutôt qu'un tri. |
| 8 | **Filtre minimum** <br>`min` · chap. 3 | Minimum du voisinage (érosion en niveaux de gris) : supprime les points blancs. |
| 9 | **Filtre maximum** <br>`max` · chap. 3 | Maximum du voisinage (dilatation en niveaux de gris) : supprime les points noirs. |
| 10 | **Filtre de rang** <br>`rang` · chap. 3 | Valeur de rang `round(r·(k²−1))` dans le voisinage trié : r = 0 → min, 0,5 → médiane, 1 → max. Erreur si r ∉ [0, 1]. |
| 11 | **Ajout de bruit poivre et sel** <br>`bruit_sel_poivre` · chap. 3 | Chaque pixel est touché avec une probabilité `densite` ; il devient alors noir avec une probabilité `part_noirs`, blanc sinon. Générateur `alea_init(graine)` + `alea_uniforme()` : **même graine = même image**. |
| 12 | **Ajout de bruit gaussien** <br>`bruit_gaussien` · chap. 3 | `out = in + moyenne + σ·N(0,1)` (Box-Muller, `alea_gauss()`), borné à [0, 255]. Graine reproductible. |

</details>

### Lot 4 — Fourier, filtrage fréquentiel et seuillage

**14 algorithmes · difficulté ★★★ · branche `lot4`**

La **transformée de Fourier** (FFT 2D écrite à la main, spectre, filtres passe-bas, passe-haut, passe-bande et coupe-bande) et la **segmentation par seuillage** (seuil simple, multi-seuils, Otsu, isodata, seuil optimal, seuillage adaptatif, k-moyennes). Lot le plus mathématique.

<details>
<summary><b>Voir les 14 algorithmes du lot 4</b></summary>

| # | Algorithme | Ce qu'il doit faire |
|---|---|---|
| 1 | **Transformée de Fourier : module et phase** <br>`spectre` · chap. 4 | FFT 2D radix-2 (lignes puis colonnes), après **zero-padding** à la puissance de 2 supérieure. Sorties : module `log(1 + |F|)` normalisé sur 0-255 et **centré** (fréquence nulle au milieu = fft_shift), et phase `(arg F + π)·255/2π`. Afficher la taille paddée et F(0,0). |
| 2 | **FFT puis FFT inverse (vérification)** <br>`fft_aller_retour` · chap. 4 | FFT puis FFT inverse, recadrage à la taille d'origine : afficher l'erreur max et l'erreur moyenne (doivent être < 1e−9), et sortir l'image reconstruite. |
| 3 | **Filtre passe-bas fréquentiel** <br>`passe_bas` · chap. 4 | Multiplie le spectre par H(D), avec D = distance au centre normalisée (1 = Nyquist sur un axe) et fc = coupure : idéal `D ≤ fc` ; gaussien `exp(−D²/2fc²)` ; Butterworth `1/(1 + (D/fc)^{2n})`. Puis FFT inverse. Par canal. Sorties : résultat, masque H (0-255), spectre filtré. |
| 4 | **Filtre passe-haut fréquentiel** <br>`passe_haut` · chap. 4 | `H = 1 − H_passe-bas`. On affiche la valeur absolue du résultat (contours). |
| 5 | **Filtre passe-bande fréquentiel** <br>`passe_bande` · chap. 4 | `H = H_bas(fc_haute) − H_bas(fc_basse)` : garde une couronne de fréquences. Erreur si `coupure_basse ≥ coupure_haute`. |
| 6 | **Filtre coupe-bande (bruit périodique)** <br>`coupe_bande` · chap. 4 | Annule le spectre dans un disque de rayon `rayon` autour de chaque point (u, v) donné, et autour de son symétrique (−u, −v). Coordonnées par rapport au centre du spectre (lisibles sur le module de `spectre`). Supprime un bruit périodique. Erreur si aucun point n'est donné. |
| 7 | **Rehaussement fréquentiel (haute fréquence)** <br>`rehaussement_freq` · chap. 4 | `H = 1 + gain·(1 − H_gauss(fc))` : renforce les hautes fréquences en gardant l'image. |
| 8 | **Seuillage global simple** <br>`seuil` · chap. 6 | `out = 255` si `in ≥ T`, sinon 0 (sur l'image en gris). |
| 9 | **Seuillage multiple** <br>`multi_seuils` · chap. 6 | n seuils croissants → n+1 classes ; classe c → valeur `255·c/n`. Erreur si les seuils ne sont pas strictement croissants. |
| 10 | **Seuillage automatique d'Otsu** <br>`otsu` · chap. 6 | Pour chaque T : poids, moyennes des 2 classes ; on garde le T qui **maximise la variance inter-classes** `w1·w2·(μ1 − μ2)²` (ce qui revient à minimiser la variance intra-classes). En cas d'égalité, le plus petit T. Afficher T. |
| 11 | **Seuillage itératif (isodata)** <br>`isodata` · chap. 6 | `T0` = moyenne ; puis `T_{k+1} = (μ1 + μ2)/2` jusqu'à `|ΔT| < 1` ou `max_iter`. Afficher T et le nombre d'itérations. |
| 12 | **Seuillage optimal (deux gaussiennes)** <br>`seuil_optimal` · chap. 6 | Modèle à 2 gaussiennes (fond, objet) : on estime `P, μ, σ` de chaque classe, puis on choisit le T qui minimise `P(err) = P1·P(x ≥ T | fond) + P2·P(x < T | objet)` (avec erfc). On itère jusqu'à stabilité, en partant du seuil d'Otsu. Afficher les paramètres et T. |
| 13 | **Seuillage local adaptatif** <br>`seuil_adaptatif` · chap. 6 | Seuil local calculé sur une fenêtre w×w (images intégrales conseillées) : moyenne `T = m + k` ; Bradley `T = m·(1 + k/100)` ; Niblack `T = m + (k/10)·σ`. Objet = pixel > T. Doit réussir sur `eclairage_variable.pgm`, là où Otsu échoue. |
| 14 | **Segmentation par k-moyennes** <br>`kmeans` · chap. 6 | k-moyennes sur l'intensité (1D) ou la couleur (3D) : initialisation k-means++ (graine), puis affectation au centre le plus proche et recalcul des centres, jusqu'à ce qu'aucune étiquette ne change ou `max_iter`. Sortie : chaque pixel prend la valeur de son centre. Afficher les centres. |

</details>

### Lot 5 — Détection de contours

**14 algorithmes · difficulté ★★★ · branche `lot5`**

La **détection de contours** : dérivées, gradients de Roberts, Prewitt, Sobel et isotrope, Laplacien, passages par zéro, LoG, **Canny**, **transformée de Hough** (droites et cercles) et fermeture des contours. Algorithmes classiques, avec des résultats très visuels.

<details>
<summary><b>Voir les 14 algorithmes du lot 5</b></summary>

| # | Algorithme | Ce qu'il doit faire |
|---|---|---|
| 1 | **Dérivée discrète 1D** <br>`derivee` · chap. 5 | Masque `[-1, 0, 1]` (centré) ou `[-1, 1]` (simple) selon x ou y, sortie `|valeur|`. |
| 2 | **Gradient de Roberts** <br>`roberts` · chap. 5 | `Gx = [[1,0],[0,−1]]`, `Gy = [[0,1],[−1,0]]`, sortie `√(Gx² + Gy²)` bornée. |
| 3 | **Gradient de Prewitt** <br>`prewitt` · chap. 5 | `Gx = [[−1,0,1]] × 3 lignes`, `Gy` = transposé ; norme. |
| 4 | **Gradient de Sobel** <br>`sobel` · chap. 5 | `Gx = [[−1,0,1],[−2,0,2],[−1,0,1]]`, `Gy` = transposé ; norme. |
| 5 | **Gradient isotrope** <br>`isotrope` · chap. 5 | Comme Sobel, avec √2 à la place de 2 ; norme. |
| 6 | **Gradient complet (Gx, Gy, norme, direction)** <br>`gradient` · chap. 5 | Opérateur au choix ; 4 sorties : norme, gx + 128, gy + 128, direction `atan2(gy, gx)·127/π + 128`. |
| 7 | **Seuillage du gradient** <br>`seuil_gradient` · chap. 5 | Contour (255) si `|G| > seuil`, sinon 0. |
| 8 | **Détecteur de Canny** <br>`canny` · chap. 5 | (1) lissage gaussien σ (taille `2⌈3σ⌉ + 1`) ; (2) Sobel ; (3) **suppression des non-maxima** dans la direction du gradient (4 directions) ; (4) **hystérésis** : pixels ≥ haut, plus ceux ≥ bas connectés en 8-connexité. Contours de 1 pixel. Erreur si bas > haut. |
| 9 | **Laplacien** <br>`laplacien` · chap. 5 | Masque 4 voisins `[[0,1,0],[1,−4,1],[0,1,0]]` ou 8 voisins `[[1,1,1],[1,−8,1],[1,1,1]]`. Affichage décalé (+128) ou en valeur absolue. |
| 10 | **Passages par zéro du Laplacien** <br>`passage_zero` · chap. 5 | Laplacien, puis contour là où un voisin (droite, bas, diagonales) a le signe opposé avec `|v − u| > seuil`. |
| 11 | **Laplacien de gaussienne (LoG / Marr-Hildreth)** <br>`log` · chap. 5 | Laplacien de gaussienne (Marr-Hildreth) : lissage gaussien σ, puis Laplacien, puis passages par zéro. Sorties : contours + LoG (+128). |
| 12 | **Transformée de Hough : droites** <br>`hough_droites` · chap. 5 | Image binaire telle quelle, sinon carte |Sobel| ≥ seuil_contour. Chaque point vote dans l'accumulateur `ρ = x·cosθ + y·sinθ` (θ de 0 à 179°). On prend les pics successifs ≥ votes_min (en effaçant le voisinage de chaque pic). Sorties : droites dessinées en rouge, accumulateur, contours utilisés. Afficher θ, ρ et les votes. Doit retrouver les 3 droites de `droites.pgm`. |
| 13 | **Transformée de Hough : cercles** <br>`hough_cercles` · chap. 5 | Accumulateur 3D (a, b, r) pour r de rmin à rmax : chaque point de contour vote pour les centres possibles. On garde un pic si la part du cercle couverte ≥ taux_votes. Cercles dessinés en rouge. Doit retrouver les 3 cercles de `cercles.pgm`. |
| 14 | **Fermeture des contours (meilleur chemin)** <br>`fermeture_contours` · chap. 7 | Contours fins (non-maxima de Sobel > seuil). Depuis chaque extrémité (pixel à 1 voisin), suivre le meilleur chemin dans le gradient (voisin de plus forte norme, en avançant) sur au plus `longueur_max` pixels. Garder le chemin seulement s'il rejoint un autre contour. Sorties : résultat, visualisation (ajouts en rouge), contours avant fermeture. |

</details>

### Lot 6 — Régions, images binaires et morphologie

**18 algorithmes · difficulté ★★★ · branche `lot6`**

La **segmentation en régions** (division-fusion, croissance de régions), les **images binaires** (étiquetage en 1 ou 2 parcours, contours, codage de Freeman, hystérésis, transformée de distance) et la **morphologie mathématique** (érosion, dilatation, ouverture, fermeture, gradients, chapeaux, squelette).

<details>
<summary><b>Voir les 18 algorithmes du lot 6</b></summary>

| # | Algorithme | Ce qu'il doit faire |
|---|---|---|
| 1 | **Division-fusion (split and merge)** <br>`division_fusion` · chap. 6 | **Division** : découpage récursif en 4 de tout bloc dont la variance > seuil (et de côté > taille_min). **Fusion** : réunir deux régions adjacentes si la variance de leur union ≤ seuil (union-find). Sorties : image des moyennes, régions en couleur, découpage (frontières des blocs). Afficher le nombre de blocs et de régions. |
| 2 | **Croissance de régions** <br>`croissance_regions` · chap. 6 | Depuis chaque germe `x,y;x,y`, ajouter les voisins-4 dont `|v − moyenne de la région| ≤ tolerance` (moyenne mise à jour). Sans germe : chaque pixel non affecté (ordre de balayage) démarre une nouvelle région. Sorties : moyennes + régions en couleur. |
| 3 | **Étiquetage des composantes connexes (2 parcours)** <br>`etiquetage` · chap. 7 | **Deux parcours** : (1) haut→bas, gauche→droite, étiquette provisoire = min des voisins déjà vus (gauche, haut, + diagonales en 8-connexité), en notant les équivalences ; (2) remplacer chaque étiquette par sa représentante, numérotée dans l'ordre de balayage. Afficher le nombre d'objets, puis l'aire, la boîte englobante et le centre de chacun. Couleur déterministe par étiquette. |
| 4 | **Étiquetage des composantes connexes (1 parcours)** <br>`etiquetage_1_parcours` · chap. 7 | Un seul balayage : à chaque nouveau pixel objet non étiqueté, on propage immédiatement l'étiquette à tout l'objet (pile). Doit donner **les mêmes numéros** que `etiquetage`. |
| 5 | **Étiquetage des contours d'objets** <br>`contours_binaires` · chap. 7 | Contour = pixel objet ayant au moins un voisin-4 de fond (ou le bord de l'image). Puis étiquetage des contours en 8-connexité. Sorties : contours (0/255) + contours étiquetés en couleur. |
| 6 | **Codage de Freeman du contour** <br>`freeman` · chap. 7 | On garde le plus grand objet ; départ = son premier pixel en balayage ; suivi du contour extérieur, codes `3 2 1 / 4 x 0 / 5 6 7` (8-connexité) ou 0-3 (4-connexité). Arrêt au retour au départ avec le même premier pas. Afficher le départ, la chaîne, sa longueur et le périmètre (1 par pas droit, √2 par pas diagonal). Sortie : contour en rouge, départ en vert. |
| 7 | **Seuillage par hystérésis** <br>`hysteresis` · chap. 7 | Pixels > haut = contours sûrs ; on ajoute ceux > bas connectés en 8-connexité (pile). Erreur si bas > haut. |
| 8 | **Transformée de distance** <br>`distance` · chap. 7 | Transformée de distance D4 (Manhattan) ou D8 (échiquier) en 2 passes (avant puis arrière). Sortie normalisée 0-255 ; afficher la distance max. |
| 9 | **Érosion** <br>`erosion` · chap. 7 | Min sur l'élément structurant (croix, carré ou disque de taille impaire) : un seul pixel de fond sous l'élément → fond. Mode binaire (seuil) ou niveaux de gris. |
| 10 | **Dilatation** <br>`dilatation` · chap. 7 | Max sur l'élément structurant (élément réfléchi) : au moins un pixel objet → objet. |
| 11 | **Ouverture** <br>`ouverture` · chap. 7 | Érosion puis dilatation : enlève les petits objets et les pointes. |
| 12 | **Fermeture** <br>`fermeture` · chap. 7 | Dilatation puis érosion : bouche les trous et les fissures. |
| 13 | **Gradient morphologique interne** <br>`gradient_interne` · chap. 7 | `image − érodée` (contour intérieur). |
| 14 | **Gradient morphologique externe** <br>`gradient_externe` · chap. 7 | `dilatée − image` (contour extérieur). |
| 15 | **Gradient morphologique** <br>`gradient_morpho` · chap. 7 | `dilatée − érodée` (contour épais). |
| 16 | **Chapeau haut-de-forme blanc (top-hat)** <br>`chapeau_blanc` · chap. 7 | `image − ouverture` : petits objets clairs (en mode gris). |
| 17 | **Chapeau haut-de-forme noir (black-hat)** <br>`chapeau_noir` · chap. 7 | `fermeture − image` : petits détails sombres. |
| 18 | **Squelette morphologique** <br>`squelette` · chap. 7 | Squelette de Lantuéjoul : `S = ∪_k [E^k(X) − ouverture(E^k(X))]`, en érodant jusqu'à ce que l'image soit vide. Afficher le nombre d'érosions. |

</details>


---

## 3. Démarrer (pour chaque étudiant)

```bash
git clone https://github.com/DarelleHapket/Projet-Traitement-d-images-Groupe6.git
cd Projet-Traitement-d-images-Groupe6
git checkout -b lotN            # N = numéro de ton lot (1 à 6)
make                            # compile le programme ./traitimg
./tests/tester_tout.sh N        # au début : tous tes algorithmes sont « A FAIRE »
```

Ensuite, ouvre ton fichier `src/lotN_*.c` : il contient déjà la **liste de tes algorithmes**, un **exemple complet** et les **lignes du registre** déjà prêtes (il suffit d'enlever les `//`). Pour chaque algorithme :

1. écris la fonction (formule du cours, fiche du cahier des charges) ;
2. active-le dans le tableau `ALGOS[]` en bas du fichier, en enlevant les `//` de ses lignes ;
3. `make`, puis teste : `./traitimg <id> images/scene.pgm` et `./tests/tester_tout.sh N` ;
4. `git add src/lotN_*.c && git commit -m "lotN: ajoute <algo>" && git push origin lotN`.

Quand tout ton lot est `OK` : ouvre une **Pull Request `lotN → main`** sur GitHub (voir [CONTRIBUTING.md](CONTRIBUTING.md)).

> ⚠️ Tu ne modifies **que ton fichier de lot**. Tu ne pousses **jamais** sur `main`.

---

## 4. Utiliser le logiciel

```bash
make                    # compile
./traitimg              # menu interactif
make images             # (re)crée les images de test dans images/
make test               # teste tous les lots
```

### Menu interactif

```
=== MENU PRINCIPAL ===
  Image courante : images/scene.pgm (256x256, gris)
   1. Charger une image
   2. Lot 1 — Histogramme et transformations ponctuelles (18)
   3. Lot 2 — Opérations arithmétiques, logiques et géométrie (16)
   4. Lot 3 — Convolution, filtres et bruit (12)
   5. Lot 4 — Fourier, filtrage fréquentiel et seuillage (14)
   6. Lot 5 — Détection de contours (14)
   7. Lot 6 — Régions, images binaires et morphologie (18)
   8. Afficher l'image courante (visionneuse)
   9. Aperçu de l'image dans le terminal
  10. Annuler la dernière opération
  11. Revenir à l'image originale
  12. Enregistrer l'image courante sous...
  13. Liste de tous les algorithmes
  14. Générer les images de test (dossier images/)
  15. Ouverture automatique des résultats : OUI
   0. Quitter
```

Le nombre entre parenthèses indique combien d'algorithmes du lot sont déjà écrits. Pour chaque paramètre, **Entrée** garde la valeur par défaut. Les résultats vont dans `resultats/` et s'ouvrent dans la visionneuse. On peut enchaîner les opérations : le résultat devient alors l'image courante.

### Ligne de commande

```bash
./traitimg --liste                                  # algorithmes disponibles
./traitimg --aide canny                             # paramètres d'un algorithme
./traitimg <algo> <image> [nom=valeur ...] [-o dossier]
./traitimg egalisation images/peu_contraste.pgm
./traitimg canny images/scene.pgm sigma=1.4 seuil_bas=30 seuil_haut=80
```

### Images de test (`images/`)

| Image | Sert à tester |
|---|---|
| `scene.pgm` | usage général (formes sur un dégradé) |
| `peu_contraste.pgm` | histogramme, étirement, égalisation |
| `sombre.pgm` | correction gamma |
| `couleur.ppm` | canaux, filtres couleur, k-moyennes |
| `bruit_sel_poivre.pgm` | médian, min, max, rang |
| `bruit_periodique.pgm` | spectre de Fourier, coupe-bande |
| `eclairage_variable.pgm` | seuillage adaptatif (à comparer avec Otsu) |
| `formes_binaires.pgm` | étiquetage, Freeman, distance, morphologie |
| `droites.pgm`, `cercles.pgm` | transformée de Hough |
| `contours_troues.pgm` | fermeture des contours |
| `mouvement_1.pgm`, `mouvement_2.pgm` | soustraction (détection de mouvement) |

Format accepté : PGM (gris) et PPM (couleur), en ASCII ou en binaire. Pour convertir une photo : `convert photo.jpg photo.pgm`.

---

## 5. Structure du projet

```
Projet-Traitement-d-images-Groupe6/
├── README.md  CAHIER_DES_CHARGES_6_MEMBRES.md  CONTRIBUTING.md  GITHUB_SETUP.md
├── Makefile
├── src/
│   ├── image.h/.c  algo.h/.c  main.c  generer_images.c    socle commun (coordinateur)
│   └── lot1_…c  …  lot6_…c                                un fichier par étudiant
├── images/                 images de test
├── tests/tester_tout.sh    test de tous les lots (ou d'un seul : ./tests/tester_tout.sh 3)
└── .github/                modèle de Pull Request + compilation automatique
```

## 6. Règles

1. **C uniquement**, aucune bibliothèque externe (stdlib + libm).
2. Chacun ne modifie **que son fichier** `src/lotN_*.c`.
3. Les `id`, paramètres et sorties respectent **exactement** le cahier des charges.
4. Pas de push sur `main` : tout passe par une **Pull Request**, que le coordinateur fusionne.
5. Avant la Pull Request : `make` sans avertissement et `./tests/tester_tout.sh N` sans `ECHEC` ni `A FAIRE`.

## 📞 Contact

- **Coordinateur** : _[À remplir]_
- **Groupe WhatsApp / Discord** : _[À remplir]_
