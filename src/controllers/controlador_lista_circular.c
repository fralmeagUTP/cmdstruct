#include "controllers/controlador_lista_circular.h"
#include "tads/lista_circular.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static void mostrar_estado(const ListaCircular *lista) {
    char buffer[1024];
    lcir_formatear(lista, buffer, sizeof(buffer));
    printf("\nEstado actual de la lista circular:\n%s\n", buffer);
}

void controlador_lista_circular_iniciar(void) {
    ListaCircular lista;
    lcir_inicializar(&lista);
    bool salir = false;
    int opcion, valor;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("OPERACIONES Lista Circular");
        mostrar_estado(&lista);
        printf("\n1. Insertar inicio\n");
        printf("2. Insertar final\n");
        printf("3. Buscar posiciones\n");
        printf("4. Eliminar primer valor\n");
        printf("5. Invertir lista\n");
        printf("6. Visualizar Lista Circular\n");
        printf("0. Volver\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    if (entrada_leer_entero("Valor a insertar: ", &valor)) {
                        if (lcir_insertar_inicio(&lista, valor)) exito_mostrar("Insertado.");
                        else error_mostrar("Error al insertar.");
                    }
                    entrada_pausar();
                    break;
                case 2:
                    if (entrada_leer_entero("Valor a insertar: ", &valor)) {
                        if (lcir_insertar_final(&lista, valor)) exito_mostrar("Insertado.");
                        else error_mostrar("Error al insertar.");
                    }
                    entrada_pausar();
                    break;
                case 3:
                    if (entrada_leer_entero("Valor a buscar: ", &valor)) {
                        int pos_arr[100];
                        int count = lcir_buscar_posiciones(&lista, valor, pos_arr, 100);
                        if (count > 0) {
                            printf("\nSe encontro en %d posiciones: ", count);
                            for (int i = 0; i < count; i++) printf("%d ", pos_arr[i]);
                            printf("\n");
                        } else {
                            error_mostrar("Valor no encontrado.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 4:
                    if (entrada_leer_entero("Valor a eliminar: ", &valor)) {
                        if (lcir_eliminar_primero(&lista, valor)) exito_mostrar("Eliminado.");
                        else error_mostrar("Valor no encontrado.");
                    }
                    entrada_pausar();
                    break;
                case 5:
                    lcir_invertir(&lista);
                    exito_mostrar("Lista invertida.");
                    entrada_pausar();
                    break;
                case 6:
                    mostrar_estado(&lista);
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
    lcir_destruir(&lista);
}
