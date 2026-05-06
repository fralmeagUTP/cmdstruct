#include "tads/tabla_hash.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_tabla_hash_run(void) {
    printf("--- Ejecutando pruebas unitarias de Tabla Hash ---\n");

    TablaHash tabla;
    
    // 1. Inicializar tabla con capacidad válida.
    th_inicializar(&tabla, 5);
    assert(th_capacidad(&tabla) == 5);
    assert(th_vacia(&tabla));
    assert(th_cantidad(&tabla) == 0);
    
    // 2. Manejar capacidad inválida (probando respuesta segura del TAD)
    TablaHash tabla_invalida = {0};
    th_inicializar(&tabla_invalida, -5);
    assert(th_capacidad(&tabla_invalida) == 0); // No debe inicializarse correctamente
    
    // 3. Insertar clave nueva.
    assert(th_insertar(&tabla, 10, 100) == true);
    assert(th_cantidad(&tabla) == 1);
    
    // 4. Actualizar clave existente.
    assert(th_insertar(&tabla, 10, 999) == true);
    assert(th_cantidad(&tabla) == 1); // La cantidad no debe aumentar
    
    // 5. Buscar clave existente.
    int valor;
    assert(th_buscar(&tabla, 10, &valor) == true);
    assert(valor == 999);
    
    // 6. Buscar clave inexistente.
    assert(th_buscar(&tabla, 20, &valor) == false);
    
    // 7. Verificar existencia de clave.
    assert(th_contiene(&tabla, 10) == true);
    assert(th_contiene(&tabla, 20) == false);
    
    // 10. Provocar colisión con capacidad 5 y claves 1 y 6.
    // clave 1 % 5 = 1, clave 6 % 5 = 1
    assert(th_insertar(&tabla, 1, 10) == true);
    assert(th_insertar(&tabla, 6, 60) == true);
    assert(th_indice(&tabla, 1) == th_indice(&tabla, 6)); // Comprobar que caen en el mismo bucket
    
    // 11. Verificar cantidad después de insertar, actualizar y eliminar.
    assert(th_cantidad(&tabla) == 3); // 10, 1, 6
    
    // 8. Eliminar clave existente.
    assert(th_eliminar(&tabla, 1) == true);
    assert(th_cantidad(&tabla) == 2);
    
    // 9. Eliminar clave inexistente.
    assert(th_eliminar(&tabla, 100) == false);
    
    // 12. Verificar estadísticas.
    THEstadisticas stats = th_estadisticas(&tabla);
    assert(stats.capacidad == 5);
    assert(stats.cantidad == 2);
    
    char buffer[1024];
    th_formatear(&tabla, buffer, sizeof(buffer));
    printf("\nVisualizacion de Tabla Hash:\n%s\n", buffer);
    
    // 13. Vaciar tabla.
    th_vaciar(&tabla);
    assert(th_cantidad(&tabla) == 0);
    assert(th_capacidad(&tabla) == 5); // La capacidad se mantiene
    
    // 14. Destruir tabla.
    th_destruir(&tabla);
    assert(th_capacidad(&tabla) == 0);
    
    printf("Pruebas de Tabla Hash pasaron OK.\n");
    // Pruebas 15, 16, 17 corresponden a UI y compilacion, a verificar manualmente.
}
