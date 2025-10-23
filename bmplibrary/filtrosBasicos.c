#include "filtrosBasicos.h"
#include "bmp.h"

void negativo(BMP *img) {}

// int escala_de_grises(char * fileName, bool verbose)
int escala_de_grises(char *fileName)
{
    bool verbose = true;

    if (verbose)
        printf("[INFO] Aplicando filtro: escala-de-grises\n");

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        return ERROR_DE_MEMORIA;
    }

    BMP img;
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

    // Recorrer píxeles
    for (int y = 0; y < abs_height; y++)
    {
        int rowIndex = bottom_up ? (abs_height - 1 - y) : y; // mapear y lógico -> offset en data
        uint8_t *row = data + (size_t)rowIndex * rowSize;
        for (int x = 0; x < width; x++)
        {
            uint8_t *pixel = row + x * 3; // 3 bytes por píxel: B G R
            uint8_t b = pixel[0];
            uint8_t g = pixel[1];
            uint8_t r = pixel[2];

            // printf("Pixel (%d, %d): R=%d, G=%d, B=%d\n", x, y, r, g, b);

            // ejemplo: convertir a gris (luminosidad)
            uint8_t gris = (uint8_t)(0.299 * r + 0.587 * g + 0.114 * b);

            // escribir de vuelta
            pixel[0] = gris;
            pixel[1] = gris;
            pixel[2] = gris;
        }
        // el padding al final de la fila queda intacto
    }

    char * outputFileName = "GRUPO_MEMORIA_escala-de-grises_imagen.bmp";

    if (!guardar_archivo_bmp(outputFileName, &img, data, dataSize))
    {
        if (verbose)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n",outputFileName);

        free(data);
        return ERROR_DE_ARCHIVO;
    }
    if (verbose)
        printf("[INFO] Guardando resultado: %d\n",outputFileName);

    if (verbose)
        printf("[INFO] Filtro escala-de-grises completado exitosamente\n");

    free(data);
    return 0;
}

int espejar_horizontal(char *fileName)
{
     bool verbose = true;

    if (verbose)
        printf("[INFO] Aplicando filtro: espejar-horizontal\n");

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        return ERROR_DE_MEMORIA;
    }

    BMP img;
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

    // Espejar horizontalmente cada fila, respetando padding
    int bytesPerPixel = bpp / 8;

    for (int y = 0; y < abs_height; y++)
    {
        int rowIndex = bottom_up ? (abs_height - 1 - y) : y;
        uint8_t *row = data + (size_t)rowIndex * rowSize;
        for (int x = 0; x < width / 2; x++)
        {
            uint8_t *left = row + (size_t)x * bytesPerPixel;
            uint8_t *right = row + (size_t)(width - 1 - x) * bytesPerPixel;
            for (int b = 0; b < bytesPerPixel; b++)
            {
                uint8_t tmp = left[b];
                left[b] = right[b];
                right[b] = tmp;
            }
        }
    }

    char * outputFileName = "GRUPO_MEMORIA_espejar-horizontal_imagen.bmp";

    if (!guardar_archivo_bmp(outputFileName, &img, data, dataSize))
    {
        if (verbose)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n",outputFileName);

        free(data);
        return ERROR_DE_ARCHIVO;
    }
    if (verbose)
        printf("[INFO] Guardando resultado: %d\n",outputFileName);

    if (verbose)
        printf("[INFO] Filtro espejar-horizontal completado exitosamente\n");

    free(data);
    return 0;
}

int espejar_vertical(char*fileName)
{
    bool verbose = true;

    if (verbose)
        printf("[INFO] Aplicando filtro: espejar-vertical\n");

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        return ERROR_DE_MEMORIA;
    }

    BMP img;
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

    // Espejar verticalmente intercambiando filas completas
    int bytesPerPixel = bpp / 8;
    uint8_t *tempRow = malloc(rowSize);

    if (!tempRow) {
        free(data);
        return ERROR_DE_MEMORIA;
    }

    // Intercambiar filas superior e inferior
    for (int y = 0; y < abs_height / 2; y++) {
        int topRowIndex = bottom_up ? (abs_height - 1 - y) : y;
        int bottomRowIndex = bottom_up ? y : (abs_height - 1 - y);
        
        uint8_t *topRow = data + (size_t)topRowIndex * rowSize;
        uint8_t *bottomRow = data + (size_t)bottomRowIndex * rowSize;

        // Intercambiar filas completas usando buffer temporal
        memcpy(tempRow, topRow, rowSize);
        memcpy(topRow, bottomRow, rowSize);
        memcpy(bottomRow, tempRow, rowSize);
    }

    free(tempRow);

    char * outputFileName = "GRUPO_MEMORIA_espejar-vertical_imagen.bmp";

    if (!guardar_archivo_bmp(outputFileName, &img, data, dataSize))
    {
        if (verbose)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n",outputFileName);

        free(data);
        return ERROR_DE_ARCHIVO;
    }
    if (verbose)
        printf("[INFO] Guardando resultado: %d\n",outputFileName);

    if (verbose)
        printf("[INFO] Filtro espejar-vertical completado exitosamente\n");

    free(data);
    return 0;
}
