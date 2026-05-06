#include "utils/errores.h"
#include <stdio.h>

void error_mostrar(const char *mensaje) {
    if (mensaje != NULL) {
        printf("\n[ERROR] %s\n", mensaje);
    }
}

void exito_mostrar(const char *mensaje) {
    if (mensaje != NULL) {
        printf("\n[EXITO] %s\n", mensaje);
    }
}
