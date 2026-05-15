#ifndef COLA_H
#define COLA_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @file cola.h
 * @brief API publica del TAD Cola FIFO.
 *
 * Define operaciones de insercion/extraccion y utilitarios sobre una
 * cola de enteros implementada con lista enlazada.
 */

/** @defgroup tad_cola TAD Cola
 *  @brief Operaciones de cola FIFO.
 *  @{
 */

typedef struct nodo Nodo;

typedef struct {
    Nodo *delante;
    Nodo *atras;
    int cantidad;
} Cola;

/** @brief Inicializa una cola vacia.
 *  @param[out] cola Cola a inicializar.
 */
void cola_inicializar(Cola *cola);
/** @brief Inserta un valor al final de la cola.
 *  @param[in,out] cola Cola destino.
 *  @param[in] valor Valor a insertar.
 *  @return true si se inserto; false si hay error de memoria o puntero invalido.
 */
bool cola_encolar(Cola *cola, int valor);
/** @brief Extrae el valor del frente.
 *  @param[in,out] cola Cola de origen.
 *  @param[out] valor Valor extraido.
 *  @return true si se extrajo; false si la cola esta vacia o hay error.
 */
bool cola_desencolar(Cola *cola, int *valor);
/** @brief Elimina todos los elementos de la cola.
 *  @param[in,out] cola Cola a vaciar.
 */
void cola_vaciar(Cola *cola);
/** @brief Indica si la cola esta vacia.
 *  @param[in] cola Cola a consultar.
 *  @return true si no tiene elementos.
 */
bool cola_vacia(const Cola *cola);
/** @brief Retorna la cantidad de nodos.
 *  @param[in] cola Cola a consultar.
 *  @return Cantidad de elementos.
 */
int cola_contar(const Cola *cola);
/** @brief Copia los valores de la cola en un arreglo destino.
 *  @param[in] cola Cola de origen.
 *  @param[out] destino Arreglo destino.
 *  @param[in] capacidad Capacidad del arreglo destino.
 *  @return Cantidad de elementos copiados.
 */
int cola_copiar_valores(const Cola *cola, int *destino, int capacidad);
/** @brief Genera una representacion textual de la cola.
 *  @param[in] cola Cola de origen.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void cola_formatear(const Cola *cola, char *destino, size_t capacidad);

/** @} */

#endif
