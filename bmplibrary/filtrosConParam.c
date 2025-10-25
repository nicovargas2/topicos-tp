#include "filtrosConParam.h"
#include "bmp.h"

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
        free(img.fileName);
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    // Ir al offset de los bits y leer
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

    generar_nombre_archivo_factor(&img, "tonalidad-azul", &nombre_archivo_procesado,factor);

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
        printf("[INFO] Filtro tonalidad-azul completado exitosamente\n");
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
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
        free(img.fileName);
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    // Ir al offset de los bits y leer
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
    } // fin del filtro

    generar_nombre_archivo_factor(&img, "tonalidad-verde", &nombre_archivo_procesado,factor);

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
        printf("[INFO] Filtro tonalidad-verde completado exitosamente\n");
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return EXITO;
}

// El factor es un porcentaje a aplicar al canal rojo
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
        free(img.fileName);
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    // Ir al offset de los bits y leer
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

    generar_nombre_archivo_factor(&img, "tonalidad-roja", &nombre_archivo_procesado,factor);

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
        printf("[INFO] Filtro tonalidad-roja completado exitosamente\n");
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return EXITO;
}

int aumentar_contraste(char *fileName, int factor)
{
    if (verbose_mode)
        printf("[INFO] Aplicando filtro: aumentar-contraste\n");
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

            int newR = (int)(((r - 128) * factor) + 128);
            int newG = (int)(((g - 128) * factor) + 128);
            int newB = (int)(((b - 128) * factor) + 128);

            pixel[0] = (uint8_t)(newB < 0 ? 0 : (newB > 255 ? 255 : newB));
            pixel[1] = (uint8_t)(newG < 0 ? 0 : (newG > 255 ? 255 : newG));
            pixel[2] = (uint8_t)(newR < 0 ? 0 : (newR > 255 ? 255 : newR));
        }
    }

    generar_nombre_archivo_factor(&img, "aumentar-contraste", &nombre_archivo_procesado,factor);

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
        printf("[INFO] Filtro aumentar-contraste completado exitosamente\n");
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return 0;
}

int reducir_contraste(char *fileName, int factor)
{
    char nombre_filtro[] = "reducir-contraste";

    if (verbose_mode)
        printf("[INFO] Aplicando filtro: %s\n", nombre_filtro);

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

    // Ir al offset de los bits y leer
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

            int newR = (int)(((r - 128) / factor) + 128);
            int newG = (int)(((g - 128) / factor) + 128);
            int newB = (int)(((b - 128) / factor) + 128);

            pixel[0] = (uint8_t)(newB < 0 ? 0 : (newB > 255 ? 255 : newB));
            pixel[1] = (uint8_t)(newG < 0 ? 0 : (newG > 255 ? 255 : newG));
            pixel[2] = (uint8_t)(newR < 0 ? 0 : (newR > 255 ? 255 : newR));
        }
    }

    generar_nombre_archivo_factor(&img, nombre_filtro, &nombre_archivo_procesado,factor);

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
        printf("[INFO] Filtro %s completado exitosamente\n", nombre_filtro);
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return 0;
}

int recortar(char *fileName, int factor)
{
    char nombre_filtro[] = "recortar";

    if (verbose_mode)
        printf("[INFO] Aplicando filtro: %s\n", nombre_filtro);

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

    // Ir al offset de los bits y leer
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

    // Recortar horizontalmente según el porcentaje en factor
    if (factor <= 0)
    {
        // nothing to do, avoid division by zero / negative
    }
    else
    {
        int newWidth = (width * factor) / 100;
        if (newWidth < 1)
            newWidth = 1;

        int bytesPerPixel = bpp / 8;
        int newRowSize = row_bytes(newWidth, bpp);
        size_t newDataSize = (size_t)newRowSize * (size_t)abs_height;

        uint8_t *newData = malloc(newDataSize);
        if (!newData)
        {
            free(data);
            free(img.fileName);
            return ERROR_DE_MEMORIA;
        }

        // Copiar sólo los primeros newWidth píxeles de cada fila y llenar padding si hace falta
        for (int y = 0; y < abs_height; y++)
        {
            int srcRowIndex = bottom_up ? (abs_height - 1 - y) : y;
            uint8_t *srcRow = data + (size_t)srcRowIndex * rowSize;

            int dstRowIndex = srcRowIndex;
            uint8_t *dstRow = newData + (size_t)dstRowIndex * newRowSize;

            size_t bytesToCopy = (size_t)newWidth * (size_t)bytesPerPixel;
            memcpy(dstRow, srcRow, bytesToCopy);

            if ((size_t)newRowSize > bytesToCopy)
                memset(dstRow + bytesToCopy, 0, newRowSize - bytesToCopy);
        }

        // Actualizar estructuras y reemplazar buffer viejo
        free(data);
        data = newData;
        dataSize = newDataSize;
        img.infoheader.biWidth = newWidth;
        img.infoheader.biSizeImage = (uint32_t)dataSize;
        img.fileheader.bfSize = img.fileheader.bfOffBits + img.infoheader.biSizeImage;
    }

    generar_nombre_archivo_factor(&img, nombre_filtro, &nombre_archivo_procesado,factor);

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
        printf("[INFO] Filtro %s completado exitosamente\n", nombre_filtro);
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return 0;
}

int achicar(char *fileName, int factor)
{
    char nombre_filtro[] = "achicar";

    if (verbose_mode)
        printf("[INFO] Aplicando filtro: %s\n", nombre_filtro);

    char *nombre_archivo_procesado;

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
        return ERROR_DE_MEMORIA;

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

    // Calcular nuevas dimensiones
    int newWidth = (width * factor) / 100;
    int newHeight = (abs_height * factor) / 100;

    if (newWidth < 1)
        newWidth = 1;
    if (newHeight < 1)
        newHeight = 1;

    int newRowSize = row_bytes(newWidth, bpp);
    size_t newDataSize = (size_t)newRowSize * (size_t)newHeight;

    // Leer datos originales
    size_t dataSize = (size_t)rowSize * (size_t)abs_height;
    uint8_t *data = malloc(dataSize);
    if (!data)
    {
        free(img.fileName);
        fclose(pf);
        return ERROR_DE_MEMORIA;
    }

    if (fseek(pf, img.fileheader.bfOffBits, SEEK_SET) != 0 ||
        fread(data, 1, dataSize, pf) != dataSize)
    {
        free(data);
        free(img.fileName);
        fclose(pf);
        return ERROR_DE_ARCHIVO;
    }
    fclose(pf);

    // Crear buffer para imagen redimensionada
    uint8_t *newData = malloc(newDataSize);
    if (!newData)
    {
        free(data);
        free(img.fileName);
        return ERROR_DE_MEMORIA;
    }

    // Redimensionar imagen
    float xRatio = width / (float)newWidth;
    float yRatio = abs_height / (float)newHeight;

    for (int y = 0; y < newHeight; y++)
    {
        int py = (int)(y * yRatio);
        int newRowIndex = bottom_up ? (newHeight - 1 - y) : y;
        uint8_t *newRow = newData + (size_t)newRowIndex * newRowSize;
        int oldRowIndex = bottom_up ? (abs_height - 1 - py) : py;

        for (int x = 0; x < newWidth; x++)
        {
            int px = (int)(x * xRatio);
            uint8_t *oldPixel = data + (size_t)oldRowIndex * rowSize + px * (bpp / 8);
            uint8_t *newPixel = newRow + x * (bpp / 8);

            // Copiar valores RGB
            newPixel[0] = oldPixel[0]; // B
            newPixel[1] = oldPixel[1]; // G
            newPixel[2] = oldPixel[2]; // R
        }
    }

    // Actualizar headers
    img.infoheader.biWidth = newWidth;
    img.infoheader.biHeight = height > 0 ? newHeight : -newHeight;
    img.infoheader.biSizeImage = (uint32_t)newDataSize;
    img.fileheader.bfSize = img.fileheader.bfOffBits + img.infoheader.biSizeImage;

    generar_nombre_archivo_factor(&img, nombre_filtro, &nombre_archivo_procesado,factor);

    if (guardar_archivo_bmp(nombre_archivo_procesado, &img, newData, newDataSize) != 0)
    {
        if (verbose_mode)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", nombre_archivo_procesado);
        if (verbose_mode)
            printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
        free(newData);
        free(data);
        free(img.fileName);
        return ERROR_DE_ARCHIVO;
    }

    if (verbose_mode)
    {
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);
        printf("[INFO] Filtro %s completado exitosamente\n", nombre_filtro);
    }
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(newData);
    free(data);
    free(img.fileName);
    return EXITO;
}
