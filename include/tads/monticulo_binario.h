#ifndef MONTICULO_BINARIO_H
#define MONTICULO_BINARIO_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @file monticulo_binario.h
 * @brief API publica del TAD Monticulo Binario (min-heap y max-heap).
 *
 * Define operaciones de construccion, insercion, extraccion y consulta
 * sobre un monticulo de enteros soportado por arreglo dinamico.
 */

/** @defgroup tad_monticulo_binario TAD Monticulo Binario
 *  @brief Operaciones de min-heap y max-heap.
 *  @{
 */

/** @brief Tipo de prioridad del monticulo. */
typedef enum {
    MONTICULO_MIN, /**< Menor valor tiene mayor prioridad. */
    MONTICULO_MAX  /**< Mayor valor tiene mayor prioridad. */
} TipoMonticulo;

/** @brief Estructura publica del monticulo binario. */
typedef struct {
    int *datos;          /**< Arreglo interno de almacenamiento. */
    int cantidad;        /**< Cantidad actual de elementos. */
    int capacidad;       /**< Capacidad reservada del arreglo interno. */
    TipoMonticulo tipo;  /**< Politica de prioridad (min o max). */
} MonticuloBinario;

/** @brief Inicializa un monticulo vacio.
 *  @param[out] m Monticulo a inicializar.
 *  @param[in] tipo Tipo de monticulo (min/max).
 *  @param[in] capacidad_inicial Capacidad inicial deseada.
 */
void monticulo_inicializar(MonticuloBinario *m, TipoMonticulo tipo, int capacidad_inicial);

/** @brief Inserta un valor en el monticulo.
 *  @param[in,out] m Monticulo destino.
 *  @param[in] valor Valor a insertar.
 *  @return true si se inserto; false si hay error de memoria o puntero invalido.
 */
bool monticulo_insertar(MonticuloBinario *m, int valor);

/** @brief Consulta la raiz del monticulo sin extraerla.
 *  @param[in] m Monticulo de origen.
 *  @param[out] resultado Valor de la raiz.
 *  @return true si existe raiz; false si el monticulo esta vacio o hay error.
 */
bool monticulo_raiz(const MonticuloBinario *m, int *resultado);

/** @brief Extrae la raiz del monticulo.
 *  @param[in,out] m Monticulo de origen.
 *  @param[out] resultado Valor extraido.
 *  @return true si se extrajo; false si el monticulo esta vacio o hay error.
 */
bool monticulo_extraer_raiz(MonticuloBinario *m, int *resultado);

/** @brief Elimina una ocurrencia de un valor dentro del monticulo.
 *  @param[in,out] m Monticulo de origen.
 *  @param[in] valor Valor a eliminar.
 *  @return true si se elimino; false si no existe o hay error.
 */
bool monticulo_eliminar_valor(MonticuloBinario *m, int valor);

/** @brief Indica si el monticulo esta vacio.
 *  @param[in] m Monticulo a consultar.
 *  @return true si no tiene elementos.
 */
bool monticulo_vacio(const MonticuloBinario *m);

/** @brief Retorna la cantidad de elementos.
 *  @param[in] m Monticulo a consultar.
 *  @return Cantidad de elementos.
 */
int monticulo_cantidad(const MonticuloBinario *m);

/** @brief Retorna la capacidad reservada.
 *  @param[in] m Monticulo a consultar.
 *  @return Capacidad del arreglo interno.
 */
int monticulo_capacidad(const MonticuloBinario *m);

/** @brief Construye un monticulo desde un arreglo de entrada.
 *  @param[in,out] m Monticulo destino.
 *  @param[in] valores Arreglo de valores de entrada.
 *  @param[in] cantidad Cantidad de valores de entrada.
 *  @return true si se construyo; false si hay error de parametros o memoria.
 */
bool monticulo_construir(MonticuloBinario *m, const int *valores, int cantidad);

/** @brief Copia los valores internos a un arreglo destino.
 *  @param[in] m Monticulo de origen.
 *  @param[out] destino Arreglo destino.
 *  @param[in] capacidad Capacidad del arreglo destino.
 *  @return Cantidad de elementos copiados.
 */
int monticulo_copiar_valores(const MonticuloBinario *m, int *destino, int capacidad);

/** @brief Genera representacion textual lineal del arreglo interno.
 *  @param[in] m Monticulo de origen.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void monticulo_formatear_arreglo(const MonticuloBinario *m, char *destino, size_t capacidad);

/** @brief Genera representacion textual por niveles del monticulo.
 *  @param[in] m Monticulo de origen.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void monticulo_formatear_arbol(const MonticuloBinario *m, char *destino, size_t capacidad);

/** @brief Libera la memoria interna del monticulo.
 *  @param[in,out] m Monticulo a liberar.
 */
void monticulo_destruir(MonticuloBinario *m);

/** @} */

#endif
