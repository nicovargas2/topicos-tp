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

void info(char *fileName)
{
    if (verbose_mode)
        printf("[INFO] Mostrando info de %s...\n", fileName);

    FILE *pf = fopen(fileName, "rb");
    if (!pf)
    {
        printf("ERROR: No se pudo abrir el archivo ...\n");
        return;
    }

    BMP img;
    fread(&img.fileheader, sizeof(BITMAPFILEHEADER), 1, pf);
    fread(&img.infoheader, sizeof(BITMAPINFOHEADER), 1, pf);
    fclose(pf);

    printf("\n=== INFORMACIÓN DEL ARCHIVO BMP ===\n");

    printf("Archivo:  %s\n", fileName);
    printf("Tamaño del archivo: %u bytes\n", img.fileheader.bfSize);
    printf("Dimensiones: %d x %d pixeles\n", img.infoheader.biWidth, img.infoheader.biHeight);
    printf("Profundidad de color: %d bits\n", img.infoheader.biBitCount);
    printf("Compresión: %s\n", (img.infoheader.biCompression == 0) ? "No comprimido" : "Comprimido");
    printf("Offset de datos: %u bytes\n", img.fileheader.bfOffBits);
    printf("Tamaño de imagen: %u bytes\n", img.infoheader.biSizeImage);

    int padding = (4 - (img.infoheader.biWidth * (img.infoheader.biBitCount / 8)) % 4) % 4;
    printf("Padding por fila: %d bytes\n", padding);

    printf("=== FIN INFORMACIÓN DEL ARCHIVO BMP ===\n");

}

bool validar(char *fileName)
{
    if (verbose_mode)
        printf("\n[INFO] INICIO validacion\n");

    if (verbose_mode)
        printf("[INFO] Cargando archivo: %s ...\n", fileName);

    // existe y permisos de lectura y escritura
    FILE *pf = fopen(fileName, "r+b");
    if (!pf)
    {
        printf("[INFO] ERROR: El archivo no existe ...\n");
        return false;
    }

    BMP img;
    fread(&img.fileheader, sizeof(BITMAPFILEHEADER), 1, pf);
    fread(&img.infoheader, sizeof(BITMAPINFOHEADER), 1, pf);
    fclose(pf);

    if (verbose_mode)
        printf("[INFO] Validando header BMP...\n");

    // signature
    if (img.fileheader.bfType != 0x4D42)
    {
        printf("[INFO] ERROR: Signature BMP inválido ...\n");
        return false;
    }

    if (verbose_mode)
        printf("[INFO] Signature BMP válido ...\n");

    // profundidad
    if (img.infoheader.biBitCount != 24)
    {
        printf("[INFO] ERROR: Profundidad de color incorrecta (%d bits, esperado 24 bits) ...\n", img.infoheader.biBitCount);
        return false;
    }

    if (verbose_mode)
        printf("[INFO] Profundidad de 24 bits confirmada ...\n");

    // compresion
    if (img.infoheader.biCompression != 0)
    {
        printf("[INFO] ERROR: Compresión de archivo incorrecta (debe estar sin comprimir)\n");
        return false;
    }

    if (verbose_mode)
        printf("[INFO] Compresión: No comprimida\n");

    // dimensiones minimas
    if (img.infoheader.biWidth < 1 || img.infoheader.biHeight < 1)
    {
        printf("[INFO]ERROR: Dimensiones mínimas incorrecta (deben ser mayores que 1x1)\n");
        return false;
    }

    if (verbose_mode)
        printf("[INFO] Dimensiones: %d x %d pixeles (válida)\n", img.infoheader.biWidth, img.infoheader.biHeight);

    if (verbose_mode)
        printf("[INFO] FIN validacion\n\n");

    return true;
}

void help()
{
    printf("****************************************************************\n");
    printf("BMPMANIPULEITOR - Manipulador de imágenes BMP 24 bits\n");
    printf("****************************************************************\n");
    printf("\n\n");
    printf("GRUPO: MEMORIA\n");
    printf("Integrantes:\n");
    printf("\t1. 38.066.850 - CAÑETE, Fernando\n");
    printf("\t2. 34.779.704 - VARGAS, Nicolas\n");
    printf("\t3. 46.572.734 - ZAMORA, Juan Ignacio \n");

    printf("EJEMPLOS:\n");
    printf("bmpmanipuleitor.exe --negativo foto.bmp\n");
    printf("bmpmanipuleitor.exe --info imagen.bmp --validar\n");
    printf("bmpmanipuleitor.exe foto.bmp --verbose --escala-de-grises --aumentar-contraste=25\n\n");

    printf("\n\n");
    printf("FILTROS:\n");
    printf("\n\n");
    printf(" --comodin\n");
    printf("    - Funcionalidad personalizada del grupo\n");
    printf("\n\n");
    printf("Filtros básicos:\n");
    printf(" --negativo\n");
    printf("    - Cambia la imagen a negativo\n");
    printf(" --escala-de-grises\n");
    printf("    - Convierte la imagen a escala de grises\n");
    printf(" --espejar-horizontal\n");
    printf(" --espejar-vertical\n");
    printf("    - Espeja la imagen horizontal o verticalmente\n");
    printf("\n\n");
    printf("Filtros con parámetros:\n");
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
    printf(" --info\n");
    printf("    - Mostrar información del archivo BMP (dimensiones, tamaño, etc.)\n");
    printf(" --validar\n");
    printf("    - Solo validar archivo sin procesar\n");
    printf(" --verbose\n");
    printf("    - Modo detallado de ejecución con mensajes informativos\n");
    printf(" --help\n");
    printf("    - Mostrar ayuda de uso y lista de comandos disponibles\n");
    printf("\n\n");
}
