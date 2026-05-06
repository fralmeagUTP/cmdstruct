#include "controllers/controlador_tabla_hash.h"
#include "tads/tabla_hash.h"
#include "ui/menu_tabla_hash.h"
#include "ui/salida_consola.h"
#include "utils/entrada.h"
#include "utils/errores.h"
#include <stdio.h>
#include <stdbool.h>

static TablaHash tabla;
static bool tabla_inicializada = false;

static void crear_tabla() {
    int capacidad;
    if (entrada_leer_entero("Ingrese la capacidad para la nueva tabla hash: ", &capacidad)) {
        if (capacidad > 0) {
            if (tabla_inicializada) {
                th_destruir(&tabla);
            }
            th_inicializar(&tabla, capacidad);
            tabla_inicializada = true;
            exito_mostrar("Tabla hash reiniciada correctamente.");
        } else {
            error_mostrar("La capacidad debe ser un numero mayor a 0.");
        }
    } else {
        error_mostrar("Entrada invalida.");
    }
}

static void insertar_clave_valor() {
    if (!tabla_inicializada) {
        error_mostrar("Debe crear la tabla hash antes de operar.");
        return;
    }

    int clave, valor;
    if (entrada_leer_entero("Ingrese la clave (numero entero): ", &clave)) {
        if (entrada_leer_entero("Ingrese el valor (numero entero): ", &valor)) {
            bool ya_existia = th_contiene(&tabla, clave);
            if (th_insertar(&tabla, clave, valor)) {
                if (ya_existia) {
                    exito_mostrar("La clave ya existia. Valor actualizado.");
                } else {
                    exito_mostrar("Clave insertada correctamente.");
                }
            } else {
                error_mostrar("Error al insertar (posible fallo de memoria).");
            }
        } else {
            error_mostrar("Entrada invalida para el valor.");
        }
    } else {
        error_mostrar("Entrada invalida para la clave.");
    }
}

static void buscar_clave() {
    if (!tabla_inicializada) {
        error_mostrar("Debe crear la tabla hash antes de operar.");
        return;
    }

    int clave, valor;
    if (entrada_leer_entero("Ingrese la clave a buscar: ", &clave)) {
        if (th_buscar(&tabla, clave, &valor)) {
            char msj[128];
            snprintf(msj, sizeof(msj), "Clave encontrada. Valor: %d.", valor);
            exito_mostrar(msj);
        } else {
            error_mostrar("La clave no existe en la tabla.");
        }
    } else {
        error_mostrar("Entrada invalida.");
    }
}

static void verificar_existencia() {
    if (!tabla_inicializada) {
        error_mostrar("Debe crear la tabla hash antes de operar.");
        return;
    }

    int clave;
    if (entrada_leer_entero("Ingrese la clave a verificar: ", &clave)) {
        if (th_contiene(&tabla, clave)) {
            exito_mostrar("La clave existe en la tabla.");
        } else {
            error_mostrar("La clave no existe en la tabla.");
        }
    } else {
        error_mostrar("Entrada invalida.");
    }
}

static void eliminar_clave() {
    if (!tabla_inicializada) {
        error_mostrar("Debe crear la tabla hash antes de operar.");
        return;
    }

    int clave;
    if (entrada_leer_entero("Ingrese la clave a eliminar: ", &clave)) {
        if (th_eliminar(&tabla, clave)) {
            exito_mostrar("Clave eliminada correctamente.");
        } else {
            error_mostrar("No se puede eliminar. La clave no existe.");
        }
    } else {
        error_mostrar("Entrada invalida.");
    }
}

static void mostrar_tabla() {
    if (!tabla_inicializada) {
        error_mostrar("Debe crear la tabla hash antes de operar.");
        return;
    }

    char buffer[4096];
    th_formatear(&tabla, buffer, sizeof(buffer));
    printf("\nContenido de la Tabla Hash:\n%s\n", buffer);
}

static void mostrar_estadisticas() {
    if (!tabla_inicializada) {
        error_mostrar("Debe crear la tabla hash antes de operar.");
        return;
    }

    char buffer[1024];
    th_formatear_estadisticas(&tabla, buffer, sizeof(buffer));
    printf("\nEstadisticas de la Tabla Hash:\n%s\n", buffer);
}

static void vaciar_tabla() {
    if (!tabla_inicializada) {
        error_mostrar("Debe crear la tabla hash antes de operar.");
        return;
    }

    th_vaciar(&tabla);
    exito_mostrar("Tabla hash vaciada correctamente.");
}

void controlador_tabla_hash_ejecutar(void) {
    bool salir = false;
    int opcion;

    while (!salir) {
        consola_limpiar();
        menu_tabla_hash_mostrar();

        if (entrada_leer_entero("Seleccione una opcion: ", &opcion)) {
            switch (opcion) {
                case 1:
                    crear_tabla();
                    break;
                case 2:
                    insertar_clave_valor();
                    break;
                case 3:
                    buscar_clave();
                    break;
                case 4:
                    verificar_existencia();
                    break;
                case 5:
                    eliminar_clave();
                    break;
                case 6:
                    mostrar_tabla();
                    break;
                case 7:
                    mostrar_estadisticas();
                    break;
                case 8:
                    vaciar_tabla();
                    break;
                case 0:
                    salir = true;
                    break;
                default:
                    error_mostrar("Opcion invalida. Intente nuevamente.");
                    break;
            }
        } else {
            error_mostrar("Entrada invalida. Por favor, ingrese un numero.");
        }

        if (!salir) {
            entrada_pausar();
        }
    }

    if (tabla_inicializada) {
        th_destruir(&tabla);
        tabla_inicializada = false;
    }
}
