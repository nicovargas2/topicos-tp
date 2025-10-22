#ifndef FILTROSBASICOS_H_INCLUDED
#define FILTROSBASICOS_H_INCLUDED

#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "bmp.h"

#define EXITO 0
#define ERROR_DE_ARGUMENTOS 1
#define ERROR_DE_ARCHIVO 2
#define ERROR_DE_MEMORIA 3
#define FORMATO_BMP_INVALIDO 4


void negativo(BMP *img);
int escala_de_grises(char * fileName);
void espejar_horizontal(BMP *img);
void espejar_vertical(BMP *img);


#endif // FILTROSBASICOS_H_INCLUDED
