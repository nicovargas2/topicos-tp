#include <stdlib.h>
#include <stdio.h>
#include "bmp.h"
#include "procesar.h"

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
    //copiar el nombre del archivo a fileName
    strcpy(bmp->fileName, nombre_archivo);


    fread(&bmp->fileheader, sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER), 1, archivo);

    //validar que bfType sea 'BM'
    if (bmp->fileheader.bfType != 0x4D42)
    {
        printf("El archivo '%s' no es un archivo BMP válido.\n", nombre_archivo);
        free(bmp->fileName);
        fclose(archivo);
        return ERROR_DE_ARCHIVO;
    }
    else{
        printf("fileheader.bfType: %x\n", bmp->fileheader.bfType);
    }

    
    fclose(archivo);
    
    return 0;
}

int guardar_archivo_bmp(const char *nombre_archivo, const BMP *bmp)
{
    return 0; // Implementación pendiente
}

void liberar_memoria_bmp(BMP *bmp)
{
    if (bmp != NULL)
    {
        free(bmp->fileName);
        free(bmp);
    }
}
