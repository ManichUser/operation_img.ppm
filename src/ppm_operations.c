// src/ppm_operations.c
#include "ppm_operations.h"
#include "ppm_io.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// Utilitaire de comparaison pour qsort dans op_fil (filtre médian)
static int cmp_int(const void *a, const void *b) {
    int ia = *(const int*)a;
    int ib = *(const int*)b;
    return (ia > ib) - (ia < ib);
}

// Opération GRIS : Niveaux de gris basés sur la moyenne simple 
void op_gris(ImagePPM *img) {
    int total = img->largeur * img->hauteur;
    for (int i = 0; i < total; ++i) {
        unsigned char r = img->pixels[i].r;
        unsigned char g = img->pixels[i].g;
        unsigned char b = img->pixels[i].b;
        // Calcul de la moyenne simple : (R + G + B) / 3
        int gray = (r + g + b) / 3;
        img->pixels[i].r = img->pixels[i].g = img->pixels[i].b = (unsigned char)gray;
    }
}

// Opération NEG : Négatif (255 - valeur)
void op_neg(ImagePPM *img) {
    int total = img->largeur * img->hauteur;
    for (int i = 0; i < total; ++i) {
        img->pixels[i].r = 255 - img->pixels[i].r;
        img->pixels[i].g = 255 - img->pixels[i].g;
        img->pixels[i].b = 255 - img->pixels[i].b;
    }
}

// Opération DOM : Foncer/Éclaircir la couleur dominante
void op_dom(ImagePPM *img, char channel, int val) {
    int total = img->largeur * img->hauteur;
    for (int i = 0; i < total; ++i) {
        int r = img->pixels[i].r;
        int g = img->pixels[i].g;
        int b = img->pixels[i].b;
        int dominant = 0;

        // Détermination de la dominante (stricte)
        if (channel == 'R') dominant = (r > g && r > b);
        else if (channel == 'G') dominant = (g > r && g > b);
        else if (channel == 'B') dominant = (b > r && b > g);
        
        if (dominant) {
            // Si val < 0 : éclaircir (ajouter abs(val)); sinon : foncer (soustraire val)
            int delta = (val < 0) ? (-val) : (-val); 
            
            int nr = clamp_int(r + delta, 0, 255);
            int ng = clamp_int(g + delta, 0, 255);
            int nb = clamp_int(b + delta, 0, 255);
            
            img->pixels[i].r = (unsigned char)nr;
            img->pixels[i].g = (unsigned char)ng;
            img->pixels[i].b = (unsigned char)nb;
        }
    }
}

// Opération CUT : Découpage (crop)
// Retourne une NOUVELLE image découpée.
ImagePPM *op_cut(const ImagePPM *src_img, int l1, int l2, int c1, int c2) {
    int H = src_img->hauteur, W = src_img->largeur;
    
    // Validation des paramètres (non stricte ici, mais à vérifier dans main)
    if (!(1 <= l1 && l1 <= l2 && l2 <= H && 1 <= c1 && c1 <= c2 && c2 <= W)) {
        return NULL; // Erreur de paramètre
    }
    
    int newh = l2 - l1 + 1;
    int neww = c2 - c1 + 1;
    
    ImagePPM *out = malloc(sizeof(ImagePPM));
    if (!out) return NULL;
    
    out->largeur = neww; out->hauteur = newh; out->max_valeur = 255;
    out->pixels = malloc((size_t)neww * newh * sizeof(Pixel));
    if (!out->pixels) { free(out); return NULL; }
    
    // Copie des pixels de la zone source vers la nouvelle image
    for (int y = 0; y < newh; ++y) {
        for (int x = 0; x < neww; ++x) {
            int src_y = (l1 - 1) + y;
            int src_x = (c1 - 1) + x;
            // index source: src_y * W + src_x
            // index destination: y * neww + x
            out->pixels[y * neww + x] = src_img->pixels[src_y * W + src_x];
        }
    }
    return out;
}

// Opération FIL : Filtre Médian 3x3
// Retourne une NOUVELLE image filtrée.
ImagePPM *op_fil(const ImagePPM *src_img) {
    int W = src_img->largeur, H = src_img->hauteur;
    
    ImagePPM *out = malloc(sizeof(ImagePPM));
    if (!out) return NULL;
    out->largeur = W; out->hauteur = H; out->max_valeur = 255;
    out->pixels = malloc((size_t)W * H * sizeof(Pixel));
    if (!out->pixels) { free(out); return NULL; }
    
    // Tampons pour collecter les 9 valeurs R, G, B des voisins
    int arrR[9], arrG[9], arrB[9];
    
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            int cnt = 0;
            // Itération sur la fenêtre 3x3 (-1 à 1 en dy et dx)
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    int yy = y + dy;
                    int xx = x + dx;
                    // Vérification des bords de l'image
                    if (yy >= 0 && yy < H && xx >= 0 && xx < W) {
                        Pixel p = src_img->pixels[yy * W + xx];
                        arrR[cnt] = p.r;
                        arrG[cnt] = p.g;
                        arrB[cnt] = p.b;
                        cnt++; // Nombre de voisins (entre 4 et 9)
                    }
                }
            }
            // Tri des valeurs collectées pour trouver la médiane
            qsort(arrR, cnt, sizeof(int), cmp_int);
            qsort(arrG, cnt, sizeof(int), cmp_int);
            qsort(arrB, cnt, sizeof(int), cmp_int);
            
            // L'indice de la médiane est cnt/2
            int med_idx = cnt / 2; 
            
            // Application des médianes au pixel de sortie
            Pixel np;
            np.r = (unsigned char)arrR[med_idx];
            np.g = (unsigned char)arrG[med_idx];
            np.b = (unsigned char)arrB[med_idx];
            
            out->pixels[y * W + x] = np;
        }
    }
    return out;
}