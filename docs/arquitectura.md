# Arquitectura del Sistema

La dirección de dependencias es estrictamente unidireccional y se rige por:
```text
main.c
  ↓
app/
  ↓
ui/
  ↓
controllers/
  ↓
tads/
```

- **`utils/`**: Puede ser consumido por `app/`, `ui/` y `controllers/` pero NUNCA por `tads/`.
- **`tads/`**: No tiene visibilidad sobre ninguna de las capas superiores. Actúan como librerías estáticas puras.

## Navegación del Módulo de Árboles
```text
[Menú Principal]
  |-- 1. Estructuras secuenciales
  |-- 2. Árboles
  |      |-- 1. ABB -> [Controlador ABB]
  |      |-- 2. AVL -> [Controlador AVL]
  |      |-- 3. Rojo-Negro -> [Controlador Rojo-Negro]
  |      |-- 4. Monticulo Binario -> [Controlador Monticulo Binario]
  |      |-- 0. Volver al menú principal
  |-- 3. Grafos
  |-- 0. Salir
```
Cada controlador de árbol implementa un submenú operativo (Insertar, Buscar, Eliminar, Recorridos, etc.) devolviendo el control al menú de árboles al seleccionar "0".
