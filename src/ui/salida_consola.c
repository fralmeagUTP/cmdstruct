#include "ui/salida_consola.h"
#include <stdio.h>
#include <stdlib.h>

void consola_limpiar(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void consola_imprimir_titulo(const char *titulo) {
    if (titulo) {
        printf("====================================\n");
        printf(" %s\n", titulo);
        printf("====================================\n");
    }
}
