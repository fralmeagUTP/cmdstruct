#ifndef CONTROLADOR_GRAFO_H
#define CONTROLADOR_GRAFO_H

/**
 * @brief Crea o reinicia el grafo global.
 */
void controlador_grafo_crear(void);

/**
 * @brief Agrega un vértice al grafo.
 */
void controlador_grafo_agregar_vertice(void);

/**
 * @brief Agrega una arista ponderada al grafo.
 */
void controlador_grafo_agregar_arista(void);

/**
 * @brief Ejecuta y muestra el recorrido BFS.
 */
void controlador_grafo_bfs(void);

/**
 * @brief Ejecuta y muestra el recorrido DFS.
 */
void controlador_grafo_dfs(void);

/**
 * @brief Ejecuta el algoritmo de Dijkstra.
 */
void controlador_grafo_dijkstra(void);

/**
 * @brief Ejecuta el algoritmo de Bellman-Ford.
 */
void controlador_grafo_bellman_ford(void);

/**
 * @brief Ejecuta el algoritmo de Prim.
 */
void controlador_grafo_prim(void);

/**
 * @brief Ejecuta el algoritmo de Kruskal.
 */
void controlador_grafo_kruskal(void);

/**
 * @brief Muestra información del grafo.
 */
void controlador_grafo_mostrar(void);

/**
 * @brief Libera el grafo global.
 */
void controlador_grafo_limpiar(void);

#endif /* CONTROLADOR_GRAFO_H */
