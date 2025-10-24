#ifndef BMP_H_INCLUDED
#define BMP_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#pragma pack(push, 1) // Alinear estructuras a 1 byte

typedef struct
{
    uint16_t bfType; //'BM' = 0x4D42
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
} BITMAPFILEHEADER;

typedef struct
{
    uint32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t biXPelsPerMeter;
    int32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
} BITMAPINFOHEADER;

typedef struct
{
    char* fileName;
    BITMAPFILEHEADER fileheader;
    BITMAPINFOHEADER infoheader;
} BMP_old;

typedef struct
{
    char* fileName;
    BITMAPFILEHEADER fileheader;
    BITMAPINFOHEADER infoheader;
    int abs_height;
    int bottom_up;
    int rowSize;
    size_t dataSize;
    uint8_t *data;
} BMP;


extern bool verbose_mode ;

void generar_nombre_archivo(BMP *bmp, const char *nombre_filtro, char **nombre_archivo_salida);
void generar_nombre_archivo_factor(BMP *bmp, const char *nombre_filtro, char **nombre_archivo_salida,int factor);
int cargar_archivo_bmp(const char *nombre_archivo, BMP *bmp);
int guardar_archivo_bmp(const char *nombre_archivo, const BMP *bmp, uint8_t *data, size_t dataSize);
void liberar_memoria_bmp(BMP *bmp);
int row_bytes(int width, int bpp);

#endif // BMP_H_INCLUDED
