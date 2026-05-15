#include "cola.h"

#include <stdio.h>
#include <stdlib.h>

struct nodo {
    int nro;
    struct nodo *sgte;
};

static Nodo *cola_crear_nodo(int valor) {
    Nodo *nuevo = (Nodo *)malloc(sizeof(Nodo));
    if (nuevo == NULL) {
        return NULL;
    }
    nuevo->nro = valor;
    nuevo->sgte = NULL;
    return nuevo;
}

/**
 * @brief Inicializa una cola poniéndola en estado vacío.
 *
 * Establece los punteros @c delante y @c atras a NULL.
 * Debe llamarse antes de usar cualquier otra función de la cola.
 *
 * @param cola Puntero a la estructura Cola a inicializar.
 *             Si es NULL la función no hace nada.
 */
void cola_inicializar(Cola *cola) {
    if (cola == NULL) {
        return;
    }
    cola->delante = NULL;
    cola->atras = NULL;
    cola->cantidad = 0;
}

/**
 * @brief Inserta un valor al final de la cola (política FIFO).
 *
 * Reserva dinámicamente un nuevo nodo con el @p valor indicado
 * y lo enlaza al final de la cola.
 *
 * @param cola  Puntero a la Cola destino.
 * @param valor Entero que se desea insertar.
 * @return @c true  si la inserción fue exitosa.
 * @return @c false si @p cola es NULL o no hay memoria disponible.
 */
bool cola_encolar(Cola *cola, int valor) {
    Nodo *aux;
    if (cola == NULL) {
        return false;
    }

    aux = cola_crear_nodo(valor);
    if (aux == NULL) {
        return false;
    }

    if (cola->delante == NULL) {
        cola->delante = aux;
    } else {
        cola->atras->sgte = aux;
    }

    cola->atras = aux;
    cola->cantidad++;
    return true;
}

/**
 * @brief Extrae el elemento del frente de la cola.
 *
 * Elimina el nodo que está en la posición @c delante y escribe
 * su valor en @p valor. Libera la memoria del nodo extraído.
 *
 * @param cola  Puntero a la Cola de origen.
 * @param valor Puntero donde se almacenará el valor extraído.
 * @return @c true  si se extrajo un elemento correctamente.
 * @return @c false si @p cola o @p valor son NULL, o la cola está vacía.
 */
bool cola_desencolar(Cola *cola, int *valor) {
    Nodo *aux;
    if (cola == NULL || cola->delante == NULL || valor == NULL) {
        return false;
    }

    aux = cola->delante;
    *valor = aux->nro;
    cola->delante = aux->sgte;
    free(aux);

    if (cola->delante == NULL) {
        cola->atras = NULL;
    }
    if (cola->cantidad > 0) {
        cola->cantidad--;
    }

    return true;
}

/**
 * @brief Elimina todos los elementos de la cola y libera su memoria.
 *
 * Recorre la cola desde el frente hasta el final, liberando cada nodo.
 * Al terminar, @c delante y @c atras quedan en NULL.
 *
 * @param cola Puntero a la Cola que se desea vaciar.
 *             Si es NULL la función no hace nada.
 */
void cola_vaciar(Cola *cola) {
    Nodo *aux;
    if (cola == NULL) {
        return;
    }

    while (cola->delante != NULL) {
        aux = cola->delante;
        cola->delante = aux->sgte;
        free(aux);
    }

    cola->atras = NULL;
    cola->cantidad = 0;
}

/**
 * @brief Indica si la cola no contiene elementos.
 *
 * @param cola Puntero constante a la Cola a consultar.
 * @return @c true  si @p cola es NULL o no tiene nodos.
 * @return @c false si contiene al menos un elemento.
 */
bool cola_vacia(const Cola *cola) {
    return cola == NULL || cola->cantidad == 0;
}

/**
 * @brief Cuenta el número de elementos en la cola.
 *
 * @param cola Puntero constante a la Cola.
 * @return Número de nodos presentes, o 0 si @p cola es NULL.
 *
 * @note Complejidad temporal: O(1).
 */
int cola_contar(const Cola *cola) {
    if (cola == NULL) {
        return 0;
    }
    return cola->cantidad;
}

/**
 * @brief Copia los valores de la cola en un arreglo externo.
 *
 * Recorre la cola de frente a fondo copiando cada valor en @p destino.
 * Se copian como máximo @p capacidad elementos.
 *
 * @param cola      Puntero constante a la Cola de origen.
 * @param destino   Arreglo donde se almacenarán los valores copiados.
 * @param capacidad Tamaño máximo del arreglo @p destino.
 * @return Número de elementos efectivamente copiados,
 *         o 0 si algún parámetro es inválido.
 */
int cola_copiar_valores(const Cola *cola, int *destino, int capacidad) {
    int usados = 0;
    Nodo *actual;

    if (cola == NULL || destino == NULL || capacidad <= 0) {
        return 0;
    }

    actual = cola->delante;
    while (actual != NULL && usados < capacidad) {
        destino[usados] = actual->nro;
        usados++;
        actual = actual->sgte;
    }

    return usados;
}

/**
 * @brief Genera una representación textual de la cola.
 *
 * Escribe en @p destino una cadena con el formato:
 * @code
 * Frente -> v1 | v2 | ... | vN <- Final
 * @endcode
 * Si la cola está vacía escribe @c "Cola vacia".
 *
 * @param cola      Puntero constante a la Cola a representar.
 * @param destino   Buffer de caracteres donde se escribirá el resultado.
 * @param capacidad Tamaño en bytes del buffer @p destino.
 *                  Si es 0 o @p destino es NULL la función no hace nada.
 */
void cola_formatear(const Cola *cola, char *destino, size_t capacidad) {
    Nodo *actual;
    size_t usado = 0;
    int escritos;

    if (destino == NULL || capacidad == 0) {
        return;
    }

    destino[0] = '\0';

    if (cola == NULL || cola->delante == NULL) {
        snprintf(destino, capacidad, "Cola vacia");
        return;
    }

    actual = cola->delante;
    escritos = snprintf(destino, capacidad, "Frente -> ");
    if (escritos < 0) {
        return;
    }
    usado = (size_t)escritos;

    while (actual != NULL && usado < capacidad) {
        escritos = snprintf(destino + usado, capacidad - usado, "%d", actual->nro);
        if (escritos < 0) {
            return;
        }
        usado += (size_t)escritos;

        actual = actual->sgte;
        if (actual != NULL && usado < capacidad) {
            escritos = snprintf(destino + usado, capacidad - usado, " | ");
            if (escritos < 0) {
                return;
            }
            usado += (size_t)escritos;
        }
    }

    if (usado < capacidad) {
        snprintf(destino + usado, capacidad - usado, " <- Final");
    }
}
