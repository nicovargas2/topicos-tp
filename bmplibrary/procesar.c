#include "procesar.h"
#include "utilidades.h"
#include "bmp.h"


void selector_filtro(const char *filtro, BMP *imagen);


/*
info

Archivo: imagen.bmp
Tamaño del archivo: 270054 bytes
Dimensiones: 320x240 pixeles
Profundidad de color: 24 bits
Compresión: No comprimido
Offset de datos: 54 bytes
Tamaño de imagen: 230400 bytes
Padding por fila: 0 bytes
*/

int procesar_imagen(int argc, char *argv[])
{

    char *filtros_validos[] = {
        "negativo", "escala-de-grises",
        "espejar-horizontal", "espejar-vertical",
        "aumentar-contraste", "reducir-contraste",
        "tonalidad-azul", "tonalidad-verde", "tonalidad-roja",
        "recortar", "achicar",
        "rotar-derecha", "rotar-izquierda",
        "concatenar-horizontal", "concatenar-vertical",
        "comodin",
        "info", "validar", "verbose", "help"};

    char *filtros_a_aplicar[20];
    int contador_filtros = 0;
    char *archivos_ingredientes[2];

    for (int i = 0; i < argc; i++)
    {

        if (strstr(filtros_validos, argv[i]) != NULL)
        {
            filtros_a_aplicar[i] = argv[i];
            contador_filtros++;
        }
        else if (strstr(argv[i], ".bmp") != NULL)
        {
            archivos_ingredientes[i] = argv[i];
        }
        else
        {
            return ERROR_DE_ARGUMENTOS;
        }
    }

    // LEER EL ARCHIVO BMP
    FILE *PF = fopen(archivos_ingredientes[0], "rb");
    if (PF == NULL)
        return ERROR_DE_ARCHIVO;

    BMP *imagen;

    fread(&imagen->fileheader, sizeof(BITMAPFILEHEADER), 1, PF);
    fread(&imagen->infoheader, sizeof(BITMAPINFOHEADER), 1, PF);

    // VALIDAR BMP
    if (imagen->fileheader.bfType != 0x4D42)
    {
        fclose(PF);
        return FORMATO_BMP_INVALIDO;
    }

    // APLICAR FILTROS
    for (int i = 0; i < contador_filtros; i++)
        selector_filtro(filtros_a_aplicar[i], imagen);

    return EXITO;
}

void selector_filtro(const char *filtro, BMP *imagen)
{
    if (strstr(filtro, "info") != NULL)
        info(imagen);
}