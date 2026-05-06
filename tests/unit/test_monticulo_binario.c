#include "tads/monticulo_binario.h"
#include <assert.h>
#include <stdio.h>

static void test_min_heap() {
    MonticuloBinario m;
    monticulo_inicializar(&m, MONTICULO_MIN, 10);
    assert(monticulo_vacio(&m));

    int raiz;

    // Insertar: 10, 4, 15, 2, 8
    assert(monticulo_insertar(&m, 10));
    assert(monticulo_insertar(&m, 4));
    assert(monticulo_insertar(&m, 15));
    assert(monticulo_insertar(&m, 2));
    assert(monticulo_insertar(&m, 8));

    // Consultar raiz: debe ser 2
    assert(monticulo_raiz(&m, &raiz));
    assert(raiz == 2);
    assert(monticulo_cantidad(&m) == 5);

    // Extraer raiz: debe salir 2
    assert(monticulo_extraer_raiz(&m, &raiz));
    assert(raiz == 2);
    assert(monticulo_cantidad(&m) == 4);

    // Nueva raiz esperada: 4
    assert(monticulo_raiz(&m, &raiz));
    assert(raiz == 4);
    
    // Probar construccion
    int arreglo[] = {50, 10, 30, 5, 20};
    assert(monticulo_construir(&m, arreglo, 5));
    assert(monticulo_raiz(&m, &raiz));
    assert(raiz == 5);
    
    // Probar eliminacion
    assert(monticulo_eliminar_valor(&m, 10));
    assert(monticulo_cantidad(&m) == 4);

    monticulo_destruir(&m);
}

static void test_max_heap() {
    MonticuloBinario m;
    monticulo_inicializar(&m, MONTICULO_MAX, 10);
    assert(monticulo_vacio(&m));

    int raiz;

    // Insertar: 10, 4, 15, 2, 8
    assert(monticulo_insertar(&m, 10));
    assert(monticulo_insertar(&m, 4));
    assert(monticulo_insertar(&m, 15));
    assert(monticulo_insertar(&m, 2));
    assert(monticulo_insertar(&m, 8));

    // Consultar raiz: debe ser 15
    assert(monticulo_raiz(&m, &raiz));
    assert(raiz == 15);
    assert(monticulo_cantidad(&m) == 5);

    // Extraer raiz: debe salir 15
    assert(monticulo_extraer_raiz(&m, &raiz));
    assert(raiz == 15);
    assert(monticulo_cantidad(&m) == 4);

    // Nueva raiz esperada: 10
    assert(monticulo_raiz(&m, &raiz));
    assert(raiz == 10);

    monticulo_destruir(&m);
}

static void test_casos_borde() {
    MonticuloBinario m = {0};
    monticulo_inicializar(&m, MONTICULO_MIN, -5); // Capacidad invalida debe setearse a default 10
    assert(monticulo_capacidad(&m) == 10);
    
    int raiz;
    assert(monticulo_extraer_raiz(&m, &raiz) == false); // Vacio
    assert(monticulo_raiz(&m, &raiz) == false); // Vacio
    
    monticulo_destruir(&m);
}

void test_monticulo_binario_run() {
    test_min_heap();
    test_max_heap();
    test_casos_borde();
    
    MonticuloBinario m;
    monticulo_inicializar(&m, MONTICULO_MAX, 10);
    monticulo_insertar(&m, 50);
    monticulo_insertar(&m, 30);
    monticulo_insertar(&m, 40);
    monticulo_insertar(&m, 10);
    monticulo_insertar(&m, 20);
    
    printf("\n--- Ejecutando pruebas unitarias de Monticulo Binario ---\n\n");
    char buffer[1024];
    monticulo_formatear_arbol(&m, buffer, sizeof(buffer));
    printf("Visualizacion de Monticulo Binario:\n%s\n\n", buffer);
    printf("Pruebas de Monticulo Binario pasaron OK.\n");
    
    monticulo_destruir(&m);
}
