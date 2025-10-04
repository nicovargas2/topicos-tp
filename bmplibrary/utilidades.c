#include "utilidades.h"

void info( BMP * img  ){

    printf("Archivo: imagen.bmp\n");
    printf("Tamaño del archivo: %u bytes\n", img->fileheader.bfSize);
    printf("Dimensiones: %d x %d pixeles\n", img->infoheader.biWidth, img->infoheader.biHeight);
    printf("Profundidad de color: %d bits\n", img->infoheader.biBitCount);
    printf("Compresión: %s\n", (img->infoheader.biCompression == 0) ? "No comprimido" : "Comprimido");
    printf("Offset de datos: %u bytes\n", img->fileheader.bfOffBits);
    printf("Tamaño de imagen: %u bytes\n", img->infoheader.biSizeImage);

    int padding = (4 - (img->infoheader.biWidth * (img->infoheader.biBitCount / 8)) % 4) % 4;
    printf("Padding por fila: %d bytes\n", padding);

}