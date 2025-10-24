#include "rotaciones.h"

// --rotar-izquierda:  rotar la imagen 90 grados en sentido antihorario
int rotar_izquierda(char *fileName)
{
    if (verbose_mode)
        printf("[INFO] Aplicando filtro: rotar-izquierda\n");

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
        fclose(pf);
        free(img.fileName);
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

    // sector de codigo que realiza la rotacion a izquierda
    // Para rotación 90° izquierda: new_width = height, new_height = width
    int new_width = abs_height;
    int new_height = width;
    int new_rowSize = row_bytes(new_width, bpp);
    size_t new_dataSize = (size_t)new_rowSize * (size_t)new_height;

    // Allocar memoria para la imagen rotada
    uint8_t *rotated_data = malloc(new_dataSize);
    if (!rotated_data)
    {
        free(data);
        free(img.fileName);
        return ERROR_DE_MEMORIA;
    }

    // Inicializar con padding bytes (ceros)
    memset(rotated_data, 0, new_dataSize);

    // Rotar píxel por píxel
    // Para cada píxel en la imagen original (x, y)
    // Su nueva posición será: nuevo_x = y, nuevo_y = (width - 1 - x)
    for (int y = 0; y < abs_height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            // Calcular posición en la imagen original
            int orig_row = bottom_up ? (abs_height - 1 - y) : y;
            int orig_offset = orig_row * rowSize + x * (bpp / 8);

            // Calcular nueva posición después de rotación
            int new_x = y;
            int new_y = width - 1 - x;
            int new_offset = new_y * new_rowSize + new_x * (bpp / 8);

            for (int byte = 0; byte < bpp / 8; byte++)
            {
                rotated_data[new_offset + byte] = data[orig_offset + byte];
            }
        }
    }

    // Liberar datos originales y usar los rotados
    free(data);
    data = rotated_data;
    dataSize = new_dataSize;

    // Actualizar headers con nuevas dimensiones
    img.infoheader.biWidth = new_width;
    img.infoheader.biHeight = bottom_up ? new_height : -new_height;
    img.infoheader.biSizeImage = (uint32_t)new_dataSize;
    img.fileheader.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + (uint32_t)new_dataSize;

    // FIN sector de codigo que realiza la rotacion a izquierda

    generar_nombre_archivo(&img, "rotar-izquierda", &nombre_archivo_procesado);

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
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);

    if (verbose_mode)
        printf("[INFO] Filtro rotar-izquierda completado exitosamente\n");
    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return 0;
}

// --rotar-derecha: rotar la imagen 90 grados en sentido horario
int rotar_derecha(char *fileName)
{
    if (verbose_mode)
        printf("[INFO] Aplicando filtro: rotar-derecha\n");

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
        fclose(pf);
        free(img.fileName);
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

    // sector de codigo que realiza la rotacion a derecha

    // Para rotación 90° derecha: new_width = height, new_height = width
    int new_width = abs_height;
    int new_height = width;
    int new_rowSize = row_bytes(new_width, bpp);
    size_t new_dataSize = (size_t)new_rowSize * (size_t)new_height;
    // Allocar memoria para la imagen rotada
    uint8_t *rotated_data = malloc(new_dataSize);
    if (!rotated_data)
    {
        free(data);
        free(img.fileName);
        return ERROR_DE_MEMORIA;
    }
    // Inicializar con padding bytes (ceros)
    memset(rotated_data, 0, new_dataSize);
    // Rotar píxel por píxel
    // Para cada píxel en la imagen original (x, y)
    // Su nueva posición será: nuevo_x = (height - 1 - y), nuevo_y = x
    for (int y = 0; y < abs_height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            // Calcular posición en la imagen original
            int orig_row = bottom_up ? (abs_height - 1 - y) : y;
            int orig_offset = orig_row * rowSize + x * (bpp / 8);
            // Calcular nueva posición después de rotación
            int new_x = abs_height - 1 - y;
            int new_y = x;
            int new_offset = new_y * new_rowSize + new_x * (bpp / 8);
            for (int byte = 0; byte < bpp / 8; byte++)
            {
                rotated_data[new_offset + byte] = data[orig_offset + byte];
            }
        }
    }
    // Liberar datos originales y usar los rotados
    free(data);
    data = rotated_data;
    dataSize = new_dataSize;
    // Actualizar headers con nuevas dimensiones
    img.infoheader.biWidth = new_width;
    img.infoheader.biHeight = bottom_up ? new_height : -new_height;
    img.infoheader.biSizeImage = (uint32_t)new_dataSize;
    img.fileheader.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + (uint32_t)new_dataSize;

    // FIN sector de codigo que realiza la rotacion a derecha

    generar_nombre_archivo(&img, "rotar-derecha", &nombre_archivo_procesado);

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
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);

    if (verbose_mode)
        printf("[INFO] Filtro rotar-derecha completado exitosamente\n");

    if (verbose_mode)
        printf("[INFO] Liberando memoria BMP: %s ...\n", img.fileName);
    free(data);
    free(img.fileName);
    return 0;
}
