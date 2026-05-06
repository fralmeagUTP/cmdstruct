#include "controllers/controlador_avl.h"
#include "tads/avl.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static void visitar_imprimir(int valor, void *contexto) {
    (void)contexto;
    printf("%d ", valor);
}

void controlador_avl_iniciar(void) {
    Avl *arbol = avl_crear();
    if (!arbol) {
        error_mostrar("No se pudo crear el arbol AVL.");
        entrada_pausar();
        return;
    }

    bool volver = false;
    int opcion;
    int valor;

    while (!volver) {
        consola_limpiar();
        consola_imprimir_titulo("ARBOL AVL");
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
                        AvlResultado res = avl_insertar(arbol, valor);
                        if (res == AVL_OK) {
                            printf("Valor %d insertado correctamente.\n", valor);
                        } else if (res == AVL_ERROR_DUPLICADO) {
                            error_mostrar("No se pudo insertar. El valor ya existe (duplicado).");
                        } else {
                            error_mostrar("Error al insertar en el arbol AVL.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 2:
                    if (entrada_leer_entero("Ingrese valor a buscar: ", &valor)) {
                        if (avl_contiene(arbol, valor)) {
                            printf("El valor %d se encuentra en el arbol.\n", valor);
                            int balance;
                            if (avl_factor_equilibrio(arbol, valor, &balance) == AVL_OK) {
                                printf("Su factor de equilibrio es: %d\n", balance);
                            }
                        } else {
                            printf("El valor %d no existe en el arbol.\n", valor);
                        }
                    }
                    entrada_pausar();
                    break;
                case 3:
                    if (entrada_leer_entero("Ingrese valor a eliminar: ", &valor)) {
                        AvlResultado res = avl_eliminar(arbol, valor);
                        if (res == AVL_OK) {
                            printf("Valor %d eliminado correctamente.\n", valor);
                        } else if (res == AVL_ERROR_NO_EXISTE) {
                            error_mostrar("No se pudo eliminar. El valor no existe.");
                        } else {
                            error_mostrar("Error al eliminar del arbol AVL.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 4:
                    if (avl_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        printf("Recorrido inorden: ");
                        avl_recorrer_inorden(arbol, visitar_imprimir, NULL);
                        printf("\n");
                    }
                    entrada_pausar();
                    break;
                case 5:
                    if (avl_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        printf("Recorrido preorden: ");
                        avl_recorrer_preorden(arbol, visitar_imprimir, NULL);
                        printf("\n");
                    }
                    entrada_pausar();
                    break;
                case 6:
                    if (avl_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        printf("Recorrido postorden: ");
                        avl_recorrer_postorden(arbol, visitar_imprimir, NULL);
                        printf("\n");
                    }
                    entrada_pausar();
                    break;
                case 7:
                    if (avl_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        int min, max;
                        printf("Metricas del AVL:\n");
                        printf("- Tamano (nodos): %zu\n", avl_tamano(arbol));
                        printf("- Altura: %d\n", avl_altura(arbol));
                        printf("- Nodos hoja: %zu\n", avl_contar_hojas(arbol));
                        if (avl_minimo(arbol, &min) == AVL_OK) printf("- Valor minimo: %d\n", min);
                        if (avl_maximo(arbol, &max) == AVL_OK) printf("- Valor maximo: %d\n", max);
                        printf("- Validacion AVL: %s\n", avl_es_valido(arbol) ? "Correcta" : "Incorrecta");
                    }
                    entrada_pausar();
                    break;
                case 8:
                    printf("Representacion grafica del AVL:\n");
                    avl_imprimir_arbol(arbol);
                    entrada_pausar();
                    break;
                case 9:
                    avl_vaciar(arbol);
                    printf("Arbol AVL reiniciado (vaciado).\n");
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

    avl_destruir(arbol);
}
