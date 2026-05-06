#include "ui/menu_mst.h"
#include "ui/salida_consola.h"
#include "controllers/controlador_grafo.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

void menu_mst_iniciar(void) {
    bool salir = false;
    int opcion;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("MST - ARBOL DE EXPANSION MINIMA");
        printf("1. Prim\n");
        printf("2. Kruskal\n");
        printf("0. Volver al menu de grafos\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    controlador_grafo_prim();
                    break;
                case 2:
                    controlador_grafo_kruskal();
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
