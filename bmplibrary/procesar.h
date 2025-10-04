#ifndef PROCESAR_H_INCLUDED
#define PROCESAR_H_INCLUDED

#define EXITO 0
#define ERROR_DE_ARGUMENTOS 1
#define ERROR_DE_ARCHIVO 2
#define ERROR_DE_MEMORIA 3
#define FORMATO_BMP_INVALIDO 4

#include <string.h>
#include <stdio.h>
#include <stdint.h>

int procesar_imagen(int argc, char *argv[]);
void selector_filtro(const char *filtro, BMP *imagen);

#endif // PROCESAR_H_INCLUDED
