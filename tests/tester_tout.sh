#!/bin/bash
# Lance les algorithmes sur une image adaptée et vérifie qu'ils réussissent.
# Utilisation (depuis la racine du projet) :
#   ./tests/tester_tout.sh        tous les lots
#   ./tests/tester_tout.sh 3      seulement le lot 3
# Un algorithme pas encore écrit (absent du tableau ALGOS) est signalé « A FAIRE ».
cd "$(dirname "$0")/.." || exit 1
FILTRE="$1"
LOT_COURANT=0
[ -x ./traitimg ] || make -s || exit 1
[ -f images/scene.pgm ] || ./traitimg --generer-images images > /dev/null
OUT=resultats/tests
rm -rf "$OUT"; mkdir -p "$OUT"
I=images
ok=0; ko=0; afaire=0
section() { LOT_COURANT=$1; [ -z "$FILTRE" ] || [ "$FILTRE" = "$1" ] && echo "== Lot $1 : $2"; }
t() {   # t <algo> <image> [params...]
    [ -z "$FILTRE" ] || [ "$FILTRE" = "$LOT_COURANT" ] || return 0
    if ! ./traitimg --aide "$1" > /dev/null 2>&1; then
        afaire=$((afaire+1)); printf "  A FAIRE %s\n" "$1"; return 0
    fi
    if NO_COLOR=1 ./traitimg "$@" -o "$OUT" > "$OUT/$1.log" 2>&1; then
        ok=$((ok+1)); printf "  OK      %s\n" "$1"
    else
        ko=$((ko+1)); printf "  ECHEC   %s  (voir %s/%s.log)\n" "$1" "$OUT" "$1"
    fi
}
section 1 "histogramme et transformations ponctuelles"
t info $I/couleur.ppm
t histogramme $I/peu_contraste.pgm
t stats $I/scene.pgm
t gris $I/couleur.ppm
t canal $I/couleur.ppm canal=v
t quantification $I/scene.pgm bits=2
t sous_echantillonnage $I/scene.pgm facteur=4
t luminosite $I/scene.pgm decalage=-60
t negatif $I/scene.pgm
t etirement $I/peu_contraste.pgm
t saturation $I/peu_contraste.pgm smin=80 smax=140
t morceaux $I/scene.pgm
t gamma $I/sombre.pgm gamma=0.4
t egalisation $I/peu_contraste.pgm
t egalisation_locale $I/eclairage_variable.pgm fenetre=15
t specification $I/peu_contraste.pgm ref=$I/scene.pgm
t lut $I/scene.pgm
t etirement_auto $I/peu_contraste.pgm
section 2 "arithmétique, logique, géométrie"
t et $I/formes_binaires.pgm ref=$I/scene.pgm
t ou $I/formes_binaires.pgm ref=$I/scene.pgm
t xou $I/formes_binaires.pgm ref=$I/scene.pgm
t non $I/formes_binaires.pgm
t addition $I/scene.pgm ref=$I/sombre.pgm
t soustraction $I/mouvement_1.pgm ref=$I/mouvement_2.pgm absolu=true
t multiplication $I/scene.pgm ratio=1.3
t melange $I/scene.pgm ref=$I/peu_contraste.pgm alpha=0.6
t moyenne_images $I/bruit_sel_poivre.pgm refs=$I/scene.pgm,$I/peu_contraste.pgm
t zoom_ppv $I/scene.pgm echelle=1.5
t zoom_bilineaire $I/scene.pgm echelle=0.5
t zoom_bicubique $I/scene.pgm echelle=2
t miroir $I/couleur.ppm axe=les_deux
t rotation90 $I/couleur.ppm quarts=1
t rotation $I/scene.pgm angle=30
t recadrage $I/scene.pgm x=20 y=20 largeur=100 hauteur=80
section 3 "convolution, filtres, bruit"
t convolution $I/scene.pgm noyau=1,2,1,2,4,2,1,2,1 normaliser=true
t moyenneur $I/scene.pgm taille=5
t gaussien $I/couleur.ppm taille=7 sigma=1.5
t gaussien_separable $I/scene.pgm taille=7 sigma=1.5
t rehaussement $I/scene.pgm intensite=1.5
t relief $I/scene.pgm
t median $I/bruit_sel_poivre.pgm taille=3
t min $I/scene.pgm
t max $I/scene.pgm
t rang $I/bruit_sel_poivre.pgm rang=0.3
t bruit_sel_poivre $I/scene.pgm densite=0.1
t bruit_gaussien $I/scene.pgm sigma=15
section 4 "Fourier et seuillage"
t spectre $I/bruit_periodique.pgm
t fft_aller_retour $I/scene.pgm
t passe_bas $I/scene.pgm coupure=0.1 type=ideal
t passe_haut $I/scene.pgm coupure=0.05 type=gaussien
t passe_bande $I/scene.pgm
t coupe_bande $I/bruit_periodique.pgm "points=20,0" rayon=3
t rehaussement_freq $I/scene.pgm gain=1.5
t seuil $I/scene.pgm seuil=120
t multi_seuils $I/scene.pgm seuils=60,120,190
t otsu $I/scene.pgm
t isodata $I/scene.pgm
t seuil_optimal $I/scene.pgm
t seuil_adaptatif $I/eclairage_variable.pgm fenetre=41 methode=moyenne k=10
t kmeans $I/couleur.ppm k=4 espace=couleur
section 5 "contours"
t derivee $I/scene.pgm axe=y
t roberts $I/scene.pgm
t prewitt $I/scene.pgm
t sobel $I/scene.pgm
t isotrope $I/scene.pgm
t gradient $I/scene.pgm
t seuil_gradient $I/scene.pgm seuil=80
t canny $I/scene.pgm
t laplacien $I/scene.pgm masque=8
t passage_zero $I/scene.pgm seuil=40
t log $I/scene.pgm sigma=2
t hough_droites $I/droites.pgm votes_min=60 max_droites=5
t hough_cercles $I/cercles.pgm rmin=20 rmax=50
t fermeture_contours $I/contours_troues.pgm seuil=250 longueur_max=40
section 6 "régions, binaires, morphologie"
t division_fusion $I/scene.pgm seuil_variance=150
t croissance_regions $I/scene.pgm tolerance=15
t etiquetage $I/formes_binaires.pgm connexite=8
t etiquetage_1_parcours $I/formes_binaires.pgm connexite=4
t contours_binaires $I/formes_binaires.pgm
t freeman $I/formes_binaires.pgm
t hysteresis $I/scene.pgm seuil_bas=100 seuil_haut=210
t distance $I/formes_binaires.pgm distance=d4
t erosion $I/formes_binaires.pgm
t dilatation $I/formes_binaires.pgm element=carre taille=5
t ouverture $I/formes_binaires.pgm
t fermeture $I/formes_binaires.pgm element=disque taille=7
t gradient_interne $I/formes_binaires.pgm
t gradient_externe $I/formes_binaires.pgm
t gradient_morpho $I/scene.pgm mode=gris
t chapeau_blanc $I/eclairage_variable.pgm mode=gris element=carre taille=25
t chapeau_noir $I/scene.pgm mode=gris
t squelette $I/formes_binaires.pgm
echo
echo "Résultat : $ok réussis, $ko échecs, $afaire à faire. Images dans $OUT/"
[ $ko -eq 0 ]
