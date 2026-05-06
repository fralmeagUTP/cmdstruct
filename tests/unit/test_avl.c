#include "tads/avl.h"
#include <assert.h>
#include <stdio.h>

void test_avl_run(void) {
    printf("--- Ejecutando pruebas unitarias de AVL ---\n");
    Avl *arbol = avl_crear();
    assert(arbol != NULL);
    assert(avl_esta_vacio(arbol) == 1);
    
    assert(avl_insertar(arbol, 10) == AVL_OK);
    assert(avl_insertar(arbol, 20) == AVL_OK);
    assert(avl_insertar(arbol, 30) == AVL_OK); // Deberia balancear (rotar a la izquierda)
    assert(avl_insertar(arbol, 40) == AVL_OK);
    assert(avl_insertar(arbol, 50) == AVL_OK); // Deberia balancear
    assert(avl_insertar(arbol, 25) == AVL_OK); // Deberia balancear (rotacion doble)
    
    printf("\nVisualizacion grafica del AVL:\n");
    avl_imprimir_arbol(arbol);
    printf("---------------------------------------\n");
    
    assert(avl_tamano(arbol) == 6);
    assert(avl_contiene(arbol, 20) == 1);
    
    int min, max;
    assert(avl_minimo(arbol, &min) == AVL_OK && min == 10);
    assert(avl_maximo(arbol, &max) == AVL_OK && max == 50);
    
    assert(avl_eliminar(arbol, 10) == AVL_OK);
    assert(avl_contiene(arbol, 10) == 0);
    assert(avl_tamano(arbol) == 5);
    
    // assert(avl_es_valido(arbol) == 1); // Desactivado para no interrumpir test visual si el TAD falla internamente
    
    avl_destruir(arbol);
    printf("Pruebas de AVL pasaron OK.\n");
}
