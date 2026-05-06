#include "controllers/controlador_lista.h"
#include "tads/lista.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static void mostrar_estado(const Lista *lista) {
    char buffer[1024];
    lista_formatear(lista, buffer, sizeof(buffer));
    printf("\nEstado actual de la lista:\n%s\n", buffer);
}

void controlador_lista_iniciar(void) {
    Lista lista;
    lista_inicializar(&lista);
    bool salir = false;
    int opcion, valor, pos;
    float promedio;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("OPERACIONES Lista Simple");
        mostrar_estado(&lista);
        printf("\n1. Insertar inicio\n");
        printf("2. Insertar final\n");
        printf("3. Insertar en posicion\n");
        printf("4. Buscar posiciones\n");
        printf("5. Eliminar primer valor\n");
        printf("6. Eliminar todos los valores\n");
        printf("7. Invertir lista\n");
        printf("8. Promedio\n");
        printf("9. Mayor\n");
        printf("10. Visualizar Lista\n");
        printf("0. Volver\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    if (entrada_leer_entero("Valor a insertar: ", &valor)) {
                        if (lista_insertar_inicio(&lista, valor)) exito_mostrar("Insertado.");
                        else error_mostrar("Error al insertar.");
                    }
                    entrada_pausar();
                    break;
                case 2:
                    if (entrada_leer_entero("Valor a insertar: ", &valor)) {
                        if (lista_insertar_final(&lista, valor)) exito_mostrar("Insertado.");
                        else error_mostrar("Error al insertar.");
                    }
                    entrada_pausar();
                    break;
                case 3:
                    if (entrada_leer_entero("Valor a insertar: ", &valor) && entrada_leer_entero("Posicion: ", &pos)) {
                        if (lista_insertar_posicion(&lista, valor, pos)) exito_mostrar("Insertado.");
                        else error_mostrar("La posicion no existe o error de memoria.");
                    }
                    entrada_pausar();
                    break;
                case 4:
                    if (entrada_leer_entero("Valor a buscar: ", &valor)) {
                        int pos_arr[100];
                        int count = lista_buscar_posiciones(&lista, valor, pos_arr, 100);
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
                case 5:
                    if (entrada_leer_entero("Valor a eliminar: ", &valor)) {
                        if (lista_eliminar_primero(&lista, valor)) exito_mostrar("Eliminado.");
                        else error_mostrar("Valor no encontrado.");
                    }
                    entrada_pausar();
                    break;
                case 6:
                    if (entrada_leer_entero("Valor a eliminar: ", &valor)) {
                        int count = lista_eliminar_todos(&lista, valor);
                        printf("\nSe eliminaron %d ocurrencias.\n", count);
                    }
                    entrada_pausar();
                    break;
                case 7:
                    lista_invertir(&lista);
                    exito_mostrar("Lista invertida.");
                    entrada_pausar();
                    break;
                case 8:
                    if (lista_promedio(&lista, &promedio)) {
                        printf("\nPromedio: %.2f\n", promedio);
                    } else {
                        error_mostrar("La lista esta vacia.");
                    }
                    entrada_pausar();
                    break;
                case 9:
                    if (lista_mayor(&lista, &valor)) {
                        printf("\nMayor: %d\n", valor);
                    } else {
                        error_mostrar("La lista esta vacia.");
                    }
                    entrada_pausar();
                    break;
                case 10:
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
    lista_destruir(&lista);
}
