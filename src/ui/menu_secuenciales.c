#include "ui/menu_secuenciales.h"
#include "ui/salida_consola.h"
#include "controllers/controlador_pila.h"
#include "controllers/controlador_cola.h"
#include "controllers/controlador_cola_prioridad.h"
#include "controllers/controlador_lista.h"
#include "controllers/controlador_lista_circular.h"
#include "controllers/controlador_sublista.h"
#include "controllers/controlador_tabla_hash.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

void menu_secuenciales_iniciar(void) {
    bool salir = false;
    int opcion;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("ESTRUCTURAS SECUENCIALES");
        printf("1. Pilas\n");
        printf("2. Colas FIFO\n");
        printf("3. Colas de prioridad\n");
        printf("4. Listas simples\n");
        printf("5. Listas circulares\n");
        printf("6. Sublistas\n");
        printf("7. Tablas hash\n");
        printf("0. Volver al menu principal\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    controlador_pila_iniciar();
                    break;
                case 2:
                    controlador_cola_iniciar();
                    break;
                case 3:
                    controlador_cola_prioridad_iniciar();
                    break;
                case 4:
                    controlador_lista_iniciar();
                    break;
                case 5:
                    controlador_lista_circular_iniciar();
                    break;
                case 6:
                    controlador_sublista_iniciar();
                    break;
                case 7:
                    controlador_tabla_hash_ejecutar();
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
