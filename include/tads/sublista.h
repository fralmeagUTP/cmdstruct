#ifndef SUBLISTA_H
#define SUBLISTA_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @file sublista.h
 * @brief API publica del TAD Sublista padre-hijos.
 *
 * Define una estructura de lista principal de nodos padre, donde cada
 * padre contiene una sublista enlazada de nodos hijo.
 */

/** @defgroup tad_sublista TAD Sublista
 *  @brief Lista de padres con sublistas de hijos.
 *  @{
 */

/* El elemento "hijo" */
typedef struct sublista {
    int nro;
    struct sublista *sgte;
} Sublista;

/* El elemento "padre" */
typedef struct nodo {
    int nro;
    struct nodo *sgte;
    Sublista *sub; /* Puntero al inicio de la sublista */
} Nodo;

/** @brief Inicializa la lista de nodos padre.
 *  @param[out] lista Doble puntero a la lista principal.
 */
void sublista_inicializar(Nodo **lista);
/** @brief Inserta un nodo padre al final.
 *  @param[in,out] lista Lista principal de padres.
 *  @param[in] valor_padre Valor del nuevo padre.
 *  @return Puntero al nuevo padre, o NULL si falla memoria/parametro.
 */
Nodo *sublista_insertar_padre_final(Nodo **lista, int valor_padre);
/** @brief Busca un nodo padre por valor.
 *  @param[in] lista Lista principal de padres.
 *  @param[in] valor_padre Valor buscado.
 *  @return Puntero al padre encontrado, o NULL si no existe.
 */
Nodo *sublista_buscar_padre(Nodo *lista, int valor_padre);
/** @brief Elimina la primera ocurrencia de un padre por valor.
 *  @param[in,out] lista Lista principal de padres.
 *  @param[in] valor_padre Valor a eliminar.
 *  @return true si elimino; false si no existe o hay error.
 */
bool sublista_eliminar_padre_primero(Nodo **lista, int valor_padre);
/** @brief Cuenta nodos padre.
 *  @param[in] lista Lista principal.
 *  @return Cantidad de padres.
 */
int sublista_contar_padres(const Nodo *lista);

/** @brief Inserta un nodo hijo al final de la sublista de un padre.
 *  @param[in,out] padre Nodo padre.
 *  @param[in] valor_hijo Valor del nuevo hijo.
 *  @return true si se inserto; false si hay error.
 */
bool sublista_insertar_hijo_final(Nodo *padre, int valor_hijo);
/** @brief Busca un nodo hijo por valor en una sublista.
 *  @param[in] lista_hijos Sublista de hijos.
 *  @param[in] valor_hijo Valor buscado.
 *  @return Puntero al hijo encontrado, o NULL si no existe.
 */
Sublista *sublista_buscar_hijo(Sublista *lista_hijos, int valor_hijo);
/** @brief Elimina la primera ocurrencia de un hijo en la sublista de un padre.
 *  @param[in,out] padre Nodo padre.
 *  @param[in] valor_hijo Valor a eliminar.
 *  @return true si elimino; false si no existe o hay error.
 */
bool sublista_eliminar_hijo_primero(Nodo *padre, int valor_hijo);
/** @brief Cuenta nodos hijo de un padre.
 *  @param[in] padre Nodo padre.
 *  @return Cantidad de hijos.
 */
int sublista_contar_hijos(const Nodo *padre);
/** @brief Copia los valores de la sublista de un padre.
 *  @param[in] padre Nodo padre.
 *  @param[out] destino Arreglo destino.
 *  @param[in] capacidad Capacidad del arreglo destino.
 *  @return Cantidad de hijos copiados.
 */
int sublista_copiar_hijos(const Nodo *padre, int *destino, int capacidad);

/** @brief Genera representacion textual de toda la estructura padre->sublista.
 *  @param[in] lista Lista principal de padres.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void sublista_formatear(const Nodo *lista, char *destino, size_t capacidad);
/** @brief Libera por completo toda la estructura (padres e hijos).
 *  @param[in,out] lista Doble puntero a la lista principal.
 */
void sublista_destruir(Nodo **lista);

/** @} */

#endif
