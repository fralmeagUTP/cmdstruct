#include "tads/rojo_negro.h"
#include <assert.h>
#include <stdio.h>

void test_rn_run(void) {
    printf("--- Ejecutando pruebas unitarias de Rojo-Negro ---\n");
    RojoNegro *arbol = rn_crear();
    assert(arbol != NULL);
    assert(rn_esta_vacio(arbol) == 1);
    
    assert(rn_insertar(arbol, 10) == RN_OK);
    assert(rn_insertar(arbol, 20) == RN_OK);
    assert(rn_insertar(arbol, 30) == RN_OK);
    assert(rn_insertar(arbol, 15) == RN_OK);
    assert(rn_insertar(arbol, 25) == RN_OK);
    assert(rn_insertar(arbol, 5) == RN_OK);
    
    printf("\nVisualizacion grafica del Rojo-Negro:\n");
    rn_imprimir_arbol(arbol);
    printf("---------------------------------------\n");
    
    assert(rn_tamano(arbol) == 6);
    assert(rn_contiene(arbol, 20) == 1);
    
    int min, max;
    assert(rn_minimo(arbol, &min) == RN_OK && min == 5);
    assert(rn_maximo(arbol, &max) == RN_OK && max == 30);
    
    assert(rn_eliminar(arbol, 10) == RN_OK);
    assert(rn_contiene(arbol, 10) == 0);
    assert(rn_tamano(arbol) == 5);
    
    assert(rn_es_valido(arbol) == 1);
    
    rn_destruir(arbol);
    printf("Pruebas de Rojo-Negro pasaron OK.\n");
}
