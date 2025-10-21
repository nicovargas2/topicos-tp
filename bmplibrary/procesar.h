#ifndef PROCESAR_H_INCLUDED
#define PROCESAR_H_INCLUDED

#define EXITO 0
#define ERROR_DE_ARGUMENTOS 1
#define ERROR_DE_ARCHIVO 2
#define ERROR_DE_MEMORIA 3
#define FORMATO_BMP_INVALIDO 4
#define ERROR_SIN_ARCHIVOS_BMP 5
#define ERROR_INTERNO 6

#define MAX_ARCHIVOS_BMP 2
// Mínimo: "a.bmp" = 5 caracteres
#define LONG_MIN_NOMBRE_BMP 5

#include <string.h>
#include <stdio.h>
#include <stdint.h>

int procesar_imagen(int argc, char *argv[]);


#endif // PROCESAR_H_INCLUDED
