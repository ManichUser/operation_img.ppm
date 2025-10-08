#include "ppm_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024


// Utilitaire: Limite une valeur entre lo et hi
int clamp_int(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

// Utilitaire: Libère la mémoire allouée à l'image
void free_image(ImagePPM *img) {
    if (!img) return;
    free(img->pixels);
    free(img);
}

// Utilitaire: Ignore les commentaires (#) et espaces blancs, lit le jeton suivant
static int next_token(FILE *f, char *buf, size_t bufsz) {
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (isspace(c)) continue;
        if (c == '#') {
            while ((c = fgetc(f)) != EOF && c != '\n');
            continue;
        }
        ungetc(c, f);
        break;
    }
    if (c == EOF) return 0;
    size_t i = 0;
    while ((c = fgetc(f)) != EOF && !isspace(c)) {
        if (i + 1 < bufsz) 
            buf[i++] = (char)c;
    }
    buf[i] = '\0';
    return 1;
}

// Lit un fichier P3 PPM. Retourne Image* allouée ou NULL en cas d'erreur.
ImagePPM *read_p3(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Erreur: impossible d'ouvrir '%s'\n", filename);
        return NULL;
    }
    char token[MAX_LINE];
    // Lecture de l'en-tête (P3, width, height, maxval)
    if (!next_token(f, token, sizeof(token)) || strcmp(token, "P3") != 0) {
        fprintf(stderr, "Erreur: format non supporte (attendu P3) dans %s\n", filename);

        fclose(f); return NULL;
    }

    if (!next_token(f, token, sizeof(token))) { fclose(f); return NULL; }
    int width = atoi(token);
    if (!next_token(f, token, sizeof(token))) { fclose(f); return NULL; }
    int height = atoi(token);
    if (!next_token(f, token, sizeof(token))) { fclose(f); return NULL; }
    int maxval = atoi(token);
    
    if (width <= 0 || height <= 0 || maxval <= 0 || maxval > 65535) {
        fprintf(stderr, "Erreur: en-tete invalide dans %s\n", filename);
        fclose(f); return NULL;
    }
    
    ImagePPM *img = malloc(sizeof(ImagePPM));
    if (!img) { fclose(f); return NULL; }
    img->largeur = width; img->hauteur = height; img->max_valeur = maxval;
    img->pixels = malloc((size_t)width * height * sizeof(Pixel));
    if (!img->pixels) { free(img); fclose(f); return NULL; }

    // Lecture des valeurs de pixels (r g b) en ASCII
    int total = width * height;
    for (int i = 0; i < total; ++i) {
        char tok[64];
        int r,g,b;
        if (!next_token(f, tok, sizeof(tok))) { fprintf(stderr, "Erreur: pixel R manquant\n"); free_image(img); fclose(f); return NULL; }
        r = atoi(tok);
        if (!next_token(f, tok, sizeof(tok))) { fprintf(stderr, "Erreur: pixel G manquant\n"); free_image(img); fclose(f); return NULL; }
        g = atoi(tok);
        if (!next_token(f, tok, sizeof(tok))) { fprintf(stderr, "Erreur: pixel B manquant\n"); free_image(img); fclose(f); return NULL; }
        b = atoi(tok);
        
        // Mise à l'échelle à 0..255 si maxval != 255
        if (maxval != 255) {
            img->pixels[i].r = (unsigned char) clamp_int((r * 255) / maxval, 0, 255);
            img->pixels[i].g = (unsigned char) clamp_int((g * 255) / maxval, 0, 255);
            img->pixels[i].b = (unsigned char) clamp_int((b * 255) / maxval, 0, 255);
        } else {
            img->pixels[i].r = (unsigned char) clamp_int(r, 0, 255);
            img->pixels[i].g = (unsigned char) clamp_int(g, 0, 255);
            img->pixels[i].b = (unsigned char) clamp_int(b, 0, 255);
        }
    }
    fclose(f);
    return img;
}

// Écrit le contenu de Image dans un fichier P3 (ASCII) avec maxval = 255.
int write_p3(const char *filename, const ImagePPM *img) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "Erreur: impossible d'ecrire '%s'\n", filename);
        return 0;
    }
    // Écriture de l'en-tête P3, largeur, hauteur, et 255 (valeur maximale)
    fprintf(f, "P3\n# created by ppmviewer\n%d %d\n255\n", img->largeur, img->hauteur);
    int total = img->largeur * img->hauteur;
    // Écriture des valeurs RGB de chaque pixel
    for (int i = 0; i < total; ++i) {
        fprintf(f, "%d %d %d\n", img->pixels[i].r, img->pixels[i].g, img->pixels[i].b);
    }
    fclose(f);
    return 1;
}