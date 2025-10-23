#ifndef FILTROSCONPARAM_H_INCLUDED
#define FILTROSCONPARAM_H_INCLUDED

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

int aumentar_contraste(char *fileName, int factor);
int reducir_contraste(char *fileName, int factor);
int tonalidad_azul(char *fileName, int factor);
int tonalidad_verde(char *fileName, int factor);
int tonalidad_roja(char *fileName, int factor);
int recortar(char *fileName, int factor);
int achicar(char *fileName, int factor);

#endif // FILTROSCONPARAM_H_INCLUDED
