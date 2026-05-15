#ifndef TABLA_HASH_H
#define TABLA_HASH_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @file tabla_hash.h
 * @brief API publica del TAD Tabla Hash.
 *
 * Define operaciones de insercion, busqueda, eliminacion y estadisticas
 * para una tabla hash con encadenamiento separado.
 */

/** @defgroup tad_tabla_hash TAD Tabla Hash
 *  @brief Tabla hash con encadenamiento separado.
 *  @{
 */

/** @brief Nodo de colision en bucket. */
typedef struct THNodo {
    int clave;                /**< Clave del par. */
    int valor;                /**< Valor asociado. */
    struct THNodo *siguiente; /**< Siguiente nodo en la cadena. */
} THNodo;

/** @brief Estructura principal de tabla hash. */
typedef struct {
    THNodo **buckets; /**< Arreglo de punteros a buckets. */
    int capacidad;    /**< Numero total de buckets. */
    int cantidad;     /**< Cantidad total de pares almacenados. */
} TablaHash;

/** @brief Estadisticas agregadas de la tabla hash. */
typedef struct {
    int capacidad;        /**< Numero total de buckets. */
    int cantidad;         /**< Cantidad total de pares. */
    int buckets_ocupados; /**< Buckets con al menos un elemento. */
    int colisiones;       /**< Total de colisiones observadas. */
    float factor_carga;   /**< Factor de carga cantidad/capacidad. */
} THEstadisticas;

/** @brief Inicializa la tabla hash reservando memoria para los buckets.
 *  @param[out] tabla Tabla a inicializar.
 *  @param[in] capacidad Capacidad inicial (numero de buckets).
 */
void th_inicializar(TablaHash *tabla, int capacidad);

/** @brief Inserta un par clave-valor.
 *  @param[in,out] tabla Tabla destino.
 *  @param[in] clave Clave a insertar.
 *  @param[in] valor Valor asociado.
 *  @return true si se inserto/actualizo; false si hay error de memoria o puntero invalido.
 */
bool th_insertar(TablaHash *tabla, int clave, int valor);

/** @brief Busca el valor asociado a una clave.
 *  @param[in] tabla Tabla de origen.
 *  @param[in] clave Clave buscada.
 *  @param[out] valor Valor encontrado.
 *  @return true si la clave existe; false en caso contrario.
 */
bool th_buscar(const TablaHash *tabla, int clave, int *valor);

/** @brief Indica si una clave existe en la tabla.
 *  @param[in] tabla Tabla de origen.
 *  @param[in] clave Clave buscada.
 *  @return true si existe; false en caso contrario.
 */
bool th_contiene(const TablaHash *tabla, int clave);

/** @brief Elimina una clave y su valor asociado.
 *  @param[in,out] tabla Tabla de origen.
 *  @param[in] clave Clave a eliminar.
 *  @return true si elimino; false si no existe o hay error.
 */
bool th_eliminar(TablaHash *tabla, int clave);

/** @brief Elimina todos los elementos manteniendo la capacidad.
 *  @param[in,out] tabla Tabla a vaciar.
 */
void th_vaciar(TablaHash *tabla);

/** @brief Libera toda la memoria de la tabla.
 *  @param[in,out] tabla Tabla a destruir.
 */
void th_destruir(TablaHash *tabla);

/** @brief Indica si la tabla esta vacia.
 *  @param[in] tabla Tabla a consultar.
 *  @return true si no tiene elementos.
 */
bool th_vacia(const TablaHash *tabla);

/** @brief Retorna la cantidad de pares clave-valor.
 *  @param[in] tabla Tabla a consultar.
 *  @return Cantidad de elementos.
 */
int th_cantidad(const TablaHash *tabla);

/** @brief Retorna la capacidad total de buckets.
 *  @param[in] tabla Tabla a consultar.
 *  @return Numero de buckets.
 */
int th_capacidad(const TablaHash *tabla);

/** @brief Retorna el indice de bucket para una clave.
 *  @param[in] tabla Tabla de referencia.
 *  @param[in] clave Clave a evaluar.
 *  @return Indice del bucket.
 */
int th_indice(const TablaHash *tabla, int clave);

/** @brief Genera estadisticas agregadas de la tabla.
 *  @param[in] tabla Tabla a evaluar.
 *  @return Estructura con estadisticas calculadas.
 */
THEstadisticas th_estadisticas(const TablaHash *tabla);

/** @brief Formatea contenido de buckets en una cadena.
 *  @param[in] tabla Tabla de origen.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void th_formatear(const TablaHash *tabla, char *destino, size_t capacidad);

/** @brief Formatea estadisticas en una cadena.
 *  @param[in] tabla Tabla de origen.
 *  @param[out] destino Buffer destino.
 *  @param[in] capacidad Tamano del buffer.
 */
void th_formatear_estadisticas(const TablaHash *tabla, char *destino, size_t capacidad);

/** @} */

#endif /* TABLA_HASH_H */
