#include "tads/lista_circular.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_lista_circular_run(void) {
    ListaCircular lista;
    int out[16];
    char buffer[256];

    printf("--- Ejecutando pruebas unitarias de Lista Circular ---\n");

    lcir_inicializar(&lista);
    assert(lcir_vacia(&lista) == true);
    assert(lcir_contar(&lista) == 0);

    assert(lcir_insertar_inicio(&lista, 2) == true);      /* [2] */
    assert(lcir_insertar_inicio(&lista, 1) == true);      /* [1,2] */
    assert(lcir_insertar_final(&lista, 3) == true);       /* [1,2,3] */
    assert(lcir_insertar_final(&lista, 2) == true);       /* [1,2,3,2] */
    assert(lcir_contar(&lista) == 4);

    assert(lcir_buscar_posiciones(&lista, 2, out, 16) == 2);
    assert(out[0] == 2);
    assert(out[1] == 4);

    assert(lcir_copiar_valores(&lista, out, 16) == 4);
    assert(out[0] == 1 && out[1] == 2 && out[2] == 3 && out[3] == 2);

    lcir_invertir(&lista);                                 /* [2,3,2,1] */
    assert(lcir_copiar_valores(&lista, out, 16) == 4);
    assert(out[0] == 2 && out[1] == 3 && out[2] == 2 && out[3] == 1);

    assert(lcir_eliminar_primero(&lista, 2) == true);     /* [3,2,1] */
    assert(lcir_contar(&lista) == 3);
    assert(lcir_eliminar_primero(&lista, 99) == false);

    lcir_formatear(&lista, buffer, sizeof(buffer));
    assert(strstr(buffer, "HEAD") != NULL);
    assert(strstr(buffer, "vuelve a HEAD") != NULL);

    lcir_destruir(&lista);
    assert(lcir_vacia(&lista) == true);
    assert(lcir_contar(&lista) == 0);

    lcir_formatear(&lista, buffer, sizeof(buffer));
    assert(strstr(buffer, "Lista circular vacia") != NULL);

    printf("Pruebas de Lista Circular pasaron OK.\n");
}
