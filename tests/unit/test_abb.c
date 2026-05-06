#include "tads/abb.h"
#include <assert.h>
#include <stdio.h>

void test_abb_run(void) {
    printf("--- Ejecutando pruebas unitarias de ABB ---\n");
    Abb *arbol = abb_crear();
    assert(arbol != NULL);
    assert(abb_esta_vacio(arbol) == 1);
    
    assert(abb_insertar(arbol, 10) == 1);
    assert(abb_insertar(arbol, 5) == 1);
    assert(abb_insertar(arbol, 15) == 1);
    assert(abb_insertar(arbol, 3) == 1);
    assert(abb_insertar(arbol, 7) == 1);
    assert(abb_insertar(arbol, 12) == 1);
    assert(abb_insertar(arbol, 18) == 1);
    assert(abb_insertar(arbol, 10) == 0); // duplicado
    
    printf("\nVisualizacion grafica del ABB:\n");
    abb_imprimir_arbol(arbol);
    printf("---------------------------------------\n");
    
    assert(abb_tamano(arbol) == 7);
    assert(abb_contiene(arbol, 5) == 1);
    assert(abb_contiene(arbol, 20) == 0);
    
    int min, max;
    assert(abb_minimo(arbol, &min) == 1 && min == 3);
    assert(abb_maximo(arbol, &max) == 1 && max == 18);
    
    assert(abb_eliminar(arbol, 5) == 1);
    assert(abb_contiene(arbol, 5) == 0);
    assert(abb_tamano(arbol) == 6);
    
    assert(abb_es_valido(arbol) == 1);
    
    abb_destruir(&arbol);
    assert(arbol == NULL);
    printf("Pruebas de ABB pasaron OK.\n");
}
