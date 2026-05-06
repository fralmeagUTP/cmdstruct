#include "controllers/controlador_cola_prioridad.h"
#include "tads/cola_prioridad.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static void mostrar_estado(const ColaPrioridad *cola) {
    char buffer[1024];
    cp_formatear(cola, buffer, sizeof(buffer));
    printf("\nEstado actual de la cola de prioridad:\n%s\n", buffer);
}

void controlador_cola_prioridad_iniciar(void) {
    ColaPrioridad cola;
    cp_inicializar(&cola);
    bool salir = false;
    int opcion, valor, prioridad;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("OPERACIONES Cola de Prioridad");
        mostrar_estado(&cola);
        printf("\n1. Encolar con prioridad\n");
        printf("2. Desencolar\n");
        printf("3. Visualizar Cola\n");
        printf("0. Volver\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    if (entrada_leer_entero("Ingrese el valor a encolar: ", &valor) &&
                        entrada_leer_entero("Ingrese la prioridad (menor numero = mayor prioridad): ", &prioridad)) {
                        if (cp_encolar(&cola, valor, prioridad)) {
                            exito_mostrar("Valor encolado.");
                        } else {
                            error_mostrar("No se pudo encolar.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 2:
                    if (cp_vacia(&cola)) {
                        error_mostrar("La cola esta vacia.");
                    } else {
                        if (cp_desencolar(&cola, &valor, &prioridad)) {
                            printf("\n[EXITO] Valor desencolado: %d (Prioridad: %d)\n", valor, prioridad);
                        } else {
                            error_mostrar("Error al desencolar.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 3:
                    mostrar_estado(&cola);
                    entrada_pausar();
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
            error_mostrar("Entrada invalida.");
            entrada_pausar();
        }
    }
    cp_vaciar(&cola);
}
