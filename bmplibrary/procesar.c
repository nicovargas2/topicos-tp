#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "procesar.h"
#include "argumentos.h"
#include "utilidades.h"
#include "bmp.h"
#include "filtrosBasicos.h"
#include "filtrosConParam.h"
#include "rotaciones.h"
#include "comodin.h"
#include "concatenaciones.h"

void liberar_memoria_filtros(Filtro *filtros_a_aplicar, const int cont_filtros_validos);
void liberar_memoria_archivos_bmp(char *archivos_bmp[], const int cont_archivos_bmp);
void mostrar_filtros_validos(Filtro *filtros_a_aplicar, int cont_filtros_validos);
void mostrar_filtros_no_validos(char *filtros_no_validos[], int cont_filtros_no_validos);
void mostrar_archivos_bmp(char *archivos_bmp[], int cont_archivos_bmp);
int procesar_filtros(Filtro filtros_a_aplicar[], const int cont_filtros_validos, char *archivos_bmp[], const int cont_archivos_bmp);

// array con los filtros existentes, sin parametros
const char *filtros_sin_param[] =
    {
        "--negativo",              // Nico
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
const char *filtros_con_param[] =
    {
        "--aumentar-contraste", // Fer
        "--reducir-contraste",  // Fer
        "--tonalidad-azul",     // Nico
        "--tonalidad-verde",    // Nico
        "--tonalidad-roja",     // Nico
        "--recortar",           //
        "--achicar"             //??
};

// Mapeo de filtros a índices
const char *tabla_filtros_indices[] =
    {
        "--negativo",              // 0
        "--escala-de-grises",      // 1
        "--espejar-horizontal",    // 2
        "--espejar-vertical",      // 3
        "--rotar-derecha",         // 4
        "--rotar-izquierda",       // 5
        "--concatenar-horizontal", // 6
        "--concatenar-vertical",   // 7
        "--comodin",               // 8
        "--info",                  // 9
        "--aumentar-contraste",    // 10
        "--reducir-contraste",     // 11
        "--tonalidad-azul",        // 12
        "--tonalidad-verde",       // 13
        "--tonalidad-roja",        // 14
        "--recortar",              // 15
        "--achicar",               // 16
        "--validar"                // 17
};
const int FILTROS_INDICES_TOTAL = 18; // Índice máximo

const int NUM_FILTROS_SIN_PARAM = sizeof(filtros_sin_param) / sizeof(filtros_sin_param[0]);
const int NUM_FILTROS_CON_PARAM = sizeof(filtros_con_param) / sizeof(filtros_con_param[0]);
bool verbose_mode = false;

int procesar_imagen(int argc, char *argv[])
{
    // Arrays para clasificar los argumentos
    Filtro filtros_a_aplicar[argc];       // Array para filtros validos con parametros
    char *filtros_no_validos[argc];       // Array para filtros invalidos
    char *archivos_bmp[MAX_ARCHIVOS_BMP]; // Array para maximo 2 archivos BMP
    int cont_filtros_validos = 0;         // Contador de filtros validos
    int cont_filtros_no_validos = 0;      // Contador de filtros invalidos
    int cont_archivos_bmp = 0;            // Contador de archivos BMP validos
    bool solo_validar = false;
    // BMP bmp_imagen_1;
    // BMP bmp_imagen_2;
    // int resultado_bmp_imagen_1;
    // int resultado_bmp_imagen_2;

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

    for (int i = 0; i < cont_filtros_validos; i++)
    {
        if (strcmp(filtros_a_aplicar[i].filtro, "--help") == 0 ||
            strcmp(filtros_a_aplicar[i].filtro, "--validar") == 0 ||
            strcmp(filtros_a_aplicar[i].filtro, "--verbose") == 0)
        {
            if (strcmp(filtros_a_aplicar[i].filtro, "--help") == 0)
            {
                // solo muestro el help y salgo sin procesar nada mas
                help();
                return EXITO;
            }
            else if (strcmp(filtros_a_aplicar[i].filtro, "--verbose") == 0)
            {
                // activo el modo verbose
                verbose_mode = true;
                printf("* Modo verbose activado. *\n");
            }
            else if (strcmp(filtros_a_aplicar[i].filtro, "--validar") == 0)
            {
                solo_validar = true;
                verbose_mode = true;
            }
        }
    }

    if (verbose_mode)
    {
        printf("[INFO] Iniciando bmpmanipuleitor...\n");
        printf("[INFO] Argumentos detectados: ");
        for (int i = 1; i < argc; i++)
        {
            printf("%s ", argv[i]);
        }
        printf("\n");
    }

    if (cont_archivos_bmp == 0)
    {
        printf("No se proporcionaron archivos BMP para procesar.\n");
        return ERROR_SIN_ARCHIVOS_BMP;
    }

    if (solo_validar)
    {
        // solo valido los archivos bmp y salgo
        Filtro array_validar[1];
        Filtro validar;
        validar.filtro = "--validar";
        validar.parametro = NULL;
        array_validar[0] = validar;
        procesar_filtros(array_validar, 1, archivos_bmp, cont_archivos_bmp);
        printf("\n\nValidación de archivos BMP completada.\n\n");
        return EXITO;
    }

    int resultado_procesamiento = procesar_filtros(filtros_a_aplicar, cont_filtros_validos, archivos_bmp, cont_archivos_bmp);

    if (resultado_procesamiento != EXITO)
    {
        printf("Error al procesar los filtros. Código de error: %d\n", resultado_procesamiento);
        liberar_memoria_filtros(filtros_a_aplicar, cont_filtros_validos);
        liberar_memoria_archivos_bmp(archivos_bmp, cont_archivos_bmp);
        return resultado_procesamiento; // Propagar el error
    }

    if (verbose_mode)
            printf("[INFO] Proceso finalizado -  %d archivos generados ...\n", cont_filtros_validos);

    // Mostrar resultados
    printf("\n\n=== RESULTADO DEL ANÁLISIS ===\n\n");

    mostrar_filtros_validos(filtros_a_aplicar, cont_filtros_validos);

    mostrar_filtros_no_validos(filtros_no_validos, cont_filtros_no_validos);

    mostrar_archivos_bmp(archivos_bmp, cont_archivos_bmp);

    liberar_memoria_filtros(filtros_a_aplicar, cont_filtros_validos);

    liberar_memoria_archivos_bmp(archivos_bmp, cont_archivos_bmp);

    return EXITO;
}

void mostrar_filtros_validos(Filtro *filtros_a_aplicar, int cont_filtros_validos)
{
    printf("Filtros válidos: %d\n", cont_filtros_validos);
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
    printf("Argumentos o Filtros no válidos: %d \n", cont_filtros_no_validos);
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

void liberar_memoria_filtros(Filtro *filtros_a_aplicar, const int cont_filtros_validos)
{
    for (int i = 0; i < cont_filtros_validos; i++)
    {
        free(filtros_a_aplicar[i].filtro);
        if (filtros_a_aplicar[i].parametro)
        {
            free(filtros_a_aplicar[i].parametro);
        }
    }
}

void liberar_memoria_archivos_bmp(char *archivos_bmp[], const int cont_archivos_bmp)
{
    for (int i = 0; i < cont_archivos_bmp; i++)
    {
        free(archivos_bmp[i]);
    }
}

int procesar_filtros(Filtro filtros_a_aplicar[], const int cont_filtros_validos, char *archivos_bmp[], const int cont_archivos_bmp)
{
    typedef struct
    {
        int indice;
        char *parametro;
    } FiltroIndice;

    BMP img1, img2;

    // Paso 2: Recorrer filtros_a_aplicar y crear array de índices a procesar
    FiltroIndice indices_a_procesar[cont_filtros_validos];
    int count_indices = 0;

    for (int i = 0; i < cont_filtros_validos; i++)
    {
        for (int j = 0; j < FILTROS_INDICES_TOTAL; j++)
        {
            if (strcmp(filtros_a_aplicar[i].filtro, tabla_filtros_indices[j]) == 0)
            {
                indices_a_procesar[count_indices].indice = j;
                indices_a_procesar[count_indices].parametro = filtros_a_aplicar[i].parametro;
                count_indices++;
                break; // Salir del loop interno
            }
        }
    }


    /*
        if (cargar_archivo_bmp(archivos_bmp[0], &img1) != 0)
        {
            return ERROR_DE_ARCHIVO;
        }
    */
    if (!validar(archivos_bmp[0]))
    {
        return FORMATO_BMP_INVALIDO;
    }
    if (cont_archivos_bmp == 2)
    {
        /*
        if (cargar_archivo_bmp(archivos_bmp[1], &img2) != 0)
        {
            return ERROR_DE_ARCHIVO;
        }
*/
        if (!validar(archivos_bmp[1]))
        {
            return FORMATO_BMP_INVALIDO;
        }
    }

    int resultado = 0;

    for (int i = 0; i < count_indices; i++)
    {

        switch (indices_a_procesar[i].indice)
        {
        case 0:
            printf("Aplicando filtro --negativo\n");
            resultado = negativo(archivos_bmp[0]);
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 1:
            printf("Aplicando filtro --escala-de-grises\n");
            resultado = escala_de_grises(archivos_bmp[0]);
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 2:
            printf("Aplicando filtro --espejo-horizontal\n");
            resultado = espejar_horizontal(archivos_bmp[0]);
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 3:
            printf("Aplicando filtro --espejo-vertical\n");
            resultado = espejar_vertical(archivos_bmp[0]);
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 4:
            printf("Aplicando filtro --rotar-derecha\n");
            resultado = rotar_derecha(archivos_bmp[0]);
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 5:
            printf("Aplicando filtro --rotar-izquierda\n");
            resultado = rotar_izquierda(archivos_bmp[0]);
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 6:
            printf("Aplicando filtro --concatenar-horizontal\n");
            resultado = concatenar_horizontal(archivos_bmp[0], archivos_bmp[1]);
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 7:
            printf("Aplicando filtro --concatenar-vertical\n");
            resultado = concatenar_vertical(archivos_bmp[0], archivos_bmp[1]);
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 8:
            printf("Aplicando filtro --comodin\n");
            resultado = comodin(archivos_bmp[0]);
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 9:
            printf("Aplicando filtro --info\n");
            info(archivos_bmp[0]);
            break;
        case 10:
            printf("Aplicando filtro --aumentar-contraste=%s\n", indices_a_procesar[i].parametro);
            resultado = aumentar_contraste(archivos_bmp[0], atoi(indices_a_procesar[i].parametro));
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 11:
            printf("Aplicando filtro --reducir-contraste=%s\n", indices_a_procesar[i].parametro);
            resultado = reducir_contraste(archivos_bmp[0], atoi(indices_a_procesar[i].parametro));
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 12:
            printf("Aplicando filtro --tonalidad-azul=%s\n", indices_a_procesar[i].parametro);
            tonalidad_azul(archivos_bmp[0], atoi(indices_a_procesar[i].parametro));
            break;
        case 13:
            printf("Aplicando filtro --tonalidad-verde=%s\n", indices_a_procesar[i].parametro);
            tonalidad_verde(archivos_bmp[0], atoi(indices_a_procesar[i].parametro));
            break;
        case 14:
            printf("Aplicando filtro --tonalidad-roja=%s\n", indices_a_procesar[i].parametro);
            tonalidad_roja(archivos_bmp[0], atoi(indices_a_procesar[i].parametro));
            break;
        case 15:
            printf("Aplicando filtro --recortar=%s\n", indices_a_procesar[i].parametro);
            resultado = recortar(archivos_bmp[0], atoi(indices_a_procesar[i].parametro));
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 16:
            printf("Aplicando filtro --achicar=%s\n", indices_a_procesar[i].parametro);
            resultado = achicar(archivos_bmp[0], atoi(indices_a_procesar[i].parametro));
            if (resultado != 0)
                printf("ERROR: codigo %d\n", resultado);
            break;
        case 17:
            printf("Aplicando filtro --validar\n");
            break;
        default:
            printf("Índice de filtro desconocido: %d\n", indices_a_procesar[i].indice);
            break;
        } // fin del switch
    } // fin del for

    return EXITO;
}
