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
 * Utilitaire interne : applique une LUT 256 cases à toute l'image (tous canaux).
 * ========================================================================= */
static Image *appliquer_lut(const Image *in, const unsigned char lut[256])
{
    Image *r = img_copy(in);
    if (!r) { erreur("mémoire insuffisante"); return NULL; }
    size_t n = (size_t)in->w * in->h * in->c;
    for (size_t i = 0; i < n; i++)
        r->px[i] = lut[in->px[i]];
    return r;
}

/* ---------------------------------------------------------------------------
 * Utilitaire : choisit le canal à analyser selon le paramètre "canal".
 * Renvoie une image grise (à libérer) correspondant au canal demandé.
 * "gris" sur une image couleur → conversion BT.601.
 * "r", "v", "b" sur une image couleur → extraction du canal.
 * Sur une image déjà grise, retourne toujours une copie grise.
 * ------------------------------------------------------------------------- */
static Image *extraire_canal_analyse(const Image *in, const char *canal)
{
    if (in->c == 1)
        return img_copy(in);
    if (!strcmp(canal, "r") || !strcmp(canal, "R")) {
        Image *g = img_new(in->w, in->h, 1);
        if (!g) return NULL;
        for (int y = 0; y < in->h; y++)
            for (int x = 0; x < in->w; x++)
                PIX(g, x, y, 0) = PIX(in, x, y, 0);
        return g;
    }
    if (!strcmp(canal, "v") || !strcmp(canal, "V")) {
        Image *g = img_new(in->w, in->h, 1);
        if (!g) return NULL;
        for (int y = 0; y < in->h; y++)
            for (int x = 0; x < in->w; x++)
                PIX(g, x, y, 0) = PIX(in, x, y, 1);
        return g;
    }
    if (!strcmp(canal, "b") || !strcmp(canal, "B")) {
        Image *g = img_new(in->w, in->h, 1);
        if (!g) return NULL;
        for (int y = 0; y < in->h; y++)
            for (int x = 0; x < in->w; x++)
                PIX(g, x, y, 0) = PIX(in, x, y, 2);
        return g;
    }
    /* "gris" ou toute autre valeur */
    return img_gris(in);
}

/* ===========================================================================
 * 1. info — Informations sur l'image (chap. 1)
 * ========================================================================= */
static int a_info(const Image *in, const Params *p, Sorties *s)
{
    (void)p; (void)s;
    int nbp = in->w * in->h;

    /* min et max */
    int vmin = 255, vmax = 0;
    size_t total = (size_t)nbp * in->c;
    for (size_t i = 0; i < total; i++) {
        if (in->px[i] < vmin) vmin = in->px[i];
        if (in->px[i] > vmax) vmax = in->px[i];
    }

    long taille_bits = (long)in->w * in->h * in->c * 8;

    printf("  Largeur        : %d pixels\n", in->w);
    printf("  Hauteur        : %d pixels\n", in->h);
    printf("  Canaux         : %d (%s)\n", in->c, in->c == 1 ? "niveaux de gris" : "couleur RVB");
    printf("  Nombre pixels  : %d\n", nbp);
    printf("  Min / Max      : %d / %d\n", vmin, vmax);
    printf("  Taille mémoire : %ld bits  (%ld octets)\n", taille_bits, taille_bits / 8);
    return 0;
}

/* ===========================================================================
 * 2. histogramme — H(k) = nombre de pixels de niveau k (chap. 2)
 * ========================================================================= */
static int a_histogramme(const Image *in, const Params *p, Sorties *s)
{
    const char *canal = par_str(p, "canal", "gris");

    Image *src = extraire_canal_analyse(in, canal);
    if (!src) { erreur("mémoire insuffisante"); return 1; }

    long h[256];
    histogramme(src, 0, h);

    /* Affichage textuel : niveaux non nuls */
    printf("  Histogramme (canal=%s) :\n", canal);
    long hmax = 0;
    for (int k = 0; k < 256; k++) if (h[k] > hmax) hmax = h[k];
    for (int k = 0; k < 256; k++) {
        if (!h[k]) continue;
        int barres = hmax > 0 ? (int)(h[k] * 40 / hmax) : 0;
        printf("  %3d : %6ld |", k, h[k]);
        for (int b = 0; b < barres; b++) printf("*");
        printf("\n");
    }

    /* Histogramme cumulé */
    long hcum[256];
    hcum[0] = h[0];
    for (int k = 1; k < 256; k++) hcum[k] = hcum[k-1] + h[k];

    /* Images */
    Image *img_h   = histogramme_image(h,    200);
    Image *img_cum = histogramme_image(hcum, 200);

    img_free(src);

    if (!img_h || !img_cum) {
        img_free(img_h); img_free(img_cum);
        erreur("mémoire insuffisante");
        return 1;
    }

    sortie_ajouter(s, "histogramme",        img_h);
    sortie_ajouter(s, "histogramme_cumule", img_cum);
    return 0;
}

/* ===========================================================================
 * 3. stats — Statistiques (luminance, contraste, médiane) (chap. 2)
 * ========================================================================= */
static int a_stats(const Image *in, const Params *p, Sorties *s)
{
    (void)s;
    const char *canal = par_str(p, "canal", "gris");

    Image *src = extraire_canal_analyse(in, canal);
    if (!src) { erreur("mémoire insuffisante"); return 1; }

    long h[256];
    histogramme(src, 0, h);
    img_free(src);

    long nbp = (long)in->w * in->h;

    /* Moyenne (luminance) */
    double somme = 0.0, somme2 = 0.0;
    for (int k = 0; k < 256; k++) {
        somme  += (double)h[k] * k;
        somme2 += (double)h[k] * k * k;
    }
    double moyenne = somme / nbp;
    double variance = somme2 / nbp - moyenne * moyenne;
    double ecart_type = sqrt(variance > 0 ? variance : 0.0);

    /* Min, max */
    int vmin = 0, vmax = 255;
    for (int k = 0;   k < 256; k++) { if (h[k]) { vmin = k; break; } }
    for (int k = 255; k >= 0;  k--) { if (h[k]) { vmax = k; break; } }

    /* Médiane : premier niveau où le cumul atteint nbp/2 */
    long cumul = 0;
    int mediane = 0;
    for (int k = 0; k < 256; k++) {
        cumul += h[k];
        if (cumul >= nbp / 2) { mediane = k; break; }
    }

    printf("  Statistiques (canal=%s) :\n", canal);
    printf("  Luminance (moyenne)  : %.2f\n", moyenne);
    printf("  Contraste (écart-type): %.2f\n", ecart_type);
    printf("  Min                  : %d\n", vmin);
    printf("  Max                  : %d\n", vmax);
    printf("  Dynamique (max-min)  : %d\n", vmax - vmin);
    printf("  Médiane              : %d\n", mediane);
    return 0;
}

/* ===========================================================================
 * 4. gris — Conversion couleur -> niveaux de gris (chap. 2)
 *    Y = 0.299 R + 0.587 G + 0.114 B  (BT.601)
 * ========================================================================= */
static int a_gris(const Image *in, const Params *p, Sorties *s)
{
    (void)p;
    Image *r = img_gris(in);
    if (!r) { erreur("mémoire insuffisante"); return 1; }
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 5. canal — Extraction d'un canal R, V ou B (chap. 2)
 * ========================================================================= */
static int a_canal(const Image *in, const Params *p, Sorties *s)
{
    if (in->c != 3) { erreur("l'image d'entrée doit être en couleur (3 canaux)"); return 1; }

    const char *canal = par_str(p, "canal", "r");
    int ch = 0;
    if (!strcmp(canal, "r") || !strcmp(canal, "R")) ch = 0;
    else if (!strcmp(canal, "v") || !strcmp(canal, "V")) ch = 1;
    else if (!strcmp(canal, "b") || !strcmp(canal, "B")) ch = 2;
    else { erreur("canal invalide : utilisez r, v ou b"); return 1; }

    Image *r = img_new(in->w, in->h, 1);
    if (!r) { erreur("mémoire insuffisante"); return 1; }

    for (int y = 0; y < in->h; y++)
        for (int x = 0; x < in->w; x++)
            PIX(r, x, y, 0) = PIX(in, x, y, ch);

    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 6. quantification — Réduction des niveaux (chap. 1)
 *    L = 2^bits ; q = floor(v*L/256) ; out = q*255/(L-1)
 * ========================================================================= */
static int a_quantifier(const Image *in, const Params *p, Sorties *s)
{
    int bits = par_int(p, "bits", 4);
    if (bits < 1 || bits > 8) { erreur("bits doit être entre 1 et 8"); return 1; }

    int L = 1 << bits;   /* 2^bits */

    unsigned char lut[256];
    for (int v = 0; v < 256; v++) {
        int q = (int)floor((double)v * L / 256.0);
        if (q >= L) q = L - 1;
        lut[v] = (unsigned char)(q * 255 / (L - 1));
    }

    Image *r = appliquer_lut(in, lut);
    if (!r) return 1;

    printf("  Quantification sur %d bit%s : %d niveaux conservés\n",
           bits, bits > 1 ? "s" : "", L);
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 7. sous_echantillonnage — Garde 1 pixel sur f (chap. 1)
 * ========================================================================= */
static int a_sous_echantillonner(const Image *in, const Params *p, Sorties *s)
{
    int f = par_int(p, "facteur", 2);
    if (f < 1) { erreur("le facteur doit être >= 1"); return 1; }

    int nw = (int)ceil((double)in->w / f);
    int nh = (int)ceil((double)in->h / f);

    Image *r = img_new(nw, nh, in->c);
    if (!r) { erreur("mémoire insuffisante"); return 1; }

    for (int y = 0; y < nh; y++)
        for (int x = 0; x < nw; x++)
            for (int c = 0; c < in->c; c++)
                PIX(r, x, y, c) = PIX(in, x * f, y * f, c);

    printf("  Taille originale : %d×%d → sortie : %d×%d (facteur %d)\n",
           in->w, in->h, nw, nh, f);
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 8. luminosite — out = in + d, borné [0,255] (chap. 2)
 * ========================================================================= */
static int a_luminosite(const Image *in, const Params *p, Sorties *s)
{
    int d = par_int(p, "decalage", 50);

    Image *r = img_copy(in);
    if (!r) { erreur("mémoire insuffisante"); return 1; }

    size_t n = (size_t)in->w * in->h * in->c;
    for (size_t i = 0; i < n; i++)
        r->px[i] = clamp8((double)in->px[i] + d);

    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 9. negatif — out = 255 - in (chap. 2)
 * ========================================================================= */
static int a_negatif(const Image *in, const Params *p, Sorties *s)
{
    (void)p;
    unsigned char lut[256];
    for (int v = 0; v < 256; v++) lut[v] = (unsigned char)(255 - v);
    Image *r = appliquer_lut(in, lut);
    if (!r) return 1;
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 10. etirement — Étirement linéaire [min,max] -> [0,255] (chap. 2)
 *     Traitement par canal sur une image couleur.
 * ========================================================================= */
static int a_etirement(const Image *in, const Params *p, Sorties *s)
{
    (void)p;
    Image *r = img_copy(in);
    if (!r) { erreur("mémoire insuffisante"); return 1; }

    for (int c = 0; c < in->c; c++) {
        /* min et max du canal */
        int vmin = 255, vmax = 0;
        for (int y = 0; y < in->h; y++)
            for (int x = 0; x < in->w; x++) {
                int v = PIX(in, x, y, c);
                if (v < vmin) vmin = v;
                if (v > vmax) vmax = v;
            }

        printf("  Canal %d : min=%d  max=%d\n", c, vmin, vmax);

        if (vmax == vmin) continue; /* image constante : inchangée */

        double scale = 255.0 / (vmax - vmin);
        for (int y = 0; y < in->h; y++)
            for (int x = 0; x < in->w; x++)
                PIX(r, x, y, c) = clamp8((PIX(in, x, y, c) - vmin) * scale);
    }

    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 11. saturation — Transformation linéaire avec saturation (chap. 2)
 *     in <= Smin -> 0 ; in >= Smax -> 255 ; sinon linéaire
 * ========================================================================= */
static int a_saturation(const Image *in, const Params *p, Sorties *s)
{
    int smin = par_int(p, "smin", 50);
    int smax = par_int(p, "smax", 200);
    if (smin >= smax) { erreur("smin doit être strictement inférieur à smax"); return 1; }

    unsigned char lut[256];
    for (int v = 0; v < 256; v++) {
        if (v <= smin)      lut[v] = 0;
        else if (v >= smax) lut[v] = 255;
        else                lut[v] = clamp8(255.0 * (v - smin) / (smax - smin));
    }

    Image *r = appliquer_lut(in, lut);
    if (!r) return 1;
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 12. morceaux — Transformation linéaire par morceaux (chap. 2)
 *     Passe par (0,0), (p1x,p1y), (p2x,p2y), (255,255)
 * ========================================================================= */
static int a_morceaux(const Image *in, const Params *p, Sorties *s)
{
    int p1x = par_int(p, "p1x", 64);
    int p1y = par_int(p, "p1y", 32);
    int p2x = par_int(p, "p2x", 192);
    int p2y = par_int(p, "p2y", 224);

    if (!(0 < p1x && p1x < p2x && p2x < 255)) {
        erreur("il faut 0 < p1x < p2x < 255");
        return 1;
    }

    unsigned char lut[256];
    for (int v = 0; v < 256; v++) {
        double out;
        if (v <= p1x)      out = (double)v * p1y / p1x;
        else if (v <= p2x) out = p1y + (double)(v - p1x) * (p2y - p1y) / (p2x - p1x);
        else               out = p2y + (double)(v - p2x) * (255 - p2y) / (255 - p2x);
        lut[v] = clamp8(out);
    }

    Image *r = appliquer_lut(in, lut);
    if (!r) return 1;
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 13. gamma — Correction gamma (chap. 2)
 *     out = 255 * (in/255)^gamma   via LUT
 * ========================================================================= */
static int a_gamma(const Image *in, const Params *p, Sorties *s)
{
    double g = par_float(p, "gamma", 0.5);
    if (g <= 0.0) { erreur("gamma doit être > 0"); return 1; }

    unsigned char lut[256];
    for (int v = 0; v < 256; v++)
        lut[v] = clamp8(255.0 * pow(v / 255.0, g));

    Image *r = appliquer_lut(in, lut);
    if (!r) return 1;
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 14. egalisation — Égalisation d'histogramme globale (chap. 2)
 *     (1) h(i)  (2) hn(i) = h(i)/Nbp  (3) C(i) = sum hn(j)  (4) out = C(in)*255
 * ========================================================================= */
static int a_egalisation(const Image *in, const Params *p, Sorties *s)
{
    (void)p;

    /* Travail sur l'image en niveaux de gris */
    Image *src = img_gris(in);
    if (!src) { erreur("mémoire insuffisante"); return 1; }

    long h[256];
    histogramme(src, 0, h);

    long nbp = (long)src->w * src->h;

    /* Histogramme cumulé normalisé → LUT */
    unsigned char lut[256];
    double cumul = 0.0;
    for (int k = 0; k < 256; k++) {
        cumul += (double)h[k] / nbp;
        lut[k] = clamp8(cumul * 255.0);
    }

    /* Image avant (histogramme) */
    Image *hav = histogramme_image(h, 200);

    /* Image égalisée */
    Image *r = appliquer_lut(src, lut);
    img_free(src);

    if (!r || !hav) {
        img_free(r); img_free(hav);
        erreur("mémoire insuffisante");
        return 1;
    }

    /* Histogramme après */
    long h2[256];
    histogramme(r, 0, h2);
    Image *hap = histogramme_image(h2, 200);
    if (!hap) { img_free(r); img_free(hav); erreur("mémoire insuffisante"); return 1; }

    sortie_ajouter(s, "resultat",           r);
    sortie_ajouter(s, "histogramme_avant",  hav);
    sortie_ajouter(s, "histogramme_apres",  hap);
    return 0;
}

/* ===========================================================================
 * 15. egalisation_locale — Égalisation d'histogramme locale (chap. 2)
 *     Pour chaque pixel : out = 255 * (nb pixels de la fenêtre <= in) / w²
 *     Stratégie : histogramme glissant ligne par ligne.
 * ========================================================================= */
static int a_egalisation_locale(const Image *in, const Params *p, Sorties *s)
{
    int fw = par_int(p, "fenetre", 7);
    if (fw < 3 || fw > 101 || fw % 2 == 0) {
        erreur("la taille de la fenêtre doit être un entier impair entre 3 et 101");
        return 1;
    }

    int r = fw / 2; /* rayon */

    Image *src = img_gris(in);
    if (!src) { erreur("mémoire insuffisante"); return 1; }

    Image *res = img_new(src->w, src->h, 1);
    if (!res) { img_free(src); erreur("mémoire insuffisante"); return 1; }

    int W = src->w, H = src->h;
    long w2 = (long)fw * fw;

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            /* Comptage brut dans la fenêtre (bords répliqués via img_at) */
            int val = PIX(src, x, y, 0);
            long cnt = 0;
            for (int dy = -r; dy <= r; dy++)
                for (int dx = -r; dx <= r; dx++)
                    if (img_at(src, x + dx, y + dy, 0) <= (unsigned char)val)
                        cnt++;
            PIX(res, x, y, 0) = clamp8((double)cnt * 255.0 / w2);
        }
    }

    img_free(src);
    sortie_ajouter(s, "resultat", res);
    return 0;
}

/* ===========================================================================
 * 16. specification — Spécification d'histogramme (chap. 2)
 *     Pour chaque niveau k : out(k) = plus petit j tel que C_ref(j) >= C_in(k)
 *     Traitement par canal.
 * ========================================================================= */
static int a_specification(const Image *in, const Params *p, Sorties *s)
{
    Image *ref = par_image(p, "ref");
    if (!ref) return 1; /* par_image affiche déjà l'erreur */

    if (ref->c != in->c) {
        img_free(ref);
        erreur("les deux images doivent avoir le même nombre de canaux");
        return 1;
    }

    Image *r = img_copy(in);
    if (!r) { img_free(ref); erreur("mémoire insuffisante"); return 1; }

    for (int c = 0; c < in->c; c++) {
        long h_in[256],  h_ref[256];
        histogramme(in,  c, h_in);
        histogramme(ref, c, h_ref);

        long nbp_in  = (long)in->w  * in->h;
        long nbp_ref = (long)ref->w * ref->h;

        /* Histogrammes cumulés normalisés */
        double C_in[256], C_ref[256];
        C_in[0]  = (double)h_in[0]  / nbp_in;
        C_ref[0] = (double)h_ref[0] / nbp_ref;
        for (int k = 1; k < 256; k++) {
            C_in[k]  = C_in[k-1]  + (double)h_in[k]  / nbp_in;
            C_ref[k] = C_ref[k-1] + (double)h_ref[k] / nbp_ref;
        }

        /* LUT : pour chaque k, trouver le plus petit j tel que C_ref(j) >= C_in(k) */
        unsigned char lut[256];
        for (int k = 0; k < 256; k++) {
            int j = 0;
            while (j < 255 && C_ref[j] < C_in[k]) j++;
            lut[k] = (unsigned char)j;
        }

        /* Appliquer la LUT au canal c */
        for (int y = 0; y < in->h; y++)
            for (int x = 0; x < in->w; x++)
                PIX(r, x, y, c) = lut[PIX(in, x, y, c)];
    }

    /* Histogramme du résultat (canal 0 / gris) */
    Image *src_res = (r->c == 1) ? img_copy(r) : img_gris(r);
    long h_res[256];
    histogramme(src_res, 0, h_res);
    Image *img_hres = histogramme_image(h_res, 200);
    img_free(src_res);
    img_free(ref);

    if (!img_hres) { img_free(r); erreur("mémoire insuffisante"); return 1; }

    sortie_ajouter(s, "resultat",    r);
    sortie_ajouter(s, "histogramme", img_hres);
    return 0;
}

/* ===========================================================================
 * 17. lut — Transformation par LUT personnalisée (chap. 2)
 *     Lit 256 entiers séparés par des virgules.
 *     Table vide → courbe en S : 255/(1+exp(-(v-128)/25))
 * ========================================================================= */
static int a_lut(const Image *in, const Params *p, Sorties *s)
{
    const char *table_str = par_str(p, "table", "");
    unsigned char lut[256];

    if (!table_str || !*table_str) {
        /* Courbe en S par défaut */
        for (int v = 0; v < 256; v++)
            lut[v] = clamp8(255.0 / (1.0 + exp(-(v - 128.0) / 25.0)));
        printf("  Table vide : courbe en S appliquée.\n");
    } else {
        /* Copier pour éviter de modifier la chaîne constante */
        char buf[256 * 5];
        snprintf(buf, sizeof buf, "%s", table_str);

        int n = 0;
        char *tok = strtok(buf, ",");
        while (tok && n < 256) {
            lut[n++] = (unsigned char)clampi(atoi(tok), 0, 255);
            tok = strtok(NULL, ",");
        }
        if (n != 256) {
            erreur("la table doit contenir exactement 256 valeurs (reçu : %d)", n);
            return 1;
        }
    }

    Image *r = appliquer_lut(in, lut);
    if (!r) return 1;
    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ===========================================================================
 * 18. etirement_auto — Étirement robuste par percentiles (chap. 2)
 *     Cherche vlo et vhi aux percentiles bas% et haut% du cumulé,
 *     puis étire [vlo, vhi] -> [0, 255].
 * ========================================================================= */
static int a_etirement_auto(const Image *in, const Params *p, Sorties *s)
{
    double bas  = par_float(p, "bas",  1.0);
    double haut = par_float(p, "haut", 99.0);

    if (bas < 0.0 || haut > 100.0 || bas >= haut) {
        erreur("bas et haut doivent respecter 0 <= bas < haut <= 100");
        return 1;
    }

    Image *r = img_copy(in);
    if (!r) { erreur("mémoire insuffisante"); return 1; }

    for (int c = 0; c < in->c; c++) {
        long h[256];
        histogramme(in, c, h);
        long nbp = (long)in->w * in->h;

        /* Histogramme cumulé */
        long cum[256];
        cum[0] = h[0];
        for (int k = 1; k < 256; k++) cum[k] = cum[k-1] + h[k];

        /* vlo : premier niveau où le cumulé dépasse bas% */
        long seuil_lo = (long)ceil(bas  / 100.0 * nbp);
        long seuil_hi = (long)floor(haut / 100.0 * nbp);

        int vlo = 0, vhi = 255;
        for (int k = 0;   k < 256; k++) { if (cum[k] >= seuil_lo) { vlo = k; break; } }
        for (int k = 255; k >= 0;  k--) { if (cum[k] <= seuil_hi) { vhi = k; break; } }

        printf("  Canal %d : vlo=%d  vhi=%d\n", c, vlo, vhi);

        if (vlo >= vhi) continue;

        double scale = 255.0 / (vhi - vlo);
        for (int y = 0; y < in->h; y++)
            for (int x = 0; x < in->w; x++)
                PIX(r, x, y, c) = clamp8((PIX(in, x, y, c) - vlo) * scale);
    }

    sortie_ajouter(s, "resultat", r);
    return 0;
}

/* ------------------------------------------------------------- registre ---- */
static const Algo ALGOS[] = {
    {"info", "Informations sur l'image", 1,
     "",
     "Dimensions, canaux, min/max, taille mémoire.", a_info},
    {"histogramme", "Histogramme (nombre de pixels par niveau)", 2,
     "canal:enum(gris/r/v/b):gris:Canal",
     "H(k) = nombre de pixels de niveau k, + histogramme cumulé.", a_histogramme},
    {"stats", "Statistiques (luminance, contraste, médiane)", 2,
     "canal:enum(gris/r/v/b):gris:Canal",
     "Moyenne, écart-type, min, max, dynamique, médiane.", a_stats},
    {"gris", "Conversion couleur -> niveaux de gris", 2,
     "",
     "Y = 0.299 R + 0.587 G + 0.114 B.", a_gris},
    {"canal", "Extraction d'un canal R, V ou B", 2,
     "canal:enum(r/v/b):r:Canal",
     "Garde une seule composante couleur.", a_canal},
    {"quantification", "Quantification (réduction des niveaux)", 1,
     "bits:int:4:Nombre de bits (1 à 8)",
     "Ramène l'image à 2^bits niveaux de gris.", a_quantifier},
    {"sous_echantillonnage", "Sous-échantillonnage (échantillonnage spatial)", 1,
     "facteur:int:2:Facteur (garde 1 pixel sur f)",
     "Réduit la résolution spatiale.", a_sous_echantillonner},
    {"luminosite", "Modification de la luminosité", 2,
     "decalage:int:50:Valeur ajoutée (-255 à 255)",
     "out = in + d (décale l'histogramme).", a_luminosite},
    {"negatif", "Négatif (inversion)", 2,
     "",
     "out = 255 - in.", a_negatif},
    {"etirement", "Étirement linéaire de l'histogramme", 2,
     "",
     "[min, max] -> [0, 255].", a_etirement},
    {"saturation", "Transformation linéaire avec saturation", 2,
     "smin:int:50:Smin|smax:int:200:Smax",
     "< Smin -> 0, > Smax -> 255, linéaire entre les deux.", a_saturation},
    {"morceaux", "Transformation linéaire par morceaux", 2,
     "p1x:int:64:Point 1 x|p1y:int:32:Point 1 y|p2x:int:192:Point 2 x|p2y:int:224:Point 2 y",
     "Courbe passant par (0,0), P1, P2, (255,255).", a_morceaux},
    {"gamma", "Correction gamma", 2,
     "gamma:float:0.5:Gamma (<1 éclaircit, >1 assombrit)",
     "out = 255 (in/255)^gamma.", a_gamma},
    {"egalisation", "Égalisation d'histogramme globale", 2,
     "",
     "Histogramme -> normalisation -> cumul -> transformation.", a_egalisation},
    {"egalisation_locale", "Égalisation d'histogramme locale", 2,
     "fenetre:int:7:Taille de la fenêtre (impaire)",
     "Égalisation dans une fenêtre glissante.", a_egalisation_locale},
    {"specification", "Spécification d'histogramme", 2,
     "ref:image::Image de référence",
     "Donne à l'image l'histogramme de l'image de référence.", a_specification},
    {"lut", "Transformation par LUT personnalisée", 2,
     "table:texte::256 valeurs séparées par des virgules (vide = exemple)",
     "Applique une table de correspondance.", a_lut},
    {"etirement_auto", "Étirement robuste par percentiles", 2,
     "bas:float:1:Percentile bas (%)|haut:float:99:Percentile haut (%)",
     "Ignore les pixels extrêmes puis étire.", a_etirement_auto},
    {NULL, NULL, 0, NULL, NULL, NULL}   /* fin de liste : NE PAS SUPPRIMER */
};

const Lot LOT1 = {1, "Histogramme et transformations ponctuelles", ALGOS, NB_ELEM(ALGOS) - 1};
