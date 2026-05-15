#ifndef LISTA_CIRCULAR_H
#define LISTA_CIRCULAR_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @file lista_circular.h
 * @brief API publica del TAD Lista circular simplemente enlazada.
 *
 * Define operaciones de insercion, eliminacion, consulta y utilitarios
 * sobre una lista circular de enteros con punteros a cabeza y cola.
 */

/** @defgroup tad_lista_circular TAD Lista Circular
 *  @brief Operaciones de lista circular simplemente enlazada.
 *  @{
 */

typedef struct lcir_nodo LCirNodo;

typedef struct {
    LCirNodo *cabeza;
    LCirNodo *cola;
    int cantidad;
} ListaCircular;

/** @brief Inicializa la lista circular vacia.
 *  @param[out] lista Lista a inicializar.
 */
void lcir_inicializar(ListaCircular *lista);
/** @brief Inserta un valor al inicio.
 *  @param[in,out] lista Lista destino.
 *  @param[in] valor Valor a insertar.
 *  @return true si se inserto; false si hay error de memoria o puntero invalido.
 */
bool lcir_insertar_inicio(ListaCircular *lista, int valor);
/** @brief Inserta un valor al final.
 *  @param[in,out] lista Lista destino.
 *  @param[in] valor Valor a insertar.
 *  @return true si se inserto; false si hay error de memoria o puntero invalido.
 */
bool lcir_insertar_final(ListaCircular *lista, int valor);
/** @brief Busca un valor y copia posiciones de coincidencia (1-based).
 *  @param[in] lista Lista de origen.
 *  @param[in] valor Valor buscado.
 *  @param[out] destino Arreglo de posiciones (puede ser NULL si solo se desea contar).
 *  @param[in] capacidad Capacidad maxima del arreglo destino.
 *  @return Numero total de coincidencias encontradas.
 */
int lcir_buscar_posiciones(const ListaCircular *lista, int valor, int *destino, int capacidad);
/** @brief Elimina la primera ocurrencia de un valor.
 *  @param[in,out] lista Lista destino.
 *  @param[in] valor Valor a eliminar.
 *  @return true si elimino; false si no existe o el puntero es invalido.
 */
bool lcir_eliminar_primero(ListaCircular *lista, int valor);
/** @brief Invierte la direccion de la lista circular.
 *  @param[in,out] lista Lista a invertir.
 */
void lcir_invertir(ListaCircular *lista);
/** @brief Indica si la lista circular esta vacia.
 *  @param[in] lista Lista a consultar.
 *  @return true si no tiene elementos.
 */
bool lcir_vacia(const ListaCircular *lista);
/** @brief Retorna la cantidad de nodos.
 *  @param[in] lista Lista a consultar.
 *  @return Cantidad de elementos.
 */
int lcir_contar(const ListaCircular *lista);
/** @brief Copia los valores de la lista en un arreglo destino.
 *  @param[in] lista Lista de origen.
 *  @param[out] destino Arreglo destino.
 *  @param[in] capacidad Capacidad del arreglo destino.
 *  @return Cantidad de elementos copiados.
 */
int lcir_copiar_valores(const ListaCircular *lista, int *destino, int capacidad);
/** @brief Genera una representacion textual de la lista circular.
 *  @param[in] lista Lista de origen.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void lcir_formatear(const ListaCircular *lista, char *destino, size_t capacidad);
/** @brief Libera toda la memoria de la lista circular.
 *  @param[in,out] lista Lista a liberar.
 */
void lcir_destruir(ListaCircular *lista);

/** @} */

#endif
