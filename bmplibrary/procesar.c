#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "procesar.h"
#include "argumentos.h"
// #include "utilidades.h"
// #include "bmp.h"

void mostrar_filtros_validos(Filtro *filtros_a_aplicar, int cont_filtros_validos);
void mostrar_filtros_no_validos(char *filtros_no_validos[], int cont_filtros_no_validos);
void mostrar_archivos_bmp(char *archivos_bmp[], int cont_archivos_bmp);

// array con los filtros existentes, sin parametros
const char *filtros_sin_param[] = {
    "--negativo",              // Fer
    "--escala-de-grises",      // Nico
    "--espejar-horizontal",    // Fer
    "--espejar-vertical",      // Fer
    "--rotar-derecha",         // Nico
    "--rotar-izquierda",       // Nico
    "--concatenar-horizontal", // Fer
    "--concatenar-vertical",   // Fer
    "--comodin",               // Fer-Nico
    "--info",                  // Fer
    "--validar",               // Fer
    "--verbose",               // Nico-Fer
    "--help"                   // Fer
};

// array con los filtros existentes, con parametros
const char *filtros_con_param[] = {
    "--aumentar-contraste", // Fer
    "--reducir-contraste",  // Fer
    "--tonalidad-azul",     // Nico
    "--tonalidad-verde",    // Nico
    "--tonalidad-roja",     // Nico
    "--recortar",           //
    "--achicar"             //??
};

const int NUM_FILTROS_SIN_PARAM = sizeof(filtros_sin_param) / sizeof(filtros_sin_param[0]);
const int NUM_FILTROS_CON_PARAM = sizeof(filtros_con_param) / sizeof(filtros_con_param[0]);

int procesar_imagen(int argc, char *argv[])
{

    // Arrays para clasificar los argumentos
    Filtro filtros_a_aplicar[argc];  // Array para filtros validos con parametros
    char *filtros_no_validos[argc];  // Array para filtros invalidos
    char *archivos_bmp[MAX_ARCHIVOS_BMP];           // Array para máximo 2 archivos BMP
    int cont_filtros_validos = 0;    // Contador de filtros validos
    int cont_filtros_no_validos = 0; // Contador de filtros invalidos
    int cont_archivos_bmp = 0;       // Contador de archivos BMP válidos

    int resultado_clasificar = clasificar_argumentos(argc, argv,
                                                     filtros_a_aplicar,
                                                     &cont_filtros_validos,
                                                     filtros_no_validos,
                                                     &cont_filtros_no_validos,
                                                     archivos_bmp,
                                                     &cont_archivos_bmp,
                                                     NUM_FILTROS_SIN_PARAM,
                                                     NUM_FILTROS_CON_PARAM);

    if (resultado_clasificar != EXITO)
    {
        printf("Error al clasificar argumentos.\n");
        return resultado_clasificar; // Propagar el error
    }

    // Mostrar resultados
    printf("=== RESULTADO DEL ANALISIS ===\n\n");

    mostrar_filtros_validos(filtros_a_aplicar, cont_filtros_validos);

    mostrar_filtros_no_validos(filtros_no_validos, cont_filtros_no_validos);

    mostrar_archivos_bmp(archivos_bmp, cont_archivos_bmp);

    // Liberar memoria de los filtros validos
    for (int i = 0; i < cont_filtros_validos; i++)
    {
        free(filtros_a_aplicar[i].filtro);
        if (filtros_a_aplicar[i].parametro)
        {
            free(filtros_a_aplicar[i].parametro);
        }
    }

    // Liberar memoria de los archivos BMP
    for (int i = 0; i < cont_archivos_bmp; i++)
    {
        free(archivos_bmp[i]);
    }

    return EXITO;
}

void mostrar_filtros_validos(Filtro *filtros_a_aplicar, int cont_filtros_validos)
{
    printf("Filtros validos: %d\n", cont_filtros_validos);
    if (cont_filtros_validos > 0)
    {
        for (int i = 0; i < cont_filtros_validos; i++)
        {
            if (filtros_a_aplicar[i].parametro != NULL)
            {
                printf("%d) %s = %s\n", i + 1, filtros_a_aplicar[i].filtro, filtros_a_aplicar[i].parametro);
            }
            else
            {
                printf("%d) %s\n", i + 1, filtros_a_aplicar[i].filtro);
            }
        }
    }
    else
    {
        printf("(ninguno)\n");
    }

    printf("\n");
}

void mostrar_filtros_no_validos(char *filtros_no_validos[], int cont_filtros_no_validos)
{
    printf("Argumentos o Filtros no validos: %d \n", cont_filtros_no_validos);
    if (cont_filtros_no_validos > 0)
    {
        for (int i = 0; i < cont_filtros_no_validos; i++)
        {
            printf("%d) %s\n", i + 1, filtros_no_validos[i]);
        }
    }
    else
    {
        printf("(ninguno)\n");
    }

    printf("\n");
}

void mostrar_archivos_bmp(char *archivos_bmp[], int cont_archivos_bmp)
{
    printf("Archivos BMP a procesar: %d \n", cont_archivos_bmp);
    if (cont_archivos_bmp > 0)
    {
        for (int i = 0; i < cont_archivos_bmp; i++)
        {
            printf("%d) %s\n", i + 1, archivos_bmp[i]);
        }
    }
    else
    {
        printf("(ninguno)\n");
    }

    printf("\n");
}