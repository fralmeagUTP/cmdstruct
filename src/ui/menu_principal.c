#include "ui/menu_principal.h"
#include "ui/menu_secuenciales.h"
#include "ui/menu_arboles.h"
#include "ui/menu_grafos.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

void menu_principal_iniciar(void) {
    bool salir = false;
    int opcion;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("DEMOSTRADOR DE ESTRUCTURAS DE DATOS");
        printf("1. Estructuras secuenciales\n");
        printf("2. Arboles\n");
        printf("3. Grafos\n");
        printf("0. Salir\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    menu_secuenciales_iniciar();
                    break;
                case 2:
                    menu_arboles_iniciar();
                    break;
                case 3:
                    menu_grafos_iniciar();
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
