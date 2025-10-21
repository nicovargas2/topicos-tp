#include "bmp.h"

static inline int row_bytes(int width, int bpp) {
    int bytesPerPixel = bpp / 8;
    int raw = width * bytesPerPixel;
    int padding = (4 - (raw % 4)) % 4;
    return raw + padding;
}

int crearImagenBMP(BMP * img,char * fileName, uint8_t * data,size_t dataSize)
{

    FILE * pf = fopen(fileName, "wb");

    fwrite(&img->fileheader, sizeof(BITMAPFILEHEADER), 1, pf);
    fwrite(&img->infoheader, sizeof(BITMAPINFOHEADER), 1, pf);

    // Escribir los datos modificados de vuelta al archivo
    if (fseek(pf, img->fileheader.bfOffBits, SEEK_SET) != 0)
    {
        fclose(pf);
        return 1;
    }

    if (fwrite(data, 1, dataSize, pf) != dataSize)
    {
        fclose(pf);
        return 1;
    }

    fclose(pf);
    return 0;
}

