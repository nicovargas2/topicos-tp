#include <stdlib.h>
#include <string.h>
#include "argumentos.h"
#include "procesar.h"
#include <stdio.h>
#include <stdbool.h>
// Función para verificar si un archivo es BMP
int es_archivo_bmp(const char *nombre)
{
    if (nombre == NULL)
        return 0;

    size_t longitud = strlen(nombre);
    if (longitud < LONG_MIN_NOMBRE_BMP)
        return 0;

    // Verificar que termine con ".bmp" (case insensitive)
    const char *extension = nombre + longitud - 4;
    return (strcmp(extension, ".bmp") == 0 || strcmp(extension, ".BMP") == 0);
}

// Función para verificar si un filtro ya está en el array de filtros válidos
int filtro_ya_existe(Filtro *filtros_a_aplicar, int count_filtros_validos, const char *filtro_nombre)
{
    for (int i = 0; i < count_filtros_validos; i++)
    {
        if (strcmp(filtros_a_aplicar[i].filtro, filtro_nombre) == 0)
        {
            return 1; // El filtro ya existe
        }
    }
    return 0; // El filtro no existe
}

bool es_numero_valido(const char *str)
{
    if (str == NULL || strlen(str) == 0)
        return false;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] < '0' || str[i] > '9') // ASCII 48-57
            return false;
    }

    return true;
}

// Función para validar parámetros según el tipo de filtro
bool validar_parametro(const char *filtro, const char *parametro)
{
    if (parametro == NULL || strlen(parametro) == 0)
        return false; // Parámetro vacío o nulo

    if (!es_numero_valido(parametro))
    {
        return false;
    }

    int valor = atoi(parametro);

    // Validar filtro achicar (rango 1-100, no puede ser 0)
    if (strcmp(filtro, "--achicar") == 0 ||
        strcmp(filtro, "--recortar") == 0)
    {
        return (valor >= 1 && valor <= 100);
    }

    // Entonces es un filtro de contraste o tonalidad (rango 0-100)
    return (valor >= 0 && valor <= 100);
}

// Función para extraer filtro y parámetro de un argumento
int extraer_filtro_parametro(char *argumento, Filtro *resultado)
{
    char *igual = strchr(argumento, '=');

    if (igual != NULL)
    {
        // Hay un parametro
        int longitud_filtro = igual - argumento;
        resultado->filtro = malloc(longitud_filtro + 1);
        if (resultado->filtro == NULL)
        {
            printf("ERROR: Memoria insuficiente al procesar filtro '%s'.\n", argumento);
            return ERROR_DE_MEMORIA;
        }

        strncpy(resultado->filtro, argumento, longitud_filtro);
        resultado->filtro[longitud_filtro] = '\0';

        // El parámetro es lo que esta después del '='
        resultado->parametro = malloc(strlen(igual + 1) + 1);
        if (resultado->parametro == NULL)
        {
            printf("Error de memoria al almacenar parámetro.\n");
            return ERROR_DE_MEMORIA;
        }

        strcpy(resultado->parametro, igual + 1);
    }
    else
    {
        // No hay parametro
        resultado->filtro = malloc(strlen(argumento) + 1);
        if (resultado->filtro == NULL)
        {
            printf("ERROR: Memoria insuficiente al procesar filtro '%s'.\n", argumento);
            return ERROR_DE_MEMORIA;
        }
        strcpy(resultado->filtro, argumento);
        resultado->parametro = NULL;
    }

    return EXITO;
}

int clasificar_argumentos(int argc, char *argv[],
                          Filtro filtros_a_aplicar[],
                          int *cont_filtros_validos,
                          char *filtros_no_validos[],
                          int *cont_filtros_no_validos,
                          char *archivos_bmp[],
                          int *cont_archivos_bmp,
                          const int NUM_FILTROS_SIN_PARAM,
                          const int NUM_FILTROS_CON_PARAM)
{
    // printf("Analizando argumentos del programa...\n\n");

    // Analizar cada argumento (empezamos desde 1 para saltar el nombre del programa)
    for (int i = 1; i < argc; i++)
    {
        int es_valido = 0; // Flag para verificar si el argumento es valido

        // Verificar primero si es un archivo BMP
        if (es_archivo_bmp(argv[i]))
        {
            if (*cont_archivos_bmp < MAX_ARCHIVOS_BMP)
            {
                // Almacenar archivo BMP (máximo 2)
                archivos_bmp[*cont_archivos_bmp] = malloc(strlen(argv[i]) + 1);
                if (archivos_bmp[*cont_archivos_bmp] == NULL)
                {
                    printf("Error de memoria al almacenar archivo BMP.\n");
                    return ERROR_DE_MEMORIA;
                }
                strcpy(archivos_bmp[*cont_archivos_bmp], argv[i]);
                (*cont_archivos_bmp)++;
                es_valido = 1; // Marcamos como válido
            }
            else
            {
                // Ya tenemos 2 archivos BMP, descartar este
                filtros_no_validos[*cont_filtros_no_validos] = argv[i];
                (*cont_filtros_no_validos)++;
                es_valido = 1; // No es un filtro inválido, solo un archivo descartado
            }
            continue; // Pasar al siguiente argumento
        }
        // Si no es archivo BMP, procesar como filtro

        // Extraer filtro y parámetro del argumento
        Filtro filtro_parseado;
        if (extraer_filtro_parametro(argv[i], &filtro_parseado) != EXITO)
        {
            printf("Error al extraer filtro y parámetro.\n");
            return ERROR_DE_MEMORIA;
        }

        // Comparar solo la parte del filtro con cada filtro valido
        for (int j = 0; j < NUM_FILTROS_SIN_PARAM; j++)
        {
            if (strcmp(filtro_parseado.filtro, filtros_sin_param[j]) == 0)
            {
                if (filtro_parseado.parametro != NULL)
                {
                    // Filtro sin parámetro no debe tener parametro
                    es_valido = 0;
                    break; // Salir del bucle interno
                }

                // Verificar si el filtro ya existe antes de agregarlo
                if (!filtro_ya_existe(filtros_a_aplicar, *cont_filtros_validos, filtro_parseado.filtro))
                {
                    // El filtro es válido y no está duplicado
                    filtros_a_aplicar[*cont_filtros_validos] = filtro_parseado;
                    (*cont_filtros_validos)++;
                    es_valido = 1;
                }
                else
                {
                    // El filtro ya existe, liberamos memoria y marcamos como procesado
                    free(filtro_parseado.filtro);
                    if (filtro_parseado.parametro)
                    {
                        free(filtro_parseado.parametro);
                    }
                    es_valido = 1; // Lo marcamos como válido para que no aparezca en "no válidos"
                }
                break; // Salir del bucle interno
            }
        }

        // Si no se encontro en los filtros sin parametro, verificar en los con parametro
        if (!es_valido)
        {
            for (int j = 0; j < NUM_FILTROS_CON_PARAM; j++)
            {
                if (strcmp(filtro_parseado.filtro, filtros_con_param[j]) == 0)
                {
                    // Verificar que tenga parámetro válido
                    if (validar_parametro(filtro_parseado.filtro, filtro_parseado.parametro))
                    {
                        // Verificar si el filtro ya existe antes de agregarlo
                        if (!filtro_ya_existe(filtros_a_aplicar, *cont_filtros_validos, filtro_parseado.filtro))
                        {
                            // El filtro es válido y no está duplicado
                            filtros_a_aplicar[*cont_filtros_validos] = filtro_parseado;
                            (*cont_filtros_validos)++;
                            es_valido = 1;
                        }
                        else
                        {
                            // El filtro ya existe, liberamos memoria y marcamos como procesado
                            free(filtro_parseado.filtro);
                            if (filtro_parseado.parametro)
                            {
                                free(filtro_parseado.parametro);
                            }
                            es_valido = 1; // Lo marcamos como válido para que no aparezca en "no válidos"
                        }
                    }
                    else
                    {
                        // No tiene parámetro válido, no es valido
                        printf("\n* * * ERROR: Parámetro inválido para el filtro '%s'. * * * \n \n", filtro_parseado.filtro);
                        es_valido = 0;
                    }
                    break; // Salir del bucle interno
                }
            }
        }

        // Si no es valido, agregarlo al array de filtros no validos y liberar memoria
        if (!es_valido)
        {
            filtros_no_validos[*cont_filtros_no_validos] = argv[i];
            (*cont_filtros_no_validos)++;
            // Liberar memoria del filtro parseado que no se usa
            free(filtro_parseado.filtro);
            if (filtro_parseado.parametro)
            {
                free(filtro_parseado.parametro);
            }
        }
    }

    return EXITO;
}
