#include "controllers/controlador_pila.h"
#include "tads/pila.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static void mostrar_estado(const Pila *pila) {
    char buffer[1024];
    pila_formatear(pila, buffer, sizeof(buffer));
    printf("\nEstado actual de la pila:\n%s\n", buffer);
}

void controlador_pila_iniciar(void) {
    Pila pila;
    pila_inicializar(&pila);
    bool salir = false;
    int opcion, valor;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("OPERACIONES Pila");
        mostrar_estado(&pila);
        printf("\n1. Push (Apilar)\n");
        printf("2. Pop (Desapilar)\n");
        printf("3. Visualizar Pila\n");
        printf("0. Volver\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    if (entrada_leer_entero("Ingrese el valor a apilar: ", &valor)) {
                        if (pila_push(&pila, valor)) {
                            exito_mostrar("Valor apilado.");
                        } else {
                            error_mostrar("No se pudo apilar (memoria llena?).");
                        }
                    }
                    entrada_pausar();
                    break;
                case 2:
                    if (pila_vacia(&pila)) {
                        error_mostrar("La pila esta vacia.");
                    } else {
                        if (pila_pop(&pila, &valor)) {
                            printf("\n[EXITO] Valor desapilado: %d\n", valor);
                        } else {
                            error_mostrar("Error al desapilar.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 3:
                    mostrar_estado(&pila);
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
    pila_destruir(&pila);
}
