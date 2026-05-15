#ifndef COLA_PRIORIDAD_H
#define COLA_PRIORIDAD_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @file cola_prioridad.h
 * @brief API publica del TAD Cola con prioridad.
 *
 * Define operaciones sobre una cola enlazada donde la extraccion
 * selecciona la menor prioridad numerica (mayor prioridad logica).
 */

/** @defgroup tad_cola_prioridad TAD Cola de Prioridad
 *  @brief Cola enlazada con desencolado por prioridad minima.
 *  @{
 */

typedef struct cp_nodo CPNodo;

typedef struct {
    CPNodo *delante;
    CPNodo *atras;
    int cantidad;
} ColaPrioridad;

/** @brief Inicializa una cola de prioridad vacia.
 *  @param[out] cola Cola a inicializar.
 */
void cp_inicializar(ColaPrioridad *cola);
/** @brief Encola un valor con prioridad asociada.
 *  @param[in,out] cola Cola destino.
 *  @param[in] valor Valor a insertar.
 *  @param[in] prioridad Prioridad asociada (menor numero = mayor prioridad).
 *  @return true si se inserto; false si hay error de memoria o puntero invalido.
 */
bool cp_encolar(ColaPrioridad *cola, int valor, int prioridad);
/** @brief Desencola el elemento de mayor prioridad efectiva.
 *  @param[in,out] cola Cola de origen.
 *  @param[out] valor Valor extraido.
 *  @param[out] prioridad Prioridad extraida.
 *  @return true si se extrajo; false si la cola esta vacia o hay error.
 */
bool cp_desencolar(ColaPrioridad *cola, int *valor, int *prioridad);
/** @brief Indica si la cola esta vacia.
 *  @param[in] cola Cola a consultar.
 *  @return true si no tiene elementos.
 */
bool cp_vacia(const ColaPrioridad *cola);
/** @brief Retorna la cantidad de nodos.
 *  @param[in] cola Cola a consultar.
 *  @return Cantidad de elementos.
 */
int cp_contar(const ColaPrioridad *cola);
/** @brief Copia valor/prioridad de cada elemento.
 *  @param[in] cola Cola de origen.
 *  @param[out] valores Arreglo destino de valores.
 *  @param[out] prioridades Arreglo destino de prioridades.
 *  @param[in] capacidad Capacidad de los arreglos destino.
 *  @return Cantidad de elementos copiados.
 */
int cp_copiar_items(const ColaPrioridad *cola, int *valores, int *prioridades, int capacidad);
/** @brief Genera una representacion textual de la cola.
 *  @param[in] cola Cola de origen.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void cp_formatear(const ColaPrioridad *cola, char *destino, size_t capacidad);
/** @brief Libera todos los nodos de la cola.
 *  @param[in,out] cola Cola a vaciar/liberar.
 */
void cp_vaciar(ColaPrioridad *cola);

/** @} */

#endif
