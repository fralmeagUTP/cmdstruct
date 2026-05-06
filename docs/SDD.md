# Software Design Document (SDD) - Consola Estructuras C

## 1. Introducción
Este documento detalla el diseño de software para el proyecto de "Demostrador de Estructuras de Datos".
Recientemente, se agregó un nuevo módulo llamado "Árboles", permitiendo la interacción con Árboles Binarios de Búsqueda (ABB), AVL y Rojo-Negro.

## 2. Arquitectura de Módulos
El proyecto sigue una arquitectura Clean-like adaptada a consola:
- **Capa `app`**: Inicializa la aplicación.
- **Capa `ui`**: Gestiona menús interactivos y salidas en pantalla. (Ej. `menu_principal.c`, `menu_arboles.c`).
- **Capa `controllers`**: Media entre la UI y los TAD. Mantiene la instancia del TAD y orquesta sus operaciones de acuerdo con las acciones del usuario.
- **Capa `tads`**: Define las estructuras de datos (Pilas, Colas, Grafos, Árboles). No tiene dependencias externas más allá de la librería estándar de C.

## 3. Nuevos Módulos Integrados
### Módulo de Árboles
El nuevo módulo de árboles se compone de tres sub-controladores:
- `controlador_abb`: Inyecta comandos al TAD `Abb`.
- `controlador_avl`: Inyecta comandos al TAD `Avl`.
- `controlador_rojo_negro`: Inyecta comandos al TAD `RojoNegro`.
- `controlador_monticulo_binario`: Controla la inicialización e interacción con el TAD `MonticuloBinario`.

Cada controlador tiene su ciclo de vida aislado, que se inicializa al seleccionarlo en el menú de árboles y se destruye al volver atrás. No se realiza ninguna lógica de balanceo ni reestructuración de árboles en la capa del controlador; esta responsabilidad descansa exclusivamente en la capa de TAD, respetando estrictamente sus APIs públicas.

### Módulo de Tablas Hash
Implementado con resolución de colisiones por encadenamiento separado, expone una API estricta bajo `tabla_hash.h` y es controlado mediante `controlador_tabla_hash.c`, logrando independizar la lógica de dispersión de la presentación en consola.

### Módulo de Montículo Binario
Ubicado lógicamente en la rama de árboles pero implementado internamente sobre arreglos dinámicos. Expone operaciones de Min-Heap y Max-Heap con inserción, extracción y validación matemática de árbol completo (heapify).

## 4. Limitaciones Conocidas
- Algunas funciones textuales (como "Mostrar árbol o representación textual") utilizan iteraciones simples (`recorrer_niveles` o similar), dado que la API pública no cuenta con una función específica para "imprimir" nodos gráficos.
- En caso de un TAD sin la implementación de eliminación u otra operación compleja, el controlador indicará "Operación no disponible".
