#ifndef PPM_STRUCTURE_H
#define PPM_STRUCTURE_H

typedef struct {
    // unsigned char va de 0 à 255, parfait pour les coordonnées RGB 
    unsigned char r; // Rouge
    unsigned char g; // Vert
    unsigned char b; // Bleu
} Pixel;

typedef struct {
    char version[3]; 
    int largeur;     
    int hauteur;     
    int max_valeur;  
    Pixel *pixels;   
} ImagePPM;

#endif