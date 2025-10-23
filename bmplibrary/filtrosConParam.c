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



int aumentar_contraste(char *fileName, int factor)
{
    if (verbose_mode)
        printf("[INFO] Aplicando filtro: aumentar-contraste\n");

    float factorBGR = (factor / 100) * 255;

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

            int newR = r + factorBGR;
            int newG = g + factorBGR;
            int newB = b + factorBGR;

            pixel[0] = (uint8_t)(newB < 0 ? 0 : (newB > 255 ? 255 : newB));
            pixel[1] = (uint8_t)(newG < 0 ? 0 : (newG > 255 ? 255 : newG));
            pixel[2] = (uint8_t)(newR < 0 ? 0 : (newR > 255 ? 255 : newR));
        }
    }

    char *outputFileName = "GRUPO_MEMORIA_aumentar-contraste_imagen.bmp";

    if (guardar_archivo_bmp(outputFileName, &img, data, dataSize)!=0)
    {
        if (verbose_mode)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", outputFileName);

        free(data);
        return ERROR_DE_ARCHIVO;
    }
    if (verbose_mode)
        printf("[INFO] Guardando resultado: %s\n", outputFileName);

    if (verbose_mode)
        printf("[INFO] Filtro aumentar-contraste completado exitosamente\n");

    free(data);
    return 0;
}

int reducir_contraste(char *fileName, int factor)
{

    bool verbose = true;

    if (verbose)
        printf("[INFO] Aplicando filtro: reducir-contraste\n");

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

    char *outputFileName = "GRUPO_MEMORIA_reducir-contraste_imagen.bmp";

    if (guardar_archivo_bmp(outputFileName, &img, data, dataSize)!=0)
    {
        if (verbose)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", outputFileName);

        free(data);
        return ERROR_DE_ARCHIVO;
    }
    if (verbose)
        printf("[INFO] Guardando resultado: %s\n", outputFileName);

    if (verbose)
        printf("[INFO] Filtro reducir-contraste completado exitosamente\n");

    free(data);
    return 0;
}

int recortar(char *fileName, int factor)
{
    //pendiente
    return 0;
}
int achicar(char *fileName, int factor)
{
    //pendiente
    return 0;
}
