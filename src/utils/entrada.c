#include "utils/entrada.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool entrada_leer_entero(const char *mensaje, int *valor) {
    char buffer[256];
    if (mensaje != NULL) {
        printf("%s", mensaje);
    }

    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remover newline
        
        char *endptr;
        long num = strtol(buffer, &endptr, 10);

        // Si la cadena está vacía o si endptr no apuntó al final del número, no es un número válido.
        if (endptr == buffer || *endptr != '\0') {
            return false;
        }

        *valor = (int)num;
        return true;
    }
    return false;
}

bool entrada_leer_flotante(const char *mensaje, float *valor) {
    char buffer[256];
    if (mensaje != NULL) {
        printf("%s", mensaje);
    }

    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remover newline
        
        char *endptr;
        float num = strtof(buffer, &endptr);

        if (endptr == buffer || *endptr != '\0') {
            return false;
        }

        *valor = num;
        return true;
    }
    return false;
}

void entrada_pausar(void) {
    printf("\nPresione Enter para continuar...");
    char buffer[256];
    fgets(buffer, sizeof(buffer), stdin);
}
