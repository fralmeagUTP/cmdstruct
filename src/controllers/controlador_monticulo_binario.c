#include "controllers/controlador_monticulo_binario.h"
#include "tads/monticulo_binario.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

static void imprimir_menu() {
    consola_imprimir_titulo("MONTICULO BINARIO");
    printf("1. Crear o reiniciar monticulo\n");
    printf("2. Insertar valor\n");
    printf("3. Consultar raiz\n");
    printf("4. Extraer raiz\n");
    printf("5. Eliminar valor o posicion\n");
    printf("6. Construir monticulo desde valores\n");
    printf("7. Mostrar arreglo interno\n");
    printf("8. Mostrar representacion textual\n");
    printf("9. Mostrar informacion / metricas\n");
    printf("0. Volver al menu de arboles\n");
}

void controlador_monticulo_binario_ejecutar(void) {
    MonticuloBinario m;
    // Inicializar por defecto como Min-Heap
    monticulo_inicializar(&m, MONTICULO_MIN, 10);
    
    bool salir = false;
    int opcion;
    int valor;
    int resultado;
    char buffer[1024];

    while (!salir) {
        consola_limpiar();
        imprimir_menu();

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1: {
                    int tipo_op;
                    printf("Tipo de monticulo:\n");
                    printf("1. Min-Heap\n");
                    printf("2. Max-Heap\n");
                    if (entrada_leer_entero("Seleccione una opcion: ", &tipo_op)) {
                        TipoMonticulo tipo = (tipo_op == 2) ? MONTICULO_MAX : MONTICULO_MIN;
                        int cap;
                        if (entrada_leer_entero("Capacidad inicial (ej. 10): ", &cap)) {
                            monticulo_destruir(&m);
                            monticulo_inicializar(&m, tipo, cap);
                            exito_mostrar("Monticulo inicializado correctamente.");
                        }
                    } else {
                        error_mostrar("Entrada invalida.");
                    }
                    entrada_pausar();
                    break;
                }
                case 2:
                    if (entrada_leer_entero("Ingrese el valor a insertar: ", &valor)) {
                        if (monticulo_insertar(&m, valor)) {
                            exito_mostrar("Valor insertado exitosamente.");
                        } else {
                            error_mostrar("Error al insertar el valor. Posible falta de memoria.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 3:
                    if (monticulo_raiz(&m, &resultado)) {
                        printf("\nLa raiz actual es: %d\n", resultado);
                    } else {
                        error_mostrar("El monticulo esta vacio.");
                    }
                    entrada_pausar();
                    break;
                case 4:
                    if (monticulo_extraer_raiz(&m, &resultado)) {
                        printf("\nRaiz extraida: %d\n", resultado);
                    } else {
                        error_mostrar("El monticulo esta vacio.");
                    }
                    entrada_pausar();
                    break;
                case 5:
                    if (entrada_leer_entero("Ingrese el valor a eliminar: ", &valor)) {
                        if (monticulo_eliminar_valor(&m, valor)) {
                            exito_mostrar("Valor eliminado exitosamente.");
                        } else {
                            error_mostrar("Valor no encontrado o monticulo vacio.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 6: {
                    int cantidad;
                    if (entrada_leer_entero("Cuantos valores desea ingresar?: ", &cantidad) && cantidad > 0) {
                        int *arreglo_temp = (int *)malloc(sizeof(int) * cantidad);
                        if (arreglo_temp) {
                            bool ok = true;
                            for (int i = 0; i < cantidad; i++) {
                                printf("Valor [%d]: ", i + 1);
                                if (!entrada_leer_entero("", &arreglo_temp[i])) {
                                    ok = false;
                                    break;
                                }
                            }
                            if (ok && monticulo_construir(&m, arreglo_temp, cantidad)) {
                                exito_mostrar("Monticulo construido exitosamente.");
                            } else {
                                error_mostrar("Error en la construccion o entrada cancelada.");
                            }
                            free(arreglo_temp);
                        } else {
                            error_mostrar("Error de memoria.");
                        }
                    } else {
                        error_mostrar("Cantidad invalida.");
                    }
                    entrada_pausar();
                    break;
                }
                case 7:
                    monticulo_formatear_arreglo(&m, buffer, sizeof(buffer));
                    printf("\nArreglo interno:\n%s\n", buffer);
                    entrada_pausar();
                    break;
                case 8:
                    monticulo_formatear_arbol(&m, buffer, sizeof(buffer));
                    printf("\nRepresentacion del arbol:\n%s\n", buffer);
                    entrada_pausar();
                    break;
                case 9:
                    printf("\n--- Metricas del Monticulo ---\n");
                    printf("Tipo: %s\n", (m.tipo == MONTICULO_MIN) ? "Min-Heap" : "Max-Heap");
                    printf("Cantidad de elementos: %d\n", monticulo_cantidad(&m));
                    printf("Capacidad total reservada: %d\n", monticulo_capacidad(&m));
                    printf("Estado vacio: %s\n", monticulo_vacio(&m) ? "Si" : "No");
                    printf("------------------------------\n");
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
            error_mostrar("Opcion invalida.");
            entrada_pausar();
        }
    }
    
    // Al salir, liberamos memoria
    monticulo_destruir(&m);
}
