#include "procesar.h"
#include "utilidades.h"
#include "bmp.h"

void selector_filtro(int filtro, BMP *imagen)
{
    printf("selector_filtro\n");

    switch (filtro)
    {
    case 16:
        info(imagen);
        break;
    }
}

int procesar_imagen(int argc, char *argv[])
{
    char *filtros_validos[] =
        {
            "negativo", "escala-de-grises",
            "espejar-horizontal", "espejar-vertical",
            "aumentar-contraste", "reducir-contraste",
            "tonalidad-azul", "tonalidad-verde", "tonalidad-roja",
            "recortar", "achicar",
            "rotar-derecha", "rotar-izquierda",
            "concatenar-horizontal", "concatenar-vertical",
            "comodin",
            "info", "validar", "verbose", "help"};

    int contador_filtros = 0;
    int contador_ingredientes = 0;
    int filtros_a_aplicar[20];
    /* inicializar como cadenas vacías para poder comprobar su primer caracter */
    char archivo_ingrediente1[30] = {0};
    char archivo_ingrediente2[30] = {0};

    printf("------------------------\n");
    printf("Cantidad de argumentos: %d\n", argc);
    printf("arg: %s\n", argv[0]);
    printf("arg: %s\n", argv[1]);
    printf("arg: %s\n", argv[2]);
    printf("------------------------\n");

    int eshelp = 0;
    for (int i = 1; i < argc; i++)
    {
        printf("argumento: %s\n", argv[i]);
        printf("verificando si es filtro valido...\n");
        int valido = 0;

        for (int j = 0; j < 20; j++)
        {
            printf("filtro %d: %s ... ", j, filtros_validos[j]);

            char *filtro = argv[i] + 2; // saltear los dos guiones --

            if (strcmp(filtros_validos[j], filtro) == 0)
            {
                printf("valido\n");
                /* guardar en la siguiente posición disponible, no en i */
                filtros_a_aplicar[contador_filtros] = j;
                contador_filtros++;
                valido = 1;
                if (strcmp("help", filtro) == 0)
                    eshelp = 1;
                break;
            }
            else
                printf("no valido\n");
        }

        if (valido == 1)
            continue;

        if (eshelp == 1)
            break;

        printf("verificando si es ingrediente valido...\n");
        if (strstr(argv[i], ".bmp") != NULL)
        {
            printf("%s es ingrediente\n", argv[i]);
            /* comprobar el primer caracter para ver si la cadena está vacía */
            if (archivo_ingrediente1[0] == '\0')
                strcpy(archivo_ingrediente1, argv[i]);
            else if (archivo_ingrediente2[0] == '\0')
                strcpy(archivo_ingrediente2, argv[i]);
            else
                break;

            contador_ingredientes++;
        }
        else
        {
            printf("error\n");
            return ERROR_DE_ARGUMENTOS;
        }
    }

    printf("fin de verificacion de filtro valido\n");

    if (eshelp == 1)
    {
        help();
        return EXITO;
    }

    printf("Abriendo el archivo bmp (%s)...\n", archivo_ingrediente1);

    // LEER EL ARCHIVO BMP
    FILE *PF = fopen(archivo_ingrediente1, "rb");
    if (PF == NULL)
        return ERROR_DE_ARCHIVO;

    printf("Leyendo el archivo bmp...\n");

    BMP imagen;
    fread(&imagen.fileheader, sizeof(BITMAPFILEHEADER), 1, PF);
    fread(&imagen.infoheader, sizeof(BITMAPINFOHEADER), 1, PF);

    printf("Validando el archivo bmp...\n");

    // VALIDAR BMP
    if (imagen.fileheader.bfType != 0x4D42)
    {
        fclose(PF);
        return FORMATO_BMP_INVALIDO;
    }

    printf("Aplicando filtros al archivo bmp...\n");

    // APLICAR FILTROS
    for (int i = 0; i < contador_filtros; i++)
        selector_filtro(filtros_a_aplicar[i], &imagen);

    return EXITO;
}
