#include "tads/pila.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_pila_run(void) {
    Pila pila;
    int out[16];
    int valor = 0;
    char buffer[256];

    printf("--- Ejecutando pruebas unitarias de Pila ---\n");

    pila_inicializar(&pila);
    assert(pila_vacia(&pila) == true);
    assert(pila_contar(&pila) == 0);
    assert(pila_pop(&pila, &valor) == false);

    assert(pila_push(&pila, 10) == true);
    assert(pila_push(&pila, 20) == true);
    assert(pila_push(&pila, 30) == true);
    assert(pila_vacia(&pila) == false);
    assert(pila_contar(&pila) == 3);

    assert(pila_copiar_valores(&pila, out, 16) == 3);
    assert(out[0] == 30 && out[1] == 20 && out[2] == 10);

    assert(pila_pop(&pila, &valor) == true && valor == 30);
    assert(pila_pop(&pila, &valor) == true && valor == 20);
    assert(pila_contar(&pila) == 1);

    pila_formatear(&pila, buffer, sizeof(buffer));
    assert(strstr(buffer, "Tope") != NULL);
    assert(strstr(buffer, "10") != NULL);

    assert(pila_pop(&pila, &valor) == true && valor == 10);
    assert(pila_pop(&pila, &valor) == false);
    assert(pila_vacia(&pila) == true);

    pila_formatear(&pila, buffer, sizeof(buffer));
    assert(strstr(buffer, "Pila vacia") != NULL);

    pila_destruir(&pila);
    assert(pila_contar(&pila) == 0);

    printf("Pruebas de Pila pasaron OK.\n");
}
