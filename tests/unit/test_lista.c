#include "tads/lista.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_lista_run(void) {
    Lista lista;
    int out[16];
    int mayor = 0;
    float promedio = 0.0f;
    char buffer[256];

    printf("--- Ejecutando pruebas unitarias de Lista ---\n");

    lista_inicializar(&lista);
    assert(lista_vacia(&lista) == true);
    assert(lista_contar(&lista) == 0);

    assert(lista_insertar_inicio(&lista, 2) == true);     /* [2] */
    assert(lista_insertar_inicio(&lista, 1) == true);     /* [1,2] */
    assert(lista_insertar_final(&lista, 4) == true);      /* [1,2,4] */
    assert(lista_insertar_posicion(&lista, 3, 3) == true);/* [1,2,3,4] */
    assert(lista_insertar_posicion(&lista, 99, 0) == false);
    assert(lista_insertar_posicion(&lista, 99, 20) == false);

    assert(lista_contar(&lista) == 4);
    assert(lista_orden_asc(&lista) == true);

    assert(lista_insertar_final(&lista, 2) == true);      /* [1,2,3,4,2] */
    assert(lista_contar(&lista) == 5);
    assert(lista_orden_asc(&lista) == false);

    assert(lista_buscar_posiciones(&lista, 2, out, 16) == 2);
    assert(out[0] == 2);
    assert(out[1] == 5);

    assert(lista_mayor(&lista, &mayor) == true);
    assert(mayor == 4);
    assert(lista_promedio(&lista, &promedio) == true);
    assert(promedio > 2.39f && promedio < 2.41f);

    assert(lista_eliminar_primero(&lista, 2) == true);    /* [1,3,4,2] */
    assert(lista_contar(&lista) == 4);
    assert(lista_eliminar_todos(&lista, 2) == 1);         /* [1,3,4] */
    assert(lista_contar(&lista) == 3);

    assert(lista_copiar_valores(&lista, out, 16) == 3);
    assert(out[0] == 1 && out[1] == 3 && out[2] == 4);

    lista_invertir(&lista);                                /* [4,3,1] */
    assert(lista_copiar_valores(&lista, out, 16) == 3);
    assert(out[0] == 4 && out[1] == 3 && out[2] == 1);

    lista_formatear(&lista, buffer, sizeof(buffer));
    assert(strstr(buffer, "[1]=4") != NULL);
    assert(strstr(buffer, "->") != NULL);

    lista_destruir(&lista);
    assert(lista_vacia(&lista) == true);
    assert(lista_contar(&lista) == 0);

    lista_formatear(&lista, buffer, sizeof(buffer));
    assert(strstr(buffer, "Lista vacia") != NULL);

    printf("Pruebas de Lista pasaron OK.\n");
}
