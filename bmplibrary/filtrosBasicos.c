#include "filtrosBasicos.h"

int negativo(char *fileName)
{
    if (verbose_mode)
        printf("[INFO] Aplicando filtro: negativo\n");

    char *nombre_archivo_procesado;

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        if (verbose_mode)
            printf("[INFO] No se pudo abrir el archivo: %s\n", fileName);
        return ERROR_DE_ARCHIVO;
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
        free(img.fileName);
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    if (fseek(pf, img.fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    fclose(pf);

    for (int y = 0; y < abs_height; y++)
    {
        int rowIndex = bottom_up ? (abs_height - 1 - y) : y;
        uint8_t *row = data + (size_t)rowIndex * rowSize;
        for (int x = 0; x < width; x++)
        {
            uint8_t *pixel = row + x * 3;
            pixel[0] = 255 - pixel[0]; // Blue
            pixel[1] = 255 - pixel[1]; // Green
            pixel[2] = 255 - pixel[2]; // Red
        }
        // el padding al final de la fila queda intacto
    }

    generar_nombre_archivo(&img, "negativo", &nombre_archivo_procesado);

    if (guardar_archivo_bmp(nombre_archivo_procesado, &img, data, dataSize) != 0)
    {
        if (verbose_mode)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", nombre_archivo_procesado);
        if (verbose_mode)
            printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);

        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    if (verbose_mode)
    {
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);
        printf("[INFO] Filtro negativo completado exitosamente\n");
    }

    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);

    free(data);
    free(img.fileName);
    return 0;
}

int escala_de_grises(char *fileName)
{

    if (verbose_mode)
        printf("[INFO] Aplicando filtro: escala-de-grises\n");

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
        free(img.fileName);
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    if (fseek(pf, img.fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    fclose(pf);

    for (int y = 0; y < abs_height; y++)
    {
        int rowIndex = bottom_up ? (abs_height - 1 - y) : y;
        uint8_t *row = data + (size_t)rowIndex * rowSize;
        for (int x = 0; x < width; x++)
        {
            uint8_t *pixel = row + x * 3;
            uint8_t b = pixel[0];
            uint8_t g = pixel[1];
            uint8_t r = pixel[2];

            uint8_t gris = (uint8_t)(0.299 * r + 0.587 * g + 0.114 * b);

            pixel[0] = gris;
            pixel[1] = gris;
            pixel[2] = gris;
        }
        // el padding al final de la fila queda intacto
    }

    generar_nombre_archivo(&img, "escala-de-grises", &nombre_archivo_procesado);

    if (guardar_archivo_bmp(nombre_archivo_procesado, &img, data, dataSize) != 0)
    {
        if (verbose_mode)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", nombre_archivo_procesado);
        if (verbose_mode)
            printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    if (verbose_mode)
    {
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);
        printf("[INFO] Filtro escala-de-grises completado exitosamente\n");
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return 0;
}

int espejar_horizontal(char *fileName)
{
    if (verbose_mode)
        printf("[INFO] Aplicando filtro: espejar-horizontal\n");

    char *nombre_archivo_procesado;

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        return ERROR_DE_MEMORIA;
    }

    BMP img;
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
        free(img.fileName);
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    if (fseek(pf, img.fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    fclose(pf);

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

    generar_nombre_archivo(&img, "espejar-horizontal", &nombre_archivo_procesado);

    if (guardar_archivo_bmp(nombre_archivo_procesado, &img, data, dataSize) != 0)
    {
        if (verbose_mode)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", nombre_archivo_procesado);
        if (verbose_mode)
            printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    if (verbose_mode)
    {
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);
        printf("[INFO] Filtro espejar-horizontal completado exitosamente\n");
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return 0;
}

int espejar_vertical(char *fileName)
{
    bool verbose = true;

    if (verbose)
        printf("[INFO] Aplicando filtro: espejar-vertical\n");

    char *nombre_archivo_procesado;

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        return ERROR_DE_MEMORIA;
    }

    BMP img;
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
        free(img.fileName);
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    if (fseek(pf, img.fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    if (fread(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    fclose(pf);

    // int bytesPerPixel = bpp / 8;
    uint8_t *tempRow = malloc(rowSize);

    if (!tempRow)
    {
        free(data);
        free(img.fileName);
        return ERROR_DE_MEMORIA;
    }

    for (int y = 0; y < abs_height / 2; y++)
    {
        int topRowIndex = bottom_up ? (abs_height - 1 - y) : y;
        int bottomRowIndex = bottom_up ? y : (abs_height - 1 - y);

        uint8_t *topRow = data + (size_t)topRowIndex * rowSize;
        uint8_t *bottomRow = data + (size_t)bottomRowIndex * rowSize;

        memcpy(tempRow, topRow, rowSize);
        memcpy(topRow, bottomRow, rowSize);
        memcpy(bottomRow, tempRow, rowSize);
    }

    free(tempRow);

    generar_nombre_archivo(&img, "espejar-vertical", &nombre_archivo_procesado);

    if (guardar_archivo_bmp(nombre_archivo_procesado, &img, data, dataSize) != 0)
    {
        if (verbose_mode)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", nombre_archivo_procesado);
        if (verbose_mode)
            printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    if (verbose_mode)
    {
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);
        printf("[INFO] Filtro espejar-vertical completado exitosamente\n");
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return 0;
}
