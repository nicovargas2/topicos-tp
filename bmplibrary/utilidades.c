#include "utilidades.h"

// TODO completar con todos los filtros de utilidades

/*
info

Archivo: imagen.bmp
Tamaño del archivo: 270054 bytes
Dimensiones: 320x240 pixeles
Profundidad de color: 24 bits
Compresión: No comprimido
Offset de datos: 54 bytes
Tamaño de imagen: 230400 bytes
Padding por fila: 0 bytes
*/

void info(BMP *img)
{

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

void validar(BMP *img);

void verbose(BMP *img);

void help()
{
    printf("Comandos bmpmanipuleitor\n");
    printf("Ejemplo básico de uso:\n\n bmpmanipuleitor.exe --negativo imagen.bmp --escala-de-grises --aumentar-contraste=25\n\n");

    printf("Filtros basicos:\n");
    printf(" --negativo\n");
    printf("    - cambia la imagen a negativo\n");
    printf(" --escala-de-grises\n");
    printf("    - convierte la imagen a escala de grises\n");
    printf(" --espejar-horizontal\n");
    printf(" --espejar-vertical\n");
    printf("    - espeja la imagen horizontal o verticalmente\n");
    printf("Filtros con parametros:\n");
    printf(" --aumentar-contraste=<factor%%>\n"); 
    printf(" --reducir-contraste=<factor%%>\n");
    printf(" --tonalidad-azul=<factor%%>\n");
    printf(" --tonalidad-verde=<factor%%>\n");  
    printf(" --tonalidad-roja=<factor%%>\n");
    printf(" --recortar=<factor%%>\n");
    printf(" --achicar=<factor%%>\n");
    printf("Rotaciones:\n");
    printf(" --rotar-derecha\n");
    printf(" --rotar-izquierda\n");
    printf("Concatenaciones:\n");
    printf(" --concatenar-horizontal=<archivo2.bmp>\n");
    printf(" --concatenar-vertical=<archivo2.bmp>\n");
    printf("Utilitarios:\n");
    printf(" --comodin\n");
    printf(" --info\n");
    printf(" --validar\n");
    printf(" --verbose\n");
    printf(" --help\n");

}