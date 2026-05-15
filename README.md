# Demostrador de Estructuras de Datos en C

Aplicacion de consola en C para explorar y operar multiples Tipos Abstractos de Datos (TAD) con una arquitectura modular por capas.

## Requisitos

- Sistema operativo: Windows, Linux o macOS.
- Compilador C: GCC compatible con C99 o superior.
- `make` (opcional, recomendado).
- `doxygen` (opcional, para generar documentacion API).

## Estructura del proyecto

- `src/app`: inicio de la aplicacion.
- `src/ui`: menus y salida de consola.
- `src/controllers`: orquestacion entre UI y TAD.
- `src/tads`: implementaciones de estructuras de datos.
- `src/utils`: utilidades de entrada/salida y manejo de errores.
- `include`: cabeceras publicas.
- `tests/unit`: pruebas unitarias.
- `tests/integration`: runner de integracion.
- `docs`: documentacion funcional y arquitectura.

## Modulos de datos disponibles

### Estructuras secuenciales

- Pila
- Cola FIFO
- Cola de prioridad
- Lista simple
- Lista circular
- Sublista (padres con hijos)
- Tabla hash

### Estructuras jerarquicas

- ABB
- AVL
- Rojo-Negro
- Monticulo binario (min-heap y max-heap)

### Grafos

- Operaciones estructurales (vertices y aristas)
- BFS / DFS
- Caminos minimos (Dijkstra y Bellman-Ford)
- MST (Prim y Kruskal)

## Compilacion

Con `make`:

```bash
make
```

Sin `make` (PowerShell):

```powershell
gcc -Wall -Wextra -std=c99 -g -Iinclude -Iinclude/tads -Iinclude/ui -Iinclude/controllers -Iinclude/utils -Iinclude/app src\*.c src\app\*.c src\ui\*.c src\controllers\*.c src\utils\*.c src\tads\*.c -o build\bin\consola_estructuras.exe
```

## Ejecucion

Con `make`:

```bash
make run
```

Directo por binario (Windows):

```powershell
.\build\bin\consola_estructuras.exe
```

## Pruebas

Con `make`:

```bash
make test
```

La suite actual ejecuta pruebas unitarias de todos los TAD de la app:

- `lista`, `lista_circular`, `pila`, `cola`, `cola_prioridad`, `sublista`
- `abb`, `avl`, `rojo_negro`, `monticulo_binario`
- `tabla_hash`
- `grafo`

## Documentacion Doxygen

La documentacion API publica se toma de `include/tads/*.h` (fuente canonica).

```bash
make docs
```

Salida esperada:

- `build/docs/html/index.html`

## Notas

- Los TAD son independientes de la UI y pueden probarse por separado.
- El proyecto prioriza API publica estable y encapsulamiento interno.
- En entornos sin `make`, puedes compilar/ejecutar con `gcc` directamente.
