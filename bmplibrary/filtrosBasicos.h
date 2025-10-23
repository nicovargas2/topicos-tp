#ifndef FILTROSBASICOS_H_INCLUDED
#define FILTROSBASICOS_H_INCLUDED

#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "bmp.h"

#define EXITO 0
#define ERROR_DE_ARGUMENTOS 1
#define ERROR_DE_ARCHIVO 2
#define ERROR_DE_MEMORIA 3
#define FORMATO_BMP_INVALIDO 4


int negativo(char * fileName);
int escala_de_grises(char * fileName);
int espejar_horizontal(char * fileName);
int espejar_vertical(char * fileName);


#endif // FILTROSBASICOS_H_INCLUDED
