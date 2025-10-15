#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "procesar.h"
// #include "utilidades.h"
// #include "bmp.h"

// array con los filtros posibles
const char *filtros[] = {
    "--negativo",
    "--escala-de-grises",
    "--espejar-horizontal",
    "--espejar-vertical",
    "--aumentar-contraste",
    "--reducir-contraste",
    "--tonalidad-azul",
    "--tonalidad-verde",
    "--tonalidad-roja",
    "--recortar",
    "--achicar",
    "--rotar-derecha",
    "--rotar-izquierda",
    "--concatenar-horizontal",
    "--concatenar-vertical",
    "--comodin",
    "--info",
    "--validar",
    "--verbose",
    "--help"};

const int NUM_FILTROS = sizeof(filtros) / sizeof(filtros[0]);

// Estructura para almacenar filtros con sus parametros
typedef struct
{
    char *filtro;
    char *parametro;
} FiltroConParametro;

// Función para extraer filtro y parametro de un argumento
FiltroConParametro extraer_filtro_parametro(char *argumento)
{
    FiltroConParametro resultado;
    char *igual = strchr(argumento, '=');

    if (igual != NULL)
    {
        // Hay un parametro
        int longitud_filtro = igual - argumento;
        resultado.filtro = malloc(longitud_filtro + 1);
        strncpy(resultado.filtro, argumento, longitud_filtro);
        resultado.filtro[longitud_filtro] = '\0';

        // El parametro es lo que esta después del '='
        resultado.parametro = malloc(strlen(igual + 1) + 1);
        strcpy(resultado.parametro, igual + 1);
    }
    else
    {
        // No hay parametro
        resultado.filtro = malloc(strlen(argumento) + 1);
        strcpy(resultado.filtro, argumento);
        resultado.parametro = NULL;
    }

    return resultado;
}

int procesar_imagen(int argc, char *argv[])
{
    // Arrays para clasificar los argumentos
    FiltroConParametro filtros_a_aplicar[argc]; // Array para filtros validos con parametros
    char *filtros_no_validos[argc];             // Array para filtros invalidos
    int count_validos = 0;                      // Contador de filtros validos
    int count_no_validos = 0;                   // Contador de filtros invalidos

    printf("Analizando argumentos del programa...\n\n");

    // Analizar cada argumento (empezamos desde 1 para saltar el nombre del programa)
    for (int i = 1; i < argc; i++)
    {
        int es_valido = 0; // Flag para verificar si el argumento es valido

        // Extraer filtro y parametro del argumento
        FiltroConParametro filtro_parseado = extraer_filtro_parametro(argv[i]);

        // Comparar solo la parte del filtro con cada filtro valido
        for (int j = 0; j < NUM_FILTROS; j++)
        {
            if (strcmp(filtro_parseado.filtro, filtros[j]) == 0)
            {
                // El filtro es valido
                filtros_a_aplicar[count_validos] = filtro_parseado;
                count_validos++;
                es_valido = 1;
                break; // Salir del bucle interno
            }
        }

        // Si no es valido, agregarlo al array de filtros no validos y liberar memoria
        if (!es_valido)
        {
            filtros_no_validos[count_no_validos] = argv[i];
            count_no_validos++;
            // Liberar memoria del filtro parseado que no se usa
            free(filtro_parseado.filtro);
            if (filtro_parseado.parametro)
            {
                free(filtro_parseado.parametro);
            }
        }
    }

    // Mostrar resultados
    printf("=== RESULTADO DEL ANALISIS ===\n\n");

    // Mostrar filtros validos
    printf("Filtros validos a aplicar (%d):\n", count_validos);
    if (count_validos > 0)
    {
        for (int i = 0; i < count_validos; i++)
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

    // Mostrar filtros no validos
    printf("Filtros no validos (%d):\n", count_no_validos);
    if (count_no_validos > 0)
    {
        for (int i = 0; i < count_no_validos; i++)
        {
            printf("%d) %s\n", i + 1, filtros_no_validos[i]);
        }
    }
    else
    {
        printf("(ninguno)\n");
    }

    printf("\n");

    // Liberar memoria de los filtros validos
    for (int i = 0; i < count_validos; i++)
    {
        free(filtros_a_aplicar[i].filtro);
        if (filtros_a_aplicar[i].parametro)
        {
            free(filtros_a_aplicar[i].parametro);
        }
    }

    return EXITO;
}
