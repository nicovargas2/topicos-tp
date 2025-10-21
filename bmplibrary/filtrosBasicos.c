#include "filtrosBasicos.h"

void negativo(BMP *img) {}

void escala_de_grises(BMP *img, FILE *pf)
{
    int width = img->infoheader.biWidth;
    int height = img->infoheader.biHeight;
    int bpp = img->infoheader.biBitCount;

    int abs_height = (height > 0) ? height : -height;
    int bottom_up = (height > 0) ? 1 : 0;
    int rowSize = row_bytes(width, bpp);

    size_t dataSize = (size_t)rowSize * (size_t)abs_height;
    uint8_t *data = malloc(dataSize);

    if (!data)
    {
        return ERROR_DE_MEMORIA;
    }

    // Ir al offset de los bits y leer
    if (fseek(pf, img->fileheader.bfOffBits, SEEK_SET) != 0)
    {
        free(data);
        return ERROR_DE_ARCHIVO;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        free(data);
        return ERROR_DE_ARCHIVO;
    }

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

    crearImagenBMP(img, img->fileName, data, dataSize);

    free(data);
}

void espejar_horizontal(BMP *img){}
void espejar_vertical(BMP *img){}
