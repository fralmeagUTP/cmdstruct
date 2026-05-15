# Manual de usuario

## Inicio rapido

1. Compila el proyecto.
2. Ejecuta `consola_estructuras`.
3. Selecciona un modulo desde el menu principal.

## Flujo de uso

### 1) Estructuras secuenciales

Permite operar:

- Pila
- Cola FIFO
- Cola de prioridad
- Lista simple
- Lista circular
- Sublista
- Tabla hash

En cada submodulo encontraras operaciones de insercion, busqueda, eliminacion y visualizacion textual segun su API.

### 2) Arboles

Permite operar:

- ABB
- AVL
- Rojo-Negro
- Monticulo binario

Operaciones tipicas:

- Insertar
- Buscar
- Eliminar
- Recorridos
- Metricas (tamano, altura, hojas, min/max cuando aplica)

### 3) Grafos

Operaciones disponibles:

- Crear/reiniciar grafo
- Agregar vertices y aristas ponderadas
- BFS y DFS
- Caminos minimos (Dijkstra, Bellman-Ford)
- MST (Prim, Kruskal)
- Mostrar estado del grafo

## Validacion de entrada

- Si ingresas un valor invalido, el sistema muestra error y permite reintentar.
- Para volver al menu anterior, usa la opcion `0`.

## Pruebas recomendadas

- Ejecuta `make test` para correr la suite de pruebas unitarias/integracion.
- La suite cubre todos los TAD implementados en la app.
