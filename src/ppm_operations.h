#ifndef PPM_OPERATIONS_H
#define PPM_OPERATIONS_H

#include "ppm_structure.h"

// Prototypes des fonctions d'opérations
void op_gris(ImagePPM *img);
void op_neg(ImagePPM *img);
void op_dom(ImagePPM *img, char channel, int val);
ImagePPM *op_cut(const ImagePPM *src_img, int l1, int l2, int c1, int c2);
ImagePPM *op_fil(const ImagePPM *src_img);

#endif 