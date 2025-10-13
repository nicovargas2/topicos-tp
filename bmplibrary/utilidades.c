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

void validar(BMP *img)
{
}

void verbose(BMP *img);

void help()
{
    printf("Comandos bmpmanipuleitor\n");
    printf("Ejemplo básico de uso:\n\n bmpmanipuleitor.exe --negativo imagen.bmp --escala-de-grises --aumentar-contraste=25\n\n");
    printf("\n\n");
    printf("Filtros basicos:\n");
    printf(" --negativo\n");
    printf("    - Cambia la imagen a negativo\n");
    printf(" --escala-de-grises\n");
    printf("    - Convierte la imagen a escala de grises\n");
    printf(" --espejar-horizontal\n");
    printf(" --espejar-vertical\n");
    printf("    - Espeja la imagen horizontal o verticalmente\n");
    printf("\n\n");
    printf("Filtros con parametros:\n");
    printf(" --aumentar-contraste=<factor%%>\n");
    printf(" --reducir-contraste=<factor%%>\n");
    printf("    - Aumentar o reducir el contraste\n");
    printf(" --tonalidad-azul=<factor%%>\n");
    printf(" --tonalidad-verde=<factor%%>\n");
    printf(" --tonalidad-roja=<factor%%>\n");
    printf("    - Aumenta en un <factor%%> la intensidad del color seleccionado\n");
    printf(" --recortar=<factor%%>\n");
    printf("    - Mantener solo <factor%%> del tamaño original comenzando del origen, el resto se descarta\n");
    printf(" --achicar=<factor%%>\n");
    printf("    - Reducir el tamaño re escalando imagen al <factor%%>\n");
    printf("\n\n");
    printf("Rotaciones:\n");
    printf(" --rotar-derecha\n");
    printf(" --rotar-izquierda\n");
    printf("    - Rotar la imagen en sentido horario o antiorario\n");
    printf("\n\n");
    printf("Concatenaciones:\n");
    printf(" --concatenar-horizontal archivo2.bmp\n");
    printf("    - Una al lado de la otra, primero la primer imagen, alinear por altura.\n");
    printf(" --concatenar-vertical archivo2.bmp\n");
    printf("    - Una arriba de la otra, primero la primer imagen, alinear por ancho.\n");
    printf("\n\n");
    printf("Utilitarios:\n");
    printf(" --comodin\n");
    printf("    - Funcionalidad personalizada del grupo\n");
    printf(" --info\n");
    printf("    - Mostrar información del archivo BMP (dimensiones, tamaño, etc.)\n");
    printf(" --validar\n");
    printf("    - Solo validar archivo sin procesar\n");
    printf(" --verbose\n");
    printf("    - Modo detallado de ejecución con mensajes informativos\n");
    printf(" --help\n");
    printf("    - Mostrar ayuda de uso y lista de comandos disponibles\n");
}