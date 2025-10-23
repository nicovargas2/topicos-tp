#include <stdio.h>
#include <stdlib.h>
#include "../bmplibrary/procesar.h"
#include <windows.h>

int main(int argc, char *argv[])
{

    SetConsoleOutputCP(CP_UTF8);
    return procesar_imagen(argc, argv);
}
