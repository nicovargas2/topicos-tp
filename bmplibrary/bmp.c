#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "bmp.h"
#include "procesar.h"


void generar_nombre_archivo(BMP *bmp, const char *nombre_filtro, char **nombre_archivo_salida)
{
    const char *GRUPO = "MEMORIA";

    // Extraer solo el nombre del archivo sin extensión
    char *nombre_base = malloc(strlen(bmp->fileName) + 1);
    if(!nombre_base)
    {
        return;
    }

    strcpy(nombre_base, bmp->fileName);

    // Buscar el último punto para quitar la extensión .bmp
    char *punto = strrchr(nombre_base, '.');
    if (punto != NULL) {
        *punto = '\0'; // Cortar la cadena en el punto
    }

    // Calcular el tamaño necesario para el nombre completo
    // GRUPO + "_" + nombre_filtro + "_" + nombre_base + ".bmp" + '\0'
    size_t longitud_total = strlen(GRUPO) + 1 + strlen(nombre_filtro) + 1 + strlen(nombre_base) + 4 + 1;

    // Reservar memoria para el nombre del archivo de salida
    *nombre_archivo_salida = malloc(longitud_total);
    if (*nombre_archivo_salida == NULL) {
        printf("Error: No se pudo reservar memoria para el nombre del archivo.\n");
        free(nombre_base);
        return;
    }

    // Construir el nombre: GRUPO_filtro_archivo.bmp
    snprintf(*nombre_archivo_salida, longitud_total, "%s_%s_%s.bmp", GRUPO, nombre_filtro, nombre_base);

    free(nombre_base);
}



int cargar_archivo_bmp(const char *nombre_archivo, BMP *bmp)
{
    // Implementación de carga de archivo BMP
    FILE *archivo = fopen(nombre_archivo, "rb");
    if (archivo == NULL)
    {
        printf("Error al abrir el archivo BMP '%s'.\n", nombre_archivo);
        return ERROR_DE_ARCHIVO;
    }

    bmp->fileName = malloc(strlen(nombre_archivo) + 1);
    if (bmp->fileName == NULL)
    {
        printf("Error de memoria al cargar el archivo BMP '%s'.\n", nombre_archivo);
        fclose(archivo);
        return ERROR_DE_MEMORIA;
    }
    // copiar el nombre del archivo a fileName
    strcpy(bmp->fileName, nombre_archivo);

    fread(&bmp->fileheader, sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER), 1, archivo);

    // validar que bfType sea 'BM'
    if (bmp->fileheader.bfType != 0x4D42)
    {
        printf("El archivo '%s' no es un archivo BMP válido.\n", nombre_archivo);
        free(bmp->fileName);
        fclose(archivo);
        return ERROR_DE_ARCHIVO;
    }
    else
    {
        printf("fileheader.bfType: %x\n", bmp->fileheader.bfType);
    }

    fclose(archivo);

    return 0;
}

int guardar_archivo_bmp(const char *nombre_archivo, const BMP *bmp, uint8_t *data, size_t dataSize)
{
    FILE *pf = fopen(nombre_archivo, "wb");

    fwrite(&bmp->fileheader, sizeof(BITMAPFILEHEADER), 1, pf);
    fwrite(&bmp->infoheader, sizeof(BITMAPINFOHEADER), 1, pf);

    // Escribir los datos modificados de vuelta al archivo
    if (fseek(pf, bmp->fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        return ERROR_DE_ARCHIVO;
    }

    if (fwrite(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        return ERROR_DE_ARCHIVO;
    }

    fclose(pf);
    return 0;
}

void liberar_memoria_bmp(BMP *bmp)
{
    if (bmp != NULL)
    {
        free(bmp->fileName);
        free(bmp);
    }
}

int row_bytes(int width, int bpp)
{
    int bytesPerPixel = bpp / 8;
    int raw = width * bytesPerPixel;
    int padding = (4 - (raw % 4)) % 4;
    return raw + padding;
}
