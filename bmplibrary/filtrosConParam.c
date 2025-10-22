#include "filtrosConParam.h"

// El factor es un porcentaje a aplicar al canal azul
int tonalidad_azul(char *fileName, int factor)
{
    char *nombre_archivo_procesado;

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        return ERROR_DE_MEMORIA;
    }

    BMP img;

    // INICIALIZAR fileName
    img.fileName = malloc(strlen(fileName) + 1);
    if (img.fileName == NULL)
    {
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }
    strcpy(img.fileName, fileName);

    fread(&img.fileheader, sizeof(BITMAPFILEHEADER), 1, pf);
    fread(&img.infoheader, sizeof(BITMAPINFOHEADER), 1, pf);

    int width = img.infoheader.biWidth;
    int height = img.infoheader.biHeight;
    int bpp = img.infoheader.biBitCount;

    int abs_height = (height > 0) ? height : -height;
    int bottom_up = (height > 0) ? 1 : 0;
    int rowSize = row_bytes(width, bpp);

    size_t dataSize = (size_t)rowSize * (size_t)abs_height;
    uint8_t *data = malloc(dataSize);

    if (!data)
    {
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    // Ir al offset de los bits y leer
    if (fseek(pf, img.fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        free(data);
        return ERROR_DE_ARCHIVO;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        free(data);
        return ERROR_DE_ARCHIVO;
    }

    fclose(pf);

    // Aplicar el filtro de tonalidad azul
    for (int y = 0; y < abs_height; y++)
    {
        int rowIndex = bottom_up ? (abs_height - 1 - y) : y;
        uint8_t *row = data + (size_t)rowIndex * rowSize;
        for (int x = 0; x < width; x++)
        {
            uint8_t *pixel = row + (size_t)x * (bpp / 8);
            int azul = pixel[0] + (pixel[0] * factor / 100);
            if (azul > 255)
                azul = 255;
            pixel[0] = (uint8_t)azul;
        }
    } // fin del filtro

    generar_nombre_archivo(&img, "tonalidad-azul", &nombre_archivo_procesado);

    guardar_archivo_bmp(nombre_archivo_procesado, &img, data, dataSize);

    free(data);
    free(img.fileName);
    return EXITO;
}

// El factor es un porcentaje a aplicar al canal verde
int tonalidad_verde(char *fileName, int factor)
{
    char *nombre_archivo_procesado;

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        return ERROR_DE_MEMORIA;
    }

    BMP img;

    // INICIALIZAR fileName
    img.fileName = malloc(strlen(fileName) + 1);
    if (img.fileName == NULL)
    {
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }
    strcpy(img.fileName, fileName);

    fread(&img.fileheader, sizeof(BITMAPFILEHEADER), 1, pf);
    fread(&img.infoheader, sizeof(BITMAPINFOHEADER), 1, pf);

    int width = img.infoheader.biWidth;
    int height = img.infoheader.biHeight;
    int bpp = img.infoheader.biBitCount;

    int abs_height = (height > 0) ? height : -height;
    int bottom_up = (height > 0) ? 1 : 0;
    int rowSize = row_bytes(width, bpp);

    size_t dataSize = (size_t)rowSize * (size_t)abs_height;
    uint8_t *data = malloc(dataSize);

    if (!data)
    {
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    // Ir al offset de los bits y leer
    if (fseek(pf, img.fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        free(data);
        return ERROR_DE_ARCHIVO;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        free(data);
        return ERROR_DE_ARCHIVO;
    }

    fclose(pf);

    // Aplicar el filtro de tonalidad verde
    for (int y = 0; y < abs_height; y++)
    {
        int rowIndex = bottom_up ? (abs_height - 1 - y) : y;
        uint8_t *row = data + (size_t)rowIndex * rowSize;
        for (int x = 0; x < width; x++)
        {
            uint8_t *pixel = row + (size_t)x * (bpp / 8);
            int verde = pixel[1] + (pixel[1] * factor / 100);
            if (verde > 255)
                verde = 255;
            pixel[1] = (uint8_t)verde;
        }
    }// fin del filtro
        
    generar_nombre_archivo(&img, "tonalidad-verde", &nombre_archivo_procesado);

    guardar_archivo_bmp(nombre_archivo_procesado, &img, data, dataSize);

    free(data);
    free(img.fileName);
    return EXITO;

}

int tonalidad_roja(char *fileName, int factor)
{
    char *nombre_archivo_procesado;

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        return ERROR_DE_MEMORIA;
    }

    BMP img;

    // INICIALIZAR fileName
    img.fileName = malloc(strlen(fileName) + 1);
    if (img.fileName == NULL)
    {
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }
    strcpy(img.fileName, fileName);

    fread(&img.fileheader, sizeof(BITMAPFILEHEADER), 1, pf);
    fread(&img.infoheader, sizeof(BITMAPINFOHEADER), 1, pf);

    int width = img.infoheader.biWidth;
    int height = img.infoheader.biHeight;
    int bpp = img.infoheader.biBitCount;

    int abs_height = (height > 0) ? height : -height;
    int bottom_up = (height > 0) ? 1 : 0;
    int rowSize = row_bytes(width, bpp);

    size_t dataSize = (size_t)rowSize * (size_t)abs_height;
    uint8_t *data = malloc(dataSize);

    if (!data)
    {
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    // Ir al offset de los bits y leer
    if (fseek(pf, img.fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        free(data);
        return ERROR_DE_ARCHIVO;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        free(data);
        return ERROR_DE_ARCHIVO;
    }

    fclose(pf);

    // Aplicar el filtro de tonalidad roja
    for (int y = 0; y < abs_height; y++)
    {
        int rowIndex = bottom_up ? (abs_height - 1 - y) : y;
        uint8_t *row = data + (size_t)rowIndex * rowSize;
        for (int x = 0; x < width; x++)
        {
            uint8_t *pixel = row + (size_t)x * (bpp / 8);
            int rojo = pixel[2] + (pixel[2] * factor / 100);
            if (rojo > 255)
                rojo = 255;
            pixel[2] = (uint8_t)rojo;
        }
    } // fin del filtro

    generar_nombre_archivo(&img, "tonalidad-roja", &nombre_archivo_procesado);

    guardar_archivo_bmp(nombre_archivo_procesado, &img, data, dataSize);

    free(data);
    free(img.fileName);
    return EXITO;
}
