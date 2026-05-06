#include "controllers/controlador_cola.h"
#include "tads/cola.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static void mostrar_estado(const Cola *cola) {
    char buffer[1024];
    cola_formatear(cola, buffer, sizeof(buffer));
    printf("\nEstado actual de la cola:\n%s\n", buffer);
}

void controlador_cola_iniciar(void) {
    Cola cola;
    cola_inicializar(&cola);
    bool salir = false;
    int opcion, valor;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("OPERACIONES Cola FIFO");
        mostrar_estado(&cola);
        printf("\n1. Encolar\n");
        printf("2. Desencolar\n");
        printf("3. Visualizar Cola\n");
        printf("0. Volver\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    if (entrada_leer_entero("Ingrese el valor a encolar: ", &valor)) {
                        if (cola_encolar(&cola, valor)) {
                            exito_mostrar("Valor encolado.");
                        } else {
                            error_mostrar("No se pudo encolar.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 2:
                    if (cola_vacia(&cola)) {
                        error_mostrar("La cola esta vacia.");
                    } else {
                        if (cola_desencolar(&cola, &valor)) {
                            printf("\n[EXITO] Valor desencolado: %d\n", valor);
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
    cola_vaciar(&cola);
}
