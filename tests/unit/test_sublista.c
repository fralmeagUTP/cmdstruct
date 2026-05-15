#include "tads/sublista.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_sublista_run(void) {
    Nodo *lista;
    Nodo *padre10;
    Nodo *padre20;
    int out[16];
    char buffer[512];

    printf("--- Ejecutando pruebas unitarias de Sublista ---\n");

    sublista_inicializar(&lista);
    assert(lista == NULL);
    assert(sublista_contar_padres(lista) == 0);
    assert(sublista_buscar_padre(lista, 10) == NULL);

    padre10 = sublista_insertar_padre_final(&lista, 10);
    assert(padre10 != NULL);
    padre20 = sublista_insertar_padre_final(&lista, 20);
    assert(padre20 != NULL);
    assert(sublista_contar_padres(lista) == 2);
    assert(sublista_buscar_padre(lista, 10) == padre10);
    assert(sublista_buscar_padre(lista, 99) == NULL);

    assert(sublista_insertar_hijo_final(padre10, 1) == true);
    assert(sublista_insertar_hijo_final(padre10, 2) == true);
    assert(sublista_insertar_hijo_final(padre10, 1) == true);
    assert(sublista_contar_hijos(padre10) == 3);
    assert(sublista_buscar_hijo(padre10->sub, 2) != NULL);
    assert(sublista_buscar_hijo(padre10->sub, 99) == NULL);

    assert(sublista_copiar_hijos(padre10, out, 16) == 3);
    assert(out[0] == 1 && out[1] == 2 && out[2] == 1);

    assert(sublista_eliminar_hijo_primero(padre10, 1) == true);
    assert(sublista_contar_hijos(padre10) == 2);
    assert(sublista_eliminar_hijo_primero(padre10, 99) == false);

    sublista_formatear(lista, buffer, sizeof(buffer));
    assert(strstr(buffer, "P(10):") != NULL);
    assert(strstr(buffer, "P(20):") != NULL);

    assert(sublista_eliminar_padre_primero(&lista, 10) == true);
    assert(sublista_contar_padres(lista) == 1);
    assert(sublista_eliminar_padre_primero(&lista, 99) == false);

    sublista_destruir(&lista);
    assert(lista == NULL);

    sublista_formatear(lista, buffer, sizeof(buffer));
    assert(strstr(buffer, "Lista padre vacia") != NULL);

    printf("Pruebas de Sublista pasaron OK.\n");
}
