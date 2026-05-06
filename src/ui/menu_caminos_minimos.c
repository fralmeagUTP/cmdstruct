#include "ui/menu_caminos_minimos.h"
#include "ui/salida_consola.h"
#include "controllers/controlador_grafo.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

void menu_caminos_minimos_iniciar(void) {
    bool salir = false;
    int opcion;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("CAMINOS MINIMOS");
        printf("1. Dijkstra\n");
        printf("2. Bellman-Ford\n");
        printf("0. Volver al menu de grafos\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    controlador_grafo_dijkstra();
                    break;
                case 2:
                    controlador_grafo_bellman_ford();
                    break;
                case 0:
                    salir = true;
                    break;
                default:
                    error_mostrar("Opcion invalida.");
                    entrada_pausar();
                    break;
            }
        } else {
            error_mostrar("Entrada invalida. Por favor, ingrese un numero.");
            entrada_pausar();
        }
    }
}
