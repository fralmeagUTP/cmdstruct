#include "ui/menu_arboles.h"
#include "controllers/controlador_abb.h"
#include "controllers/controlador_avl.h"
#include "controllers/controlador_rojo_negro.h"
#include "controllers/controlador_monticulo_binario.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

void menu_arboles_iniciar(void) {
    bool volver = false;
    int opcion;

    while (!volver) {
        consola_limpiar();
        consola_imprimir_titulo("ARBOLES");
        printf("1. Arbol Binario de Busqueda - ABB\n");
        printf("2. Arbol AVL\n");
        printf("3. Arbol Rojo-Negro\n");
        printf("4. Monticulo Binario\n");
        printf("0. Volver al menu principal\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    controlador_abb_iniciar();
                    break;
                case 2:
                    controlador_avl_iniciar();
                    break;
                case 3:
                    controlador_rojo_negro_iniciar();
                    break;
                case 4:
                    controlador_monticulo_binario_ejecutar();
                    break;
                case 0:
                    volver = true;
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
