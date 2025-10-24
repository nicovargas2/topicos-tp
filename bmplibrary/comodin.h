#ifndef COMODIN_H_INCLUDED
#define COMODIN_H_INCLUDED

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

int comodin(char* fileName);

#endif // COMODIN_H_INCLUDED
