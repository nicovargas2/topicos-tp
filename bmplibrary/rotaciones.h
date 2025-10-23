#ifndef ROTACIONES_H_INCLUDED
#define ROTACIONES_H_INCLUDED

#include <stdlib.h>
#include <string.h>
#include "bmp.h"

#define EXITO 0
#define ERROR_DE_ARGUMENTOS 1
#define ERROR_DE_ARCHIVO 2
#define ERROR_DE_MEMORIA 3
#define FORMATO_BMP_INVALIDO 4

int rotar_derecha(char *fileName);
int rotar_izquierda(char *fileName);

#endif // ROTACIONES_H_INCLUDED
