/**
 * @file abb.c
 * @brief Implementación encapsulada del TAD Árbol Binario de Búsqueda (ABB).
 */

#include "abb.h"

#include <stdlib.h>
#include <stdio.h>

/**
 * @struct NodoAbb
 * @brief Nodo interno del ABB. No forma parte de la API pública.
 */
typedef struct NodoAbb {
    int valor;
    struct NodoAbb *izquierdo;
    struct NodoAbb *derecho;
} NodoAbb;

/**
 * @struct Abb
 * @brief Representación interna del ABB.
 */
struct Abb {
    NodoAbb *raiz;
    size_t tamano;
};

static NodoAbb *nodo_crear(int valor);
static void nodo_destruir(NodoAbb *nodo);
static int insertar_rec(NodoAbb **nodo, int valor);
static int eliminar_rec(NodoAbb **nodo, int valor);
static NodoAbb *extraer_minimo(NodoAbb **nodo);
static const NodoAbb *nodo_minimo(const NodoAbb *nodo);
static const NodoAbb *nodo_maximo(const NodoAbb *nodo);
static const NodoAbb *buscar_nodo(const NodoAbb *nodo, int valor);
static int altura_rec(const NodoAbb *nodo);
static size_t contar_hojas_rec(const NodoAbb *nodo);
static void preorden_rec(const NodoAbb *nodo, AbbVisitador visitar, void *contexto);
static void inorden_rec(const NodoAbb *nodo, AbbVisitador visitar, void *contexto);
static void postorden_rec(const NodoAbb *nodo, AbbVisitador visitar, void *contexto);
static int validar_rec(const NodoAbb *nodo, int tiene_minimo, int minimo, int tiene_maximo, int maximo);

/**
 * @brief Crea un Árbol Binario de Búsqueda (ABB) vacío.
 *
 * @details
 * Reserva dinámicamente la memoria para la estructura de control `Abb`.
 * Inicializa la raíz en `NULL` y el tamaño en `0`.
 *
 * @return Puntero a la nueva estructura `Abb` o `NULL` si falla la asignación de memoria.
 *
 * @post El árbol queda listo para su uso.
 * @note Complejidad temporal: O(1).
 */
Abb *abb_crear(void)
{
    Abb *arbol = (Abb *)malloc(sizeof(Abb));

    if (arbol == NULL) {
        return NULL;
    }

    arbol->raiz = NULL;
    arbol->tamano = 0U;
    return arbol;
}

/**
 * @brief Destruye el árbol y libera toda su memoria.
 *
 * @details
 * Llama a `abb_limpiar` para eliminar todos los nodos y luego libera
 * la estructura principal. Establece el puntero original a `NULL` para
 * evitar punteros colgantes (dangling pointers).
 *
 * @param[in,out] arbol Doble puntero al árbol que se va a destruir.
 *                      Si el puntero o el árbol es `NULL`, no hace nada.
 *
 * @post El árbol queda completamente destruido y el puntero apuntando a `NULL`.
 * @note Complejidad temporal: O(n), donde n es el número de nodos.
 */
void abb_destruir(Abb **arbol)
{
    if (arbol == NULL || *arbol == NULL) {
        return;
    }

    abb_limpiar(*arbol);
    free(*arbol);
    *arbol = NULL;
}

/**
 * @brief Vacía el árbol eliminando todos sus nodos.
 *
 * @details
 * Realiza un recorrido postorden liberando la memoria de cada nodo.
 * El árbol queda en el mismo estado que cuando se llamó a `abb_crear`.
 *
 * @param[in,out] arbol Puntero al árbol que se va a limpiar.
 *
 * @post El tamaño del árbol vuelve a ser 0 y la raíz apunta a `NULL`.
 * @note Complejidad temporal: O(n).
 */
void abb_limpiar(Abb *arbol)
{
    if (arbol == NULL) {
        return;
    }

    nodo_destruir(arbol->raiz);
    arbol->raiz = NULL;
    arbol->tamano = 0U;
}

/**
 * @brief Verifica si el árbol está vacío.
 *
 * @param[in] arbol Puntero constante al árbol.
 *
 * @return `1` (true) si el árbol está vacío o es `NULL`.
 * @return `0` (false) si el árbol contiene al menos un elemento.
 *
 * @note Complejidad temporal: O(1).
 */
int abb_esta_vacio(const Abb *arbol)
{
    return (arbol == NULL || arbol->tamano == 0U) ? 1 : 0;
}

/**
 * @brief Inserta un nuevo valor en el ABB.
 *
 * @details
 * Delega en la función recursiva `insertar_rec` para encontrar la posición
 * correcta respetando la propiedad del ABB. No permite valores duplicados.
 *
 * @param[in,out] arbol Puntero al árbol.
 * @param[in]     valor Entero a insertar.
 *
 * @return `1` si se insertó con éxito.
 * @return `0` si el valor ya existe, falla la memoria, o `arbol` es `NULL`.
 *
 * @post El tamaño del árbol se incrementa en 1 si fue exitoso.
 * @note Complejidad temporal: O(log n) promedio, O(n) en el peor caso.
 */
int abb_insertar(Abb *arbol, int valor)
{
    if (arbol == NULL) {
        return 0;
    }

    if (insertar_rec(&arbol->raiz, valor) == 0) {
        return 0;
    }

    arbol->tamano++;
    return 1;
}

/**
 * @brief Elimina un valor específico del ABB.
 *
 * @details
 * Delega en `eliminar_rec` para localizar y remover el nodo. Si el nodo a
 * eliminar tiene dos hijos, se reemplaza por el mínimo del subárbol derecho.
 *
 * @param[in,out] arbol Puntero al árbol.
 * @param[in]     valor Entero a eliminar.
 *
 * @return `1` si el valor fue encontrado y eliminado.
 * @return `0` si el valor no existe o `arbol` es `NULL`.
 *
 * @post El tamaño del árbol se reduce en 1 si fue exitoso.
 * @note Complejidad temporal: O(log n) promedio, O(n) peor caso.
 */
int abb_eliminar(Abb *arbol, int valor)
{
    if (arbol == NULL || arbol->raiz == NULL) {
        return 0;
    }

    if (eliminar_rec(&arbol->raiz, valor) == 0) {
        return 0;
    }

    arbol->tamano--;
    return 1;
}

/**
 * @brief Comprueba si un valor existe en el árbol.
 *
 * @param[in] arbol Puntero constante al árbol.
 * @param[in] valor Entero a buscar.
 *
 * @return `1` si el valor se encuentra en el árbol.
 * @return `0` si no se encuentra o el árbol es `NULL`.
 *
 * @note Complejidad temporal: O(log n) promedio, O(n) peor caso.
 */
int abb_contiene(const Abb *arbol, int valor)
{
    if (arbol == NULL) {
        return 0;
    }

    return buscar_nodo(arbol->raiz, valor) != NULL ? 1 : 0;
}

/**
 * @brief Obtiene el valor mínimo almacenado en el árbol.
 *
 * @details
 * Desciende por el hijo izquierdo desde la raíz hasta encontrar un nodo
 * que no tenga hijo izquierdo.
 *
 * @param[in]  arbol  Puntero constante al árbol.
 * @param[out] salida Puntero donde se escribirá el valor mínimo.
 *
 * @return `1` si se obtuvo el mínimo con éxito.
 * @return `0` si el árbol está vacío o alguno de los punteros es `NULL`.
 *
 * @note Complejidad temporal: O(log n) promedio, O(n) peor caso.
 */
int abb_minimo(const Abb *arbol, int *salida)
{
    const NodoAbb *minimo;

    if (arbol == NULL || salida == NULL || arbol->raiz == NULL) {
        return 0;
    }

    minimo = nodo_minimo(arbol->raiz);
    if (minimo == NULL) {
        return 0;
    }
    *salida = minimo->valor;
    return 1;
}

/**
 * @brief Obtiene el valor máximo almacenado en el árbol.
 *
 * @details
 * Desciende por el hijo derecho desde la raíz hasta encontrar un nodo
 * que no tenga hijo derecho.
 *
 * @param[in]  arbol  Puntero constante al árbol.
 * @param[out] salida Puntero donde se escribirá el valor máximo.
 *
 * @return `1` si se obtuvo el máximo con éxito.
 * @return `0` si el árbol está vacío o alguno de los punteros es `NULL`.
 *
 * @note Complejidad temporal: O(log n) promedio, O(n) peor caso.
 */
int abb_maximo(const Abb *arbol, int *salida)
{
    const NodoAbb *maximo;

    if (arbol == NULL || salida == NULL || arbol->raiz == NULL) {
        return 0;
    }

    maximo = nodo_maximo(arbol->raiz);
    if (maximo == NULL) {
        return 0;
    }
    *salida = maximo->valor;
    return 1;
}

/**
 * @brief Calcula la altura máxima del árbol.
 *
 * @details
 * La altura de un árbol vacío es 0. La altura de un árbol con solo
 * la raíz es 1. Delega el cálculo en `altura_rec`.
 *
 * @param[in] arbol Puntero constante al árbol.
 *
 * @return La altura del árbol, o 0 si está vacío o es `NULL`.
 *
 * @note Complejidad temporal: O(n).
 */
int abb_altura(const Abb *arbol)
{
    if (arbol == NULL) {
        return 0;
    }

    return altura_rec(arbol->raiz);
}

/**
 * @brief Obtiene el número total de nodos en el árbol.
 *
 * @param[in] arbol Puntero constante al árbol.
 *
 * @return El tamaño actual del árbol.
 *
 * @note Complejidad temporal: O(1) ya que se mantiene actualizado dinámicamente.
 */
size_t abb_tamano(const Abb *arbol)
{
    return (arbol == NULL) ? 0U : arbol->tamano;
}

/**
 * @brief Cuenta la cantidad de nodos hoja (sin hijos).
 *
 * @details
 * Delega en `contar_hojas_rec`. Un nodo es hoja si no tiene
 * hijo izquierdo ni derecho.
 *
 * @param[in] arbol Puntero constante al árbol.
 *
 * @return El número total de hojas.
 *
 * @note Complejidad temporal: O(n).
 */
size_t abb_contar_hojas(const Abb *arbol)
{
    if (arbol == NULL) {
        return 0U;
    }

    return contar_hojas_rec(arbol->raiz);
}

/**
 * @brief Ejecuta un recorrido preorden y aplica un visitador.
 *
 * @details
 * Recorre: Raíz -> Izquierdo -> Derecho. Invoca el callback `visitar`
 * en cada nodo, pasándole el valor y el `contexto`.
 *
 * @param[in] arbol    Puntero constante al árbol.
 * @param[in] visitar  Callback a invocar en cada nodo.
 * @param[in] contexto Puntero a datos adicionales pasados al callback.
 *
 * @note Complejidad temporal: O(n).
 */
void abb_recorrer_preorden(const Abb *arbol, AbbVisitador visitar, void *contexto)
{
    if (arbol == NULL || visitar == NULL) {
        return;
    }

    preorden_rec(arbol->raiz, visitar, contexto);
}

/**
 * @brief Ejecuta un recorrido inorden y aplica un visitador.
 *
 * @details
 * Recorre: Izquierdo -> Raíz -> Derecho. Esto visita los nodos del ABB
 * en orden ascendente estricto. Invoca el callback `visitar`.
 *
 * @param[in] arbol    Puntero constante al árbol.
 * @param[in] visitar  Callback a invocar en cada nodo.
 * @param[in] contexto Puntero a datos adicionales pasados al callback.
 *
 * @note Complejidad temporal: O(n).
 */
void abb_recorrer_inorden(const Abb *arbol, AbbVisitador visitar, void *contexto)
{
    if (arbol == NULL || visitar == NULL) {
        return;
    }

    inorden_rec(arbol->raiz, visitar, contexto);
}

/**
 * @brief Ejecuta un recorrido postorden y aplica un visitador.
 *
 * @details
 * Recorre: Izquierdo -> Derecho -> Raíz. Útil para eliminar nodos u
 * operaciones dependientes de los hijos. Invoca el callback `visitar`.
 *
 * @param[in] arbol    Puntero constante al árbol.
 * @param[in] visitar  Callback a invocar en cada nodo.
 * @param[in] contexto Puntero a datos adicionales pasados al callback.
 *
 * @note Complejidad temporal: O(n).
 */
void abb_recorrer_postorden(const Abb *arbol, AbbVisitador visitar, void *contexto)
{
    if (arbol == NULL || visitar == NULL) {
        return;
    }

    postorden_rec(arbol->raiz, visitar, contexto);
}

/**
 * @brief Valida que la estructura cumpla las reglas de un ABB.
 *
 * @details
 * Un árbol es válido si para cada nodo todos los valores de su subárbol
 * izquierdo son menores que él y los del derecho mayores que él.
 *
 * @param[in] arbol Puntero constante al árbol.
 *
 * @return `1` si es un ABB válido o está vacío.
 * @return `0` si existe alguna violación en la estructura.
 *
 * @note Complejidad temporal: O(n).
 */
int abb_es_valido(const Abb *arbol)
{
    if (arbol == NULL) {
        return 1;
    }

    return validar_rec(arbol->raiz, 0, 0, 0, 0);
}

/**
 * @brief Recorre recursivamente el árbol para imprimirlo en formato gráfico.
 *
 * @param[in] nodo Puntero al nodo actual.
 * @param[in] n    Nivel de profundidad actual para la tabulación.
 *
 * @note Complejidad temporal: O(n).
 */
static void imprimir_rec(NodoAbb *nodo, int n) {
    if (nodo == NULL) return;
    
    imprimir_rec(nodo->derecho, n + 1);
    
    for (int i = 0; i < n; i++) {
        printf("    ");
    }
    printf("%d\n", nodo->valor);
    
    imprimir_rec(nodo->izquierdo, n + 1);
}

/**
 * @brief Imprime una representación gráfica del árbol en consola.
 *
 * @details
 * Realiza un recorrido inverso (derecho-raíz-izquierdo) con tabulaciones
 * proporcionales a la profundidad para simular un árbol acostado con la
 * raíz a la izquierda.
 *
 * @param[in] arbol Puntero constante al árbol.
 *
 * @note Complejidad temporal: O(n).
 */
void abb_imprimir_arbol(const Abb *arbol) {
    if (!arbol || !arbol->raiz) {
        printf("Arbol vacio\n");
        return;
    }
    imprimir_rec(arbol->raiz, 0);
}

/**
 * @brief Crea un nuevo nodo de ABB.
 *
 * @param[in] valor Valor entero a almacenar.
 *
 * @return Puntero al nuevo nodo, o `NULL` si falla la memoria.
 *
 * @note Complejidad temporal: O(1).
 */
static NodoAbb *nodo_crear(int valor)
{
    NodoAbb *nuevo = (NodoAbb *)malloc(sizeof(NodoAbb));

    if (nuevo == NULL) {
        return NULL;
    }

    nuevo->valor = valor;
    nuevo->izquierdo = NULL;
    nuevo->derecho = NULL;
    return nuevo;
}

/**
 * @brief Destruye un nodo y todos sus descendientes.
 *
 * @param[in,out] nodo Puntero al nodo a destruir.
 *
 * @note Complejidad temporal: O(n) respecto al subárbol.
 */
static void nodo_destruir(NodoAbb *nodo)
{
    if (nodo == NULL) {
        return;
    }

    nodo_destruir(nodo->izquierdo);
    nodo_destruir(nodo->derecho);
    free(nodo);
}

/**
 * @brief Función recursiva para insertar un valor.
 *
 * @param[in,out] nodo Doble puntero al nodo actual.
 * @param[in]     valor Valor a insertar.
 *
 * @return `1` si se insertó, `0` si falló o ya existe.
 *
 * @note Complejidad temporal: O(log n) promedio.
 */
static int insertar_rec(NodoAbb **nodo, int valor)
{
    if (nodo == NULL) {
        return 0;
    }

    if (*nodo == NULL) {
        *nodo = nodo_crear(valor);
        return (*nodo != NULL) ? 1 : 0;
    }

    if (valor < (*nodo)->valor) {
        return insertar_rec(&(*nodo)->izquierdo, valor);
    }

    if (valor > (*nodo)->valor) {
        return insertar_rec(&(*nodo)->derecho, valor);
    }

    return 0;
}

/**
 * @brief Función recursiva para eliminar un valor.
 *
 * @param[in,out] nodo Doble puntero al nodo actual.
 * @param[in]     valor Valor a eliminar.
 *
 * @return `1` si se eliminó, `0` si no se encontró.
 *
 * @note Complejidad temporal: O(log n) promedio.
 */
static int eliminar_rec(NodoAbb **nodo, int valor)
{
    NodoAbb *eliminar;
    NodoAbb *reemplazo;

    if (nodo == NULL || *nodo == NULL) {
        return 0;
    }

    if (valor < (*nodo)->valor) {
        return eliminar_rec(&(*nodo)->izquierdo, valor);
    }

    if (valor > (*nodo)->valor) {
        return eliminar_rec(&(*nodo)->derecho, valor);
    }

    eliminar = *nodo;

    if (eliminar->izquierdo == NULL) {
        *nodo = eliminar->derecho;
        free(eliminar);
        return 1;
    }

    if (eliminar->derecho == NULL) {
        *nodo = eliminar->izquierdo;
        free(eliminar);
        return 1;
    }

    reemplazo = extraer_minimo(&eliminar->derecho);
    if (reemplazo == NULL) {
        return 0;
    }

    reemplazo->izquierdo = eliminar->izquierdo;
    reemplazo->derecho = eliminar->derecho;
    *nodo = reemplazo;
    free(eliminar);
    return 1;
}

/**
 * @brief Extrae el nodo con el valor mínimo de un subárbol.
 *
 * @details
 * Desconecta el nodo con el valor más pequeño y reajusta los punteros.
 * Usado para el reemplazo durante la eliminación.
 *
 * @param[in,out] nodo Doble puntero a la raíz del subárbol.
 *
 * @return Puntero al nodo extraído.
 *
 * @note Complejidad temporal: O(log n) promedio.
 */
static NodoAbb *extraer_minimo(NodoAbb **nodo)
{
    NodoAbb *minimo;

    if (nodo == NULL || *nodo == NULL) {
        return NULL;
    }

    if ((*nodo)->izquierdo == NULL) {
        minimo = *nodo;
        *nodo = minimo->derecho;
        minimo->derecho = NULL;
        return minimo;
    }

    return extraer_minimo(&(*nodo)->izquierdo);
}

/**
 * @brief Obtiene el nodo con menor valor en un subÃ¡rbol.
 *
 * @param[in] nodo RaÃ­z del subÃ¡rbol.
 * @return Puntero al nodo mÃ­nimo, o NULL si el subÃ¡rbol estÃ¡ vacÃ­o.
 */
static const NodoAbb *nodo_minimo(const NodoAbb *nodo)
{
    const NodoAbb *actual = nodo;

    while (actual != NULL && actual->izquierdo != NULL) {
        actual = actual->izquierdo;
    }

    return actual;
}

/**
 * @brief Obtiene el nodo con mayor valor en un subÃ¡rbol.
 *
 * @param[in] nodo RaÃ­z del subÃ¡rbol.
 * @return Puntero al nodo mÃ¡ximo, o NULL si el subÃ¡rbol estÃ¡ vacÃ­o.
 */
static const NodoAbb *nodo_maximo(const NodoAbb *nodo)
{
    const NodoAbb *actual = nodo;

    while (actual != NULL && actual->derecho != NULL) {
        actual = actual->derecho;
    }

    return actual;
}

/**
 * @brief Busca un valor en un subárbol.
 *
 * @param[in] nodo  Puntero constante a la raíz del subárbol.
 * @param[in] valor Valor entero a buscar.
 *
 * @return Puntero constante al nodo que contiene el valor, o `NULL` si no se encuentra.
 *
 * @note Complejidad temporal: O(log n) promedio.
 */
static const NodoAbb *buscar_nodo(const NodoAbb *nodo, int valor)
{
    const NodoAbb *actual = nodo;

    while (actual != NULL) {
        if (valor == actual->valor) {
            return actual;
        }

        actual = (valor < actual->valor) ? actual->izquierdo : actual->derecho;
    }

    return NULL;
}

/**
 * @brief Calcula de forma recursiva la altura de un subárbol.
 *
 * @param[in] nodo Puntero constante al nodo actual.
 *
 * @return Altura del subárbol desde el nodo actual.
 *
 * @note Complejidad temporal: O(n).
 */
static int altura_rec(const NodoAbb *nodo)
{
    int altura_izq;
    int altura_der;

    if (nodo == NULL) {
        return 0;
    }

    altura_izq = altura_rec(nodo->izquierdo);
    altura_der = altura_rec(nodo->derecho);

    return (altura_izq > altura_der ? altura_izq : altura_der) + 1;
}

/**
 * @brief Cuenta recursivamente las hojas de un subárbol.
 *
 * @param[in] nodo Puntero constante al nodo actual.
 *
 * @return Número de hojas en el subárbol.
 *
 * @note Complejidad temporal: O(n).
 */
static size_t contar_hojas_rec(const NodoAbb *nodo)
{
    if (nodo == NULL) {
        return 0U;
    }

    if (nodo->izquierdo == NULL && nodo->derecho == NULL) {
        return 1U;
    }

    return contar_hojas_rec(nodo->izquierdo) + contar_hojas_rec(nodo->derecho);
}

/**
 * @brief Realiza un recorrido preorden recursivo.
 *
 * @param[in] nodo     Puntero constante al nodo actual.
 * @param[in] visitar  Callback a invocar.
 * @param[in] contexto Contexto del usuario.
 *
 * @note Complejidad temporal: O(n).
 */
static void preorden_rec(const NodoAbb *nodo, AbbVisitador visitar, void *contexto)
{
    if (nodo == NULL) {
        return;
    }

    visitar(nodo->valor, contexto);
    preorden_rec(nodo->izquierdo, visitar, contexto);
    preorden_rec(nodo->derecho, visitar, contexto);
}

/**
 * @brief Realiza un recorrido inorden recursivo.
 *
 * @param[in] nodo     Puntero constante al nodo actual.
 * @param[in] visitar  Callback a invocar.
 * @param[in] contexto Contexto del usuario.
 *
 * @note Complejidad temporal: O(n).
 */
static void inorden_rec(const NodoAbb *nodo, AbbVisitador visitar, void *contexto)
{
    if (nodo == NULL) {
        return;
    }

    inorden_rec(nodo->izquierdo, visitar, contexto);
    visitar(nodo->valor, contexto);
    inorden_rec(nodo->derecho, visitar, contexto);
}

/**
 * @brief Realiza un recorrido postorden recursivo.
 *
 * @param[in] nodo     Puntero constante al nodo actual.
 * @param[in] visitar  Callback a invocar.
 * @param[in] contexto Contexto del usuario.
 *
 * @note Complejidad temporal: O(n).
 */
static void postorden_rec(const NodoAbb *nodo, AbbVisitador visitar, void *contexto)
{
    if (nodo == NULL) {
        return;
    }

    postorden_rec(nodo->izquierdo, visitar, contexto);
    postorden_rec(nodo->derecho, visitar, contexto);
    visitar(nodo->valor, contexto);
}

/**
 * @brief Valida recursivamente si el subárbol es un ABB válido.
 *
 * @param[in] nodo         Puntero constante al nodo actual.
 * @param[in] tiene_minimo Indicador booleano (1 si hay límite inferior).
 * @param[in] minimo       Límite inferior para los valores del subárbol.
 * @param[in] tiene_maximo Indicador booleano (1 si hay límite superior).
 * @param[in] maximo       Límite superior para los valores del subárbol.
 *
 * @return `1` si es válido, `0` si no lo es.
 *
 * @note Complejidad temporal: O(n).
 */
static int validar_rec(const NodoAbb *nodo,
                       int tiene_minimo,
                       int minimo,
                       int tiene_maximo,
                       int maximo)
{
    if (nodo == NULL) {
        return 1;
    }

    if ((tiene_minimo && nodo->valor <= minimo) ||
        (tiene_maximo && nodo->valor >= maximo)) {
        return 0;
    }

    return validar_rec(nodo->izquierdo,
                       tiene_minimo,
                       minimo,
                       1,
                       nodo->valor) &&
           validar_rec(nodo->derecho,
                       1,
                       nodo->valor,
                       tiene_maximo,
                       maximo);
}
