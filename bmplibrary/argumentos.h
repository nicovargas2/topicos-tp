#ifndef ARGUMENTOS_H_INCLUDED
#define ARGUMENTOS_H_INCLUDED
#include "tdaFiltro.h"

// Declaraciones extern para los arrays de filtros
extern const char *filtros_sin_param[];
extern const char *filtros_con_param[];

int clasificar_argumentos(int argc, char *argv[],
                           Filtro filtros_a_aplicar[],
                           int *cont_filtros_validos,
                           char *filtros_no_validos[],
                           int *cont_filtros_no_validos,
                           char *archivos_bmp[],
                           int *cont_archivos_bmp,
                           const int NUM_FILTROS_SIN_PARAM,
                           const int NUM_FILTROS_CON_PARAM);

#endif // ARGUMENTOS_H_INCLUDED
