#include "tads/cola_prioridad.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_cola_prioridad_run(void) {
    ColaPrioridad cola;
    int valores[16];
    int prioridades[16];
    int valor = 0;
    int prioridad = 0;
    char buffer[256];

    printf("--- Ejecutando pruebas unitarias de Cola Prioridad ---\n");

    cp_inicializar(&cola);
    assert(cp_vacia(&cola) == true);
    assert(cp_contar(&cola) == 0);
    assert(cp_desencolar(&cola, &valor, &prioridad) == false);

    assert(cp_encolar(&cola, 100, 3) == true);
    assert(cp_encolar(&cola, 200, 1) == true);
    assert(cp_encolar(&cola, 300, 2) == true);
    assert(cp_encolar(&cola, 400, 1) == true); /* empate de prioridad con 200 */
    assert(cp_contar(&cola) == 4);

    assert(cp_copiar_items(&cola, valores, prioridades, 16) == 4);
    assert(valores[0] == 100 && prioridades[0] == 3);
    assert(valores[1] == 200 && prioridades[1] == 1);
    assert(valores[2] == 300 && prioridades[2] == 2);
    assert(valores[3] == 400 && prioridades[3] == 1);

    assert(cp_desencolar(&cola, &valor, &prioridad) == true);
    assert(valor == 200 && prioridad == 1); /* menor prioridad, primer empate */
    assert(cp_desencolar(&cola, &valor, &prioridad) == true);
    assert(valor == 400 && prioridad == 1);
    assert(cp_desencolar(&cola, &valor, &prioridad) == true);
    assert(valor == 300 && prioridad == 2);
    assert(cp_desencolar(&cola, &valor, &prioridad) == true);
    assert(valor == 100 && prioridad == 3);

    assert(cp_vacia(&cola) == true);
    assert(cp_contar(&cola) == 0);

    cp_formatear(&cola, buffer, sizeof(buffer));
    assert(strstr(buffer, "Cola de prioridad vacia") != NULL);

    assert(cp_encolar(&cola, 7, 5) == true);
    cp_formatear(&cola, buffer, sizeof(buffer));
    assert(strstr(buffer, "frente") != NULL);
    assert(strstr(buffer, "(p=5)") != NULL);

    cp_vaciar(&cola);
    assert(cp_vacia(&cola) == true);
    assert(cp_contar(&cola) == 0);

    printf("Pruebas de Cola Prioridad pasaron OK.\n");
}
