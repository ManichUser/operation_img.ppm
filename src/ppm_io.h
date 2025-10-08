#ifndef PPM_IO_H
#define PPM_IO_H

#include "ppm_structure.h"
#include <stdio.h>

// Déclaration de la fonction utilitaire (clamp) et des fonctions de gestion mémoire

int clamp_int(int v, int lo, int hi);
void free_image(ImagePPM *img);

// Déclaration des fonctions de lecture/écriture
ImagePPM *read_p3(const char *filename);
int write_p3(const char *filename, const ImagePPM *img);

#endif 