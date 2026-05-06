#include "controllers/controlador_sublista.h"
#include "tads/sublista.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static void mostrar_estado(Nodo *lista) {
    char buffer[2048];
    sublista_formatear(lista, buffer, sizeof(buffer));
    printf("\nEstado actual de la sublista:\n%s\n", buffer);
}

void controlador_sublista_iniciar(void) {
    Nodo *lista = NULL;
    sublista_inicializar(&lista);
    bool salir = false;
    int opcion, valor_padre, valor_hijo;

    while (!salir) {
        consola_limpiar();
        consola_imprimir_titulo("OPERACIONES Sublista");
        mostrar_estado(lista);
        printf("\n1. Insertar padre final\n");
        printf("2. Eliminar padre (primer coincidencia)\n");
        printf("3. Insertar hijo final en padre\n");
        printf("4. Eliminar hijo de padre\n");
        printf("5. Buscar padre\n");
        printf("6. Visualizar Sublista\n");
        printf("0. Volver\n");

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    if (entrada_leer_entero("Valor padre a insertar: ", &valor_padre)) {
                        if (sublista_insertar_padre_final(&lista, valor_padre)) exito_mostrar("Padre insertado.");
                        else error_mostrar("Error al insertar padre.");
                    }
                    entrada_pausar();
                    break;
                case 2:
                    if (entrada_leer_entero("Valor padre a eliminar: ", &valor_padre)) {
                        if (sublista_eliminar_padre_primero(&lista, valor_padre)) exito_mostrar("Padre eliminado.");
                        else error_mostrar("Padre no encontrado.");
                    }
                    entrada_pausar();
                    break;
                case 3:
                    if (entrada_leer_entero("Valor padre: ", &valor_padre) && entrada_leer_entero("Valor hijo: ", &valor_hijo)) {
                        Nodo *padre = sublista_buscar_padre(lista, valor_padre);
                        if (padre) {
                            if (sublista_insertar_hijo_final(padre, valor_hijo)) exito_mostrar("Hijo insertado.");
                            else error_mostrar("Error al insertar hijo.");
                        } else {
                            error_mostrar("Padre no encontrado.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 4:
                    if (entrada_leer_entero("Valor padre: ", &valor_padre) && entrada_leer_entero("Valor hijo: ", &valor_hijo)) {
                        Nodo *padre = sublista_buscar_padre(lista, valor_padre);
                        if (padre) {
                            if (sublista_eliminar_hijo_primero(padre, valor_hijo)) exito_mostrar("Hijo eliminado.");
                            else error_mostrar("Hijo no encontrado en ese padre.");
                        } else {
                            error_mostrar("Padre no encontrado.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 5:
                    if (entrada_leer_entero("Valor padre a buscar: ", &valor_padre)) {
                        Nodo *padre = sublista_buscar_padre(lista, valor_padre);
                        if (padre) {
                            int hijos[100];
                            int count = sublista_copiar_hijos(padre, hijos, 100);
                            printf("\nPadre encontrado. Tiene %d hijos: ", count);
                            for (int i = 0; i < count; i++) printf("%d ", hijos[i]);
                            printf("\n");
                        } else {
                            error_mostrar("Padre no encontrado.");
                        }
                    }
                    entrada_pausar();
                    break;
                case 6:
                    mostrar_estado(lista);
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
    sublista_destruir(&lista);
}
