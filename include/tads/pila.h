#ifndef PILA_H
#define PILA_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @file pila.h
 * @brief API publica del TAD Pila LIFO.
 *
 * Define operaciones de insercion/extraccion y utilitarios sobre una
 * pila de enteros implementada con lista enlazada simple.
 */

/** @defgroup tad_pila TAD Pila
 *  @brief Operaciones de pila LIFO.
 *  @{
 */

typedef struct nodo Nodo;

typedef struct {
    Nodo *tope;
    int cantidad;
} Pila;

/** @brief Inicializa una pila vacia.
 *  @param[out] pila Pila a inicializar.
 */
void pila_inicializar(Pila *pila);
/** @brief Inserta un valor en el tope de la pila.
 *  @param[in,out] pila Pila destino.
 *  @param[in] valor Valor a insertar.
 *  @return true si se inserto; false si hay error de memoria o puntero invalido.
 */
bool pila_push(Pila *pila, int valor);
/** @brief Extrae el valor del tope.
 *  @param[in,out] pila Pila de origen.
 *  @param[out] valor Valor extraido.
 *  @return true si se extrajo; false si la pila esta vacia o hay error.
 */
bool pila_pop(Pila *pila, int *valor);
/** @brief Libera todos los nodos de la pila.
 *  @param[in,out] pila Pila a liberar.
 */
void pila_destruir(Pila *pila);
/** @brief Retorna la cantidad de nodos.
 *  @param[in] pila Pila a consultar.
 *  @return Cantidad de elementos.
 */
int pila_contar(const Pila *pila);
/** @brief Indica si la pila esta vacia.
 *  @param[in] pila Pila a consultar.
 *  @return true si no tiene elementos.
 */
bool pila_vacia(const Pila *pila);
/** @brief Copia los valores de la pila en un arreglo destino.
 *  @param[in] pila Pila de origen.
 *  @param[out] destino Arreglo destino.
 *  @param[in] capacidad Capacidad del arreglo destino.
 *  @return Cantidad de elementos copiados.
 */
int pila_copiar_valores(const Pila *pila, int *destino, int capacidad);
/** @brief Genera una representacion textual de la pila.
 *  @param[in] pila Pila de origen.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void pila_formatear(const Pila *pila, char *destino, size_t capacidad);

/** @} */

#endif
