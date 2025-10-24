#include "comodin.h"

int comodin(char *fileName)
{

    char nombre_filtro[] = "comodin";

    if (verbose_mode)
        printf("[INFO] Aplicando filtro: %s\n", nombre_filtro);

    char *nombre_archivo_procesado;

    BMP img;

    if (cargar_archivo_bmp(fileName, &img) != 0)
    {
        return ERROR_DE_ARCHIVO;
    }

    int width = img.infoheader.biWidth;

    int frame = 10;
    int max_frame_w = width / 2;
    int max_frame_h = img.abs_height / 2;
    if (frame > max_frame_w)
        frame = max_frame_w;
    if (frame > max_frame_h)
        frame = max_frame_h;

    const uint8_t gold_b = 55;
    const uint8_t gold_g = 175;
    const uint8_t gold_r = 212;

    const uint8_t shadow_b = 15;
    const uint8_t shadow_g = 145;
    const uint8_t shadow_r = 172;

    int azul;

    for (int y = 0; y < img.abs_height; y++)
    {
        int rowIndex = img.bottom_up ? (img.abs_height - 1 - y) : y;
        uint8_t *row = img.data + (size_t)rowIndex * img.rowSize;
        for (int x = 0; x < width; x++)
        {
            uint8_t *pixel = row + x * 3;

            if (y == img.abs_height / 2 || x == width / 2)
            {
                pixel[0] = 255;
                pixel[1] = 255;
                pixel[2] = 255;
            }

            // if (x < frame || x >= (width - frame) || y < frame || y >= (abs_height - frame))
            if (x >= (width - frame) || y >= (img.abs_height - frame))
            {
                pixel[0] = gold_b;
                pixel[1] = gold_g;
                pixel[2] = gold_r;
            }

            if ((y < frame && x < (width - y)) || (x < frame && y < (img.abs_height - x)))
            {
                pixel[0] = shadow_b;
                pixel[1] = shadow_g;
                pixel[2] = shadow_r;
            }

            azul = pixel[0] + (pixel[0] * 60 / 100);
            if (azul > 255)
                azul = 255;
            pixel[0] = (uint8_t)azul;
        }
    }

    generar_nombre_archivo(&img, nombre_filtro, &nombre_archivo_procesado);

    if (guardar_archivo_bmp(nombre_archivo_procesado, &img, img.data, img.dataSize) != 0)
    {
        if (verbose_mode)
            printf("[INFO] no se pudo guardar el archivo de salida: %s\n", nombre_archivo_procesado);

        free_bmp(&img);
        return ERROR_DE_ARCHIVO;
    }

    if (verbose_mode)
    {
        printf("[INFO] Guardando resultado: %s\n", nombre_archivo_procesado);
        printf("[INFO] Filtro %s completado exitosamente\n", nombre_filtro);
    }

    free_bmp(&img);
    return 0;
}
