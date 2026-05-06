#include "controllers/controlador_abb.h"
#include "tads/abb.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static void visitar_imprimir(int valor, void *contexto) {
    (void)contexto;
    printf("%d ", valor);
}

void controlador_abb_iniciar(void) {
    Abb *arbol = abb_crear();
    if (!arbol) {
        error_mostrar("No se pudo crear el arbol ABB.");
        entrada_pausar();
        return;
    }

    bool volver = false;
    int opcion;
    int valor;

    while (!volver) {
        consola_limpiar();
        consola_imprimir_titulo("ARBOL BINARIO DE BUSQUEDA - ABB");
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
                        if (abb_insertar(arbol, valor)) {
                            printf("Valor %d insertado correctamente.\n", valor);
                        } else {
                            error_mostrar("No se pudo insertar. Puede que sea un duplicado.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 2:
                    if (entrada_leer_entero("Ingrese valor a buscar: ", &valor)) {
                        if (abb_contiene(arbol, valor)) {
                            printf("El valor %d se encuentra en el arbol.\n", valor);
                        } else {
                            printf("El valor %d no existe en el arbol.\n", valor);
                        }
                    }
                    entrada_pausar();
                    break;
                case 3:
                    if (entrada_leer_entero("Ingrese valor a eliminar: ", &valor)) {
                        if (abb_eliminar(arbol, valor)) {
                            printf("Valor %d eliminado correctamente.\n", valor);
                        } else {
                            error_mostrar("No se pudo eliminar. El valor no existe o arbol vacio.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 4:
                    if (abb_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        printf("Recorrido inorden: ");
                        abb_recorrer_inorden(arbol, visitar_imprimir, NULL);
                        printf("\n");
                    }
                    entrada_pausar();
                    break;
                case 5:
                    if (abb_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        printf("Recorrido preorden: ");
                        abb_recorrer_preorden(arbol, visitar_imprimir, NULL);
                        printf("\n");
                    }
                    entrada_pausar();
                    break;
                case 6:
                    if (abb_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        printf("Recorrido postorden: ");
                        abb_recorrer_postorden(arbol, visitar_imprimir, NULL);
                        printf("\n");
                    }
                    entrada_pausar();
                    break;
                case 7:
                    if (abb_esta_vacio(arbol)) {
                        printf("El arbol esta vacio.\n");
                    } else {
                        int min, max;
                        printf("Metricas del ABB:\n");
                        printf("- Tamano (nodos): %zu\n", abb_tamano(arbol));
                        printf("- Altura: %d\n", abb_altura(arbol));
                        printf("- Nodos hoja: %zu\n", abb_contar_hojas(arbol));
                        if (abb_minimo(arbol, &min)) printf("- Valor minimo: %d\n", min);
                        if (abb_maximo(arbol, &max)) printf("- Valor maximo: %d\n", max);
                        printf("- Validacion ABB: %s\n", abb_es_valido(arbol) ? "Correcta" : "Incorrecta");
                    }
                    entrada_pausar();
                    break;
                case 8:
                    printf("Representacion grafica del ABB:\n");
                    abb_imprimir_arbol(arbol);
                    entrada_pausar();
                    break;
                case 9:
                    abb_limpiar(arbol);
                    printf("Arbol reiniciado (limpio).\n");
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

    abb_destruir(&arbol);
}
