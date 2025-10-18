#ifndef FILTROSCONPARAM_H_INCLUDED
#define FILTROSCONPARAM_H_INCLUDED

#include "bmp.h"

void aumentar_contraste(BMP *img, float factor);
void reducir_contraste(BMP *img, float factor);
void tonalidad_azul(BMP *img, float factor);
void tonalidad_verde(BMP *img, float factor);
void tonalidad_roja(BMP *img, float factor);
void recortar(BMP *img, float factor);
void achicar(BMP *img, float factor);

#endif // FILTROSCONPARAM_H_INCLUDED
