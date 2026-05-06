#include "ui/menu_grafos.h"
#include "ui/menu_caminos_minimos.h"
#include "ui/menu_mst.h"
#include "ui/salida_consola.h"
#include "controllers/controlador_grafo.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

void menu_grafos_iniciar(void) {
    bool salir = false;
    int opcion;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("GRAFOS");
        printf("1. Crear o reiniciar grafo\n");
        printf("2. Agregar vertice\n");
        printf("3. Agregar arista ponderada\n");
        printf("4. Recorrido BFS\n");
        printf("5. Recorrido DFS\n");
        printf("6. Caminos minimos\n");
        printf("7. MST - Arbol de expansion minima\n");
        printf("8. Mostrar informacion del grafo\n");
        printf("0. Volver al menu principal\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    controlador_grafo_crear();
                    break;
                case 2:
                    controlador_grafo_agregar_vertice();
                    break;
                case 3:
                    controlador_grafo_agregar_arista();
                    break;
                case 4:
                    controlador_grafo_bfs();
                    break;
                case 5:
                    controlador_grafo_dfs();
                    break;
                case 6:
                    menu_caminos_minimos_iniciar();
                    break;
                case 7:
                    menu_mst_iniciar();
                    break;
                case 8:
                    controlador_grafo_mostrar();
                    break;
                case 0:
                    controlador_grafo_limpiar();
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
