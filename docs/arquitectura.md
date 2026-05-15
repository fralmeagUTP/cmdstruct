# Arquitectura del sistema

El proyecto usa una arquitectura modular de consola con dependencias en una sola direccion:

```text
main.c
  ->
app/
  ->
ui/
  ->
controllers/
  ->
tads/
```

## Responsabilidad por capa

- `app`: punto de entrada y ciclo de vida general.
- `ui`: menus, mensajes y navegacion del usuario.
- `controllers`: casos de uso por modulo, validacion de flujo y llamadas a TAD.
- `tads`: logica de estructuras de datos y algoritmos.
- `utils`: funciones auxiliares usadas por `app`, `ui` y `controllers`.

Regla clave:

- `tads` no depende de capas superiores (`controllers`, `ui`, `app`).

## Navegacion de menus

### Menu principal

- `1. Estructuras secuenciales`
- `2. Arboles`
- `3. Grafos`
- `0. Salir`

### Estructuras secuenciales

- `1. Pilas`
- `2. Colas FIFO`
- `3. Colas de prioridad`
- `4. Listas simples`
- `5. Listas circulares`
- `6. Sublistas`
- `7. Tablas hash`

### Arboles

- `1. ABB`
- `2. AVL`
- `3. Rojo-Negro`
- `4. Monticulo binario`

### Grafos

- Crear/reiniciar grafo
- Agregar vertice
- Agregar arista ponderada
- BFS / DFS
- Caminos minimos
- MST
- Mostrar informacion

## Pruebas y calidad

- Pruebas unitarias por TAD en `tests/unit`.
- Runner de integracion en `tests/integration`.
- Compilacion con warnings activados (`-Wall -Wextra`).
