#ifndef LISTA_H
#define LISTA_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @file lista.h
 * @brief API publica del TAD Lista enlazada simple.
 *
 * Define operaciones de insercion, eliminacion, consulta y utilitarios
 * sobre una lista enlazada simple de enteros.
 */

/** @defgroup tad_lista TAD Lista Enlazada
 *  @brief Operaciones de lista enlazada simple.
 *  @{
 */

typedef struct nodo Nodo;

typedef struct {
    Nodo *cabeza;
    int cantidad;
} Lista;

/** @brief Inicializa una lista vacia.
 *  @param[out] lista Lista a inicializar.
 */
void lista_inicializar(Lista *lista);
/** @brief Inserta un valor al inicio.
 *  @param[in,out] lista Lista destino.
 *  @param[in] valor Valor a insertar.
 *  @return true si se inserto; false si hay error de memoria o puntero invalido.
 */
bool lista_insertar_inicio(Lista *lista, int valor);
/** @brief Inserta un valor al final.
 *  @param[in,out] lista Lista destino.
 *  @param[in] valor Valor a insertar.
 *  @return true si se inserto; false si hay error de memoria o puntero invalido.
 */
bool lista_insertar_final(Lista *lista, int valor);
/** @brief Inserta un valor en una posicion exacta (1-based).
 *  @param[in,out] lista Lista destino.
 *  @param[in] valor Valor a insertar.
 *  @param[in] pos Posicion 1-based.
 *  @return true si se inserto; false si la posicion no es valida o hay error.
 */
bool lista_insertar_posicion(Lista *lista, int valor, int pos);
/** @brief Busca un valor y copia posiciones de coincidencia.
 *  @param[in] lista Lista de origen.
 *  @param[in] valor Valor buscado.
 *  @param[out] destino Arreglo de posiciones (puede ser NULL si solo se desea contar).
 *  @param[in] capacidad Capacidad maxima del arreglo destino.
 *  @return Numero total de coincidencias encontradas.
 */
int lista_buscar_posiciones(const Lista *lista, int valor, int *destino, int capacidad);
/** @brief Elimina la primera ocurrencia de un valor.
 *  @param[in,out] lista Lista destino.
 *  @param[in] valor Valor a eliminar.
 *  @return true si elimino; false si no existe o el puntero es invalido.
 */
bool lista_eliminar_primero(Lista *lista, int valor);
/** @brief Elimina todas las ocurrencias de un valor.
 *  @param[in,out] lista Lista destino.
 *  @param[in] valor Valor a eliminar.
 *  @return Cantidad de elementos eliminados.
 */
int lista_eliminar_todos(Lista *lista, int valor);
/** @brief Invierte el orden de los nodos.
 *  @param[in,out] lista Lista a invertir.
 */
void lista_invertir(Lista *lista);
/** @brief Calcula el promedio de la lista.
 *  @param[in] lista Lista de origen.
 *  @param[out] resultado Promedio calculado.
 *  @return true si se pudo calcular; false si la lista es vacia o hay error.
 */
bool lista_promedio(const Lista *lista, float *resultado);
/** @brief Obtiene el mayor valor de la lista.
 *  @param[in] lista Lista de origen.
 *  @param[out] resultado Mayor valor encontrado.
 *  @return true si existe al menos un elemento; false en caso contrario.
 */
bool lista_mayor(const Lista *lista, int *resultado);
/** @brief Verifica si la lista esta en orden ascendente.
 *  @param[in] lista Lista a verificar.
 *  @return true si esta ordenada no decreciente; false si no lo esta.
 */
bool lista_orden_asc(const Lista *lista);
/** @brief Indica si la lista esta vacia.
 *  @param[in] lista Lista a consultar.
 *  @return true si no tiene elementos.
 */
bool lista_vacia(const Lista *lista);
/** @brief Retorna la cantidad de nodos.
 *  @param[in] lista Lista a consultar.
 *  @return Cantidad de elementos.
 */
int lista_contar(const Lista *lista);
/** @brief Copia valores de la lista en un arreglo destino.
 *  @param[in] lista Lista de origen.
 *  @param[out] destino Arreglo destino.
 *  @param[in] capacidad Capacidad del arreglo destino.
 *  @return Cantidad de elementos copiados.
 */
int lista_copiar_valores(const Lista *lista, int *destino, int capacidad);
/** @brief Genera una representacion textual de la lista.
 *  @param[in] lista Lista de origen.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void lista_formatear(const Lista *lista, char *destino, size_t capacidad);
/** @brief Libera toda la memoria de la lista.
 *  @param[in,out] lista Lista a liberar.
 */
void lista_destruir(Lista *lista);

/** @} */

#endif
