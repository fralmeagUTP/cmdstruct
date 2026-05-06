#include "controllers/controlador_rojo_negro.h"
#include "tads/rojo_negro.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static void visitar_imprimir_rn(int valor, int nivel, int es_rojo, void *contexto) {
    (void)contexto;
    (void)nivel; // No lo imprimimos en recorridos básicos para no saturar
    printf("%d[%s] ", valor, es_rojo ? "R" : "N");
}

static void visitar_imprimir_niveles(int valor, int nivel, int es_rojo, void *contexto) {
    (void)contexto;
    printf("Nivel %d: %d[%s]\n", nivel, valor, es_rojo ? "Rojo" : "Negro");
}

void controlador_rojo_negro_iniciar(void) {
    RojoNegro *arbol = rn_crear();
    if (!arbol) {
        error_mostrar("No se pudo crear el arbol Rojo-Negro.");
        entrada_pausar();
        return;
    }

    bool volver = false;
    int opcion;
    int valor;

    while (!volver) {
        consola_limpiar();
        consola_imprimir_titulo("ARBOL ROJO-NEGRO");
        printf("1. Insertar valor\n");
        printf("2. Buscar valor\n");
        printf("3. Eliminar valor\n");
        printf("4. Recorrido inorden\n");
        printf("5. Recorrido preorden\n");
        printf("6. Recorrido postorden\n");
        printf("7. Mostrar informacion / metricas\n");
        printf("8. Mostrar arbol o representacion textual\n");
        printf("9. Reiniciar arbol\n");
        printf("0. Volver al menu de arboles\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    if (entrada_leer_entero("Ingrese valor a insertar: ", &valor)) {
                        RNResultado res = rn_insertar(arbol, valor);
                        if (res == RN_OK) {
                            printf("Valor %d insertado correctamente.\n", valor);
                        } else if (res == RN_ERROR_DUPLICADO) {
                            error_mostrar("No se pudo insertar. El valor ya existe (duplicado).");
                        } else {
                            error_mostrar("Error al insertar en el arbol Rojo-Negro.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 2:
                    if (entrada_leer_entero("Ingrese valor a buscar: ", &valor)) {
                        if (rn_contiene(arbol, valor)) {
                            printf("El valor %d se encuentra en el arbol.\n", valor);
                        } else {
                            printf("El valor %d no existe en el arbol.\n", valor);
                        }
                    }
                    entrada_pausar();
                    break;
                case 3:
                    if (entrada_leer_entero("Ingrese valor a eliminar: ", &valor)) {
                        RNResultado res = rn_eliminar(arbol, valor);
                        if (res == RN_OK) {
                            printf("Valor %d eliminado correctamente.\n", valor);
                        } else if (res == RN_ERROR_NO_EXISTE) {
                            error_mostrar("No se pudo eliminar. El valor no existe.");
                        } else {
                            error_mostrar("Error al eliminar del arbol Rojo-Negro.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 4:
                    if (rn_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        printf("Recorrido inorden: ");
                        rn_recorrer_inorden(arbol, visitar_imprimir_rn, NULL);
                        printf("\n");
                    }
                    entrada_pausar();
                    break;
                case 5:
                    if (rn_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        printf("Recorrido preorden: ");
                        rn_recorrer_preorden(arbol, visitar_imprimir_rn, NULL);
                        printf("\n");
                    }
                    entrada_pausar();
                    break;
                case 6:
                    if (rn_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        printf("Recorrido postorden: ");
                        rn_recorrer_postorden(arbol, visitar_imprimir_rn, NULL);
                        printf("\n");
                    }
                    entrada_pausar();
                    break;
                case 7:
                    if (rn_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        int min, max;
                        printf("Metricas del arbol Rojo-Negro:\n");
                        printf("- Tamano (nodos): %zu\n", rn_tamano(arbol));
                        printf("- Altura: %d\n", rn_altura(arbol));
                        printf("- Nodos hoja: %zu\n", rn_contar_hojas(arbol));
                        if (rn_minimo(arbol, &min) == RN_OK) printf("- Valor minimo: %d\n", min);
                        if (rn_maximo(arbol, &max) == RN_OK) printf("- Valor maximo: %d\n", max);
                        printf("- Validacion RN: %s\n", rn_es_valido(arbol) ? "Correcta" : "Incorrecta");
                    }
                    entrada_pausar();
                    break;
                case 8:
                    printf("Representacion grafica del arbol Rojo-Negro:\n");
                    rn_imprimir_arbol(arbol);
                    entrada_pausar();
                    break;
                case 9:
                    rn_limpiar(arbol);
                    printf("Arbol Rojo-Negro reiniciado (limpio).\n");
                    entrada_pausar();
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

    rn_destruir(arbol);
}
