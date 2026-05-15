#include "tads/cola.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_cola_run(void) {
    Cola cola;
    int out[16];
    int valor = 0;
    char buffer[256];

    printf("--- Ejecutando pruebas unitarias de Cola ---\n");

    cola_inicializar(&cola);
    assert(cola_vacia(&cola) == true);
    assert(cola_contar(&cola) == 0);
    assert(cola_desencolar(&cola, &valor) == false);

    assert(cola_encolar(&cola, 10) == true);
    assert(cola_encolar(&cola, 20) == true);
    assert(cola_encolar(&cola, 30) == true);
    assert(cola_vacia(&cola) == false);
    assert(cola_contar(&cola) == 3);

    assert(cola_copiar_valores(&cola, out, 16) == 3);
    assert(out[0] == 10 && out[1] == 20 && out[2] == 30);

    assert(cola_desencolar(&cola, &valor) == true && valor == 10);
    assert(cola_desencolar(&cola, &valor) == true && valor == 20);
    assert(cola_contar(&cola) == 1);

    cola_formatear(&cola, buffer, sizeof(buffer));
    assert(strstr(buffer, "Frente") != NULL);
    assert(strstr(buffer, "30") != NULL);

    cola_vaciar(&cola);
    assert(cola_vacia(&cola) == true);
    assert(cola_contar(&cola) == 0);
    assert(cola_desencolar(&cola, &valor) == false);

    cola_formatear(&cola, buffer, sizeof(buffer));
    assert(strstr(buffer, "Cola vacia") != NULL);

    printf("Pruebas de Cola pasaron OK.\n");
}
