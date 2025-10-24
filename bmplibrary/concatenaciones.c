#include "concatenaciones.h"

int concatenar_horizontal(char *fileName1, char *fileName2)
{

    char nombre_filtro[] = "concatenar-horizontal";

    if (verbose_mode)
        printf("[INFO] Aplicando filtro: %s\n", nombre_filtro);

    char *nombre_archivo_procesado;

    BMP img1, img2, imgRes;

    if (cargar_archivo_bmp(fileName1, &img1) != 0)
    {
        return ERROR_DE_ARCHIVO;
    }
    if (cargar_archivo_bmp(fileName2, &img2) != 0)
    {
        return ERROR_DE_ARCHIVO;
    }

    size_t dataSizeRes = (size_t)img1.rowSize * (size_t)img1.infoheader.biWidth + (size_t)img2.rowSize * (size_t)img2.infoheader.biWidth;
    imgRes.data = malloc(dataSizeRes);
    if (!imgRes.data)
    {
        free_bmp(&img1);
        free_bmp(&img2);
        return ERROR_DE_MEMORIA;
    }

    // proceso de concatenacion horizontal
    char *fileNameRes = "res.bmp";
    imgRes.fileName = malloc(strlen(fileNameRes) + 1);
    if (imgRes.fileName == NULL)
    {
        free_bmp(&img1);
        free_bmp(&img2);
        free(imgRes.data);
        return ERROR_DE_MEMORIA;
    }
    strcpy(imgRes.fileName, fileNameRes);

    imgRes.fileheader.bfType = 0x4D42; //'BM'
    imgRes.fileheader.bfReserved1 = 0;
    imgRes.fileheader.bfReserved2 = 0;
    imgRes.fileheader.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + (uint32_t)dataSizeRes;
    imgRes.fileheader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);

    imgRes.infoheader.biSize = sizeof(BITMAPINFOHEADER);
    imgRes.infoheader.biWidth = img1.infoheader.biWidth + img2.infoheader.biWidth;
    imgRes.infoheader.biHeight = (img1.infoheader.biHeight > img2.infoheader.biHeight) ? img1.infoheader.biHeight : img2.infoheader.biHeight;
    imgRes.infoheader.biPlanes = 1;
    imgRes.infoheader.biBitCount = 24;
    imgRes.infoheader.biCompression = 0;
    imgRes.infoheader.biSizeImage = (uint32_t)dataSizeRes;
    imgRes.infoheader.biXPelsPerMeter = 0;
    imgRes.infoheader.biYPelsPerMeter = 0;
    imgRes.infoheader.biClrUsed = 0;
    imgRes.infoheader.biClrImportant = 0;

    imgRes.abs_height = (imgRes.infoheader.biHeight > 0) ? imgRes.infoheader.biHeight : -imgRes.infoheader.biHeight;
    imgRes.rowSize = row_bytes(imgRes.infoheader.biWidth, imgRes.infoheader.biBitCount);
    imgRes.bottom_up = (imgRes.infoheader.biHeight > 0) ? 1 : 0;

    for (int y = 0; y < imgRes.abs_height; y++)
    {
        int destRowIndex = imgRes.bottom_up ? (imgRes.abs_height - 1 - y) : y;
        uint8_t *destRow = imgRes.data + (size_t)destRowIndex * imgRes.rowSize;

        size_t pixels1Bytes = (size_t)img1.infoheader.biWidth * 3;
        size_t pixels2Bytes = (size_t)img2.infoheader.biWidth * 3;
        size_t pixelsTotalBytes = pixels1Bytes + pixels2Bytes;

        if (y < img1.abs_height)
        {
            int srcRowIndex1 = img1.bottom_up ? (img1.abs_height - 1 - y) : y;
            uint8_t *srcRow1 = img1.data + (size_t)srcRowIndex1 * img1.rowSize;
            memcpy(destRow, srcRow1, pixels1Bytes);
        }
        else
        {
            memset(destRow, 0, pixels1Bytes);
        }

        if (y < img2.abs_height)
        {
            int srcRowIndex2 = img2.bottom_up ? (img2.abs_height - 1 - y) : y;
            uint8_t *srcRow2 = img2.data + (size_t)srcRowIndex2 * img2.rowSize;
            memcpy(destRow + pixels1Bytes, srcRow2, pixels2Bytes);
        }
        else
        {
            memset(destRow + pixels1Bytes, 0, pixels2Bytes);
        }

        /* limpiar el padding final de la fila resultado */
        if (pixelsTotalBytes < (size_t)imgRes.rowSize)
        {
            memset(destRow + pixelsTotalBytes, 0, (size_t)imgRes.rowSize - pixelsTotalBytes);
        }
    }

    // fin proceso de concatenacion horizontal

    generar_nombre_archivo(&imgRes, nombre_filtro, &nombre_archivo_procesado);

    if (guardar_archivo_bmp(nombre_archivo_procesado, &imgRes, imgRes.data, dataSizeRes) != 0)
    {
        if (verbose_mode)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", nombre_archivo_procesado);

        free_bmp(&img1);
        free_bmp(&img2);
        free_bmp(&imgRes);
        return ERROR_DE_ARCHIVO;
    }

    if (verbose_mode)
    {
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);
        printf("[INFO] Filtro %s completado exitosamente\n", nombre_filtro);
    }

    free_bmp(&img1);
    free_bmp(&img2);
    free_bmp(&imgRes);
    return 0;
}

int concatenar_vertical(char *fileName1, char *fileName2)
{

    char nombre_filtro[] = "concatenar-vertical";

    if (verbose_mode)
        printf("[INFO] Aplicando filtro: %s\n", nombre_filtro);

    char *nombre_archivo_procesado;

    BMP img1, img2, imgRes;

    if (cargar_archivo_bmp(fileName1, &img1) != 0)
    {
        return ERROR_DE_ARCHIVO;
    }
    if (cargar_archivo_bmp(fileName2, &img2) != 0)
    {
        return ERROR_DE_ARCHIVO;
    }

    size_t maxRowSize = (img1.rowSize > img2.rowSize) ? img1.rowSize : img2.rowSize;
    size_t dataSizeRes = maxRowSize * (size_t)(img1.abs_height + img2.abs_height);
    imgRes.data = malloc(dataSizeRes);
    if (!imgRes.data)
    {
        free_bmp(&img1);
        free_bmp(&img2);
        return ERROR_DE_MEMORIA;
    }

    // proceso de concatenacion vertical
    char *fileNameRes = "res.bmp";
    imgRes.fileName = malloc(strlen(fileNameRes) + 1);
    if (imgRes.fileName == NULL)
    {
        free_bmp(&img1);
        free_bmp(&img2);
        free(imgRes.data);
        return ERROR_DE_MEMORIA;
    }
    strcpy(imgRes.fileName, fileNameRes);
    imgRes.fileheader.bfType = 0x4D42; //'BM'
    imgRes.fileheader.bfReserved1 = 0;
    imgRes.fileheader.bfReserved2 = 0;
    imgRes.fileheader.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + (uint32_t)dataSizeRes;
    imgRes.fileheader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);

    imgRes.infoheader.biSize = sizeof(BITMAPINFOHEADER);
    imgRes.infoheader.biWidth = (img1.infoheader.biWidth > img2.infoheader.biWidth) ? img1.infoheader.biWidth : img2.infoheader.biWidth;
    imgRes.infoheader.biHeight = img1.infoheader.biHeight + img2.infoheader.biHeight;
    imgRes.infoheader.biPlanes = 1;
    imgRes.infoheader.biBitCount = 24;
    imgRes.infoheader.biCompression = 0;
    imgRes.infoheader.biSizeImage = (uint32_t)dataSizeRes;
    imgRes.infoheader.biXPelsPerMeter = 0;
    imgRes.infoheader.biYPelsPerMeter = 0;
    imgRes.infoheader.biClrUsed = 0;
    imgRes.infoheader.biClrImportant = 0;

    imgRes.abs_height = (imgRes.infoheader.biHeight > 0) ? imgRes.infoheader.biHeight : -imgRes.infoheader.biHeight;
    imgRes.rowSize = row_bytes(imgRes.infoheader.biWidth, imgRes.infoheader.biBitCount);
    imgRes.bottom_up = (imgRes.infoheader.biHeight > 0) ? 1 : 0;

    // Copy first image (top)
    for (int y = 0; y < img1.abs_height; y++) {
        int srcRowIndex = img1.bottom_up ? (img1.abs_height - 1 - y) : y;
        int destRowIndex = imgRes.bottom_up ? (imgRes.abs_height - 1 - y) : y;

        uint8_t *srcRow = img1.data + (size_t)srcRowIndex * img1.rowSize;
        uint8_t *destRow = imgRes.data + (size_t)destRowIndex * imgRes.rowSize;

        memcpy(destRow, srcRow, img1.rowSize);
        if (img1.rowSize < imgRes.rowSize) {
            memset(destRow + img1.rowSize, 0, imgRes.rowSize - img1.rowSize);
        }
    }

    // Copy second image (bottom)
    for (int y = 0; y < img2.abs_height; y++) {
        int srcRowIndex = img2.bottom_up ? (img2.abs_height - 1 - y) : y;
        int destRowIndex = imgRes.bottom_up ? (imgRes.abs_height - 1 - (y + img1.abs_height)) : (y + img1.abs_height);

        uint8_t *srcRow = img2.data + (size_t)srcRowIndex * img2.rowSize;
        uint8_t *destRow = imgRes.data + (size_t)destRowIndex * imgRes.rowSize;

        memcpy(destRow, srcRow, img2.rowSize);
        if (img2.rowSize < imgRes.rowSize) {
            memset(destRow + img2.rowSize, 0, imgRes.rowSize - img2.rowSize);
        }
    }

    // fin proceso de concatenacion horizontal

    generar_nombre_archivo(&imgRes, nombre_filtro, &nombre_archivo_procesado);

    if (guardar_archivo_bmp(nombre_archivo_procesado, &imgRes, imgRes.data, dataSizeRes) != 0)
    {
        if (verbose_mode)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", nombre_archivo_procesado);

        free_bmp(&img1);
        free_bmp(&img2);
        free_bmp(&imgRes);
        return ERROR_DE_ARCHIVO;
    }

    if (verbose_mode)
    {
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);
        printf("[INFO] Filtro %s completado exitosamente\n", nombre_filtro);
    }

    free_bmp(&img1);
    free_bmp(&img2);
    free_bmp(&imgRes);
    return 0;
}
