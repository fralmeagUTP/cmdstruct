# Demostrador de Estructuras de Datos en C

Este es un proyecto de consola interactivo escrito en lenguaje C que demuestra el uso de diferentes Tipos Abstractos de Datos (TADs). El programa cuenta con una interfaz de consola navegable, con separación por módulos.

## Requisitos de compilación

- Sistema operativo: Windows, Linux o macOS.
- Compilador: GCC (se recomienda versión compatible con C99 o superior).
- Herramienta Make (opcional, pero recomendada).

## Arquitectura

El proyecto sigue una arquitectura modular en capas:
- `app/`: Gestión general e inicio de la aplicación.
- `ui/`: Vistas de menú interactivo. Controla el flujo de la consola y la entrada del usuario.
- `controllers/`: Integración entre la Interfaz de Usuario y los TAD.
- `tads/`: Implementación de los Tipos Abstractos de Datos entregados (Árboles, Grafos, etc. Sin modificaciones en sus APIs públicas).
- `utils/`: Utilidades para manejar las entradas de datos seguras y mostrar errores.

## Cómo compilar

En la raíz del proyecto, donde se encuentra el `Makefile`, ejecuta el siguiente comando:

```bash
make
```

Esto compilará todos los módulos y los enlazará generando el ejecutable en `build/bin/consola_estructuras.exe` (en Windows) o `build/bin/consola_estructuras` (en Linux/macOS).

Si deseas borrar los binarios y compilar desde cero:
```bash
make clean
make
```

## Cómo ejecutar

Puedes ejecutar el programa directamente mediante Make:
```bash
make run
```

O ejecutando el binario directamente:
- En Windows: `.\build\bin\consola_estructuras.exe`
- En Linux: `./build/bin/consola_estructuras`

## Cómo probar

- Inicia la aplicación.
- En el Menú Principal, puedes elegir probar diferentes estructuras:
  - **1. Estructuras secuenciales:** Podrás crear listas, pilas, colas FIFO y tablas hash.
  - **2. Arboles:** Permite instanciar y operar un Árbol Binario de Búsqueda (ABB), Árbol AVL, Árbol Rojo-Negro y un **Montículo Binario** (Min-Heap / Max-Heap). Encontrarás operaciones como inserción, extracción de raíz y recorridos.
  - **3. Grafos:** Creación de grafos (dirigidos/no dirigidos), agregar vértices y realizar búsquedas de caminos.
- Puedes compilar y correr las pruebas unitarias y de integración de árboles (y en el futuro de otros componentes) con el siguiente comando:
  ```bash
  make test
  ```
- Para verificar fugas de memoria, puedes compilar el programa y usar Valgrind o AddressSanitizer: `valgrind --leak-check=full ./build/bin/consola_estructuras` (En sistemas Linux).

## Limitaciones y Notas

1. **Módulo Árboles**: Dependiendo del TAD, algunas operaciones pueden no estar disponibles (ej. impresiones textuales de árbol que solo se limitan a recorridos por niveles o inorden). Los encabezados no fueron alterados, por lo cual se respeta estrictamente la API. No se ha implementado lógica de balanceo (rotaciones) fuera del TAD.
2. **Memoria y Grafos**: Si el grafo es desconectado, los algoritmos de caminos mínimos o MST pueden reportar que no existe un camino, ya que el algoritmo en sí requiere conexión desde el vértice inicial especificado.
3. Los TADs proveídos se mantuvieron inalterables por requerimiento explícito. Los archivos de interfaz gráfica han sido omitidos ya que esta es una aplicación por consola.
4. El uso de `system("cls")` o `system("clear")` está codificado para limpiar la consola basado en el SO donde se ejecute.
