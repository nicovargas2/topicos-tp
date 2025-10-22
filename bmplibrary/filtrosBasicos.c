#include "filtrosBasicos.h"
#include "bmp.h"

void negativo(BMP *img) {}

int escala_de_grises(char *fileName)
{
    char *nombre_archivo_procesado;

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        return ERROR_DE_MEMORIA;
    }

    BMP img;

    // ✅ INICIALIZAR fileName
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

    generar_nombre_archivo(&img, "escala-de-grises", &nombre_archivo_procesado);

    guardar_archivo_bmp(nombre_archivo_procesado, &img, data, dataSize);

    free(data);
    free(img.fileName);
    return 0;
}

void espejar_horizontal(BMP *img)
{
    int width = img->infoheader.biWidth;
    int height = img->infoheader.biHeight;
    int bpp = img->infoheader.biBitCount;
    int bytesPerPixel = bpp / 8;

    int abs_height = (height > 0) ? height : -height;
    int bottom_up = (height > 0) ? 1 : 0;
    int rowSize = row_bytes(width, bpp);

    size_t dataSize = (size_t)rowSize * (size_t)abs_height;
    uint8_t *data = malloc(dataSize);
    if (!data)
        return;

    FILE *pf = fopen(img->fileName, "rb");
    if (!pf)
    {
        free(data);
        return;
    }

    if (fseek(pf, img->fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        free(data);
        return;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        free(data);
        return;
    }
    fclose(pf);

    // Espejar horizontalmente cada fila, respetando padding
    for (int y = 0; y < abs_height; y++)
    {
        int rowIndex = bottom_up ? (abs_height - 1 - y) : y;
        uint8_t *row = data + (size_t)rowIndex * rowSize;
        for (int x = 0; x < width / 2; x++)
        {
            uint8_t *left = row + (size_t)x * bytesPerPixel;
            uint8_t *right = row + (size_t)(width - 1 - x) * bytesPerPixel;
            // intercambiar bytesPerPixel bytes
            for (int b = 0; b < bytesPerPixel; b++)
            {
                uint8_t tmp = left[b];
                left[b] = right[b];
                right[b] = tmp;
            }
        }
    }

    // crearImagenBMP(img, img->fileName, data, dataSize);
    free(data);
}

void espejar_vertical(BMP *img)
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
        return;

    FILE *pf = fopen(img->fileName, "rb");
    if (!pf)
    {
        free(data);
        return;
    }

    if (fseek(pf, img->fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        free(data);
        return;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        free(data);
        return;
    }
    fclose(pf);

    uint8_t *tmpRow = malloc(rowSize);
    if (!tmpRow)
    {
        free(data);
        return;
    }

    // Para cada fila lógica hasta la mitad, intercambiar con la fila opuesta
    for (int y = 0; y < abs_height / 2; y++)
    {
        int rowIndexTop = bottom_up ? (abs_height - 1 - y) : y;
        int rowIndexBottom = bottom_up ? y : (abs_height - 1 - y);

        uint8_t *rowTop = data + (size_t)rowIndexTop * rowSize;
        uint8_t *rowBottom = data + (size_t)rowIndexBottom * rowSize;

        memcpy(tmpRow, rowTop, rowSize);
        memcpy(rowTop, rowBottom, rowSize);
        memcpy(rowBottom, tmpRow, rowSize);
    }

    free(tmpRow);

    // crearImagenBMP(img, img->fileName, data, dataSize);
    free(data);
}
