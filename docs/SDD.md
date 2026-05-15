# Software Design Document (SDD)

## 1. Objetivo

Definir la arquitectura, modulos, responsabilidades y criterios tecnicos del proyecto "Demostrador de Estructuras de Datos en C".

## 2. Alcance funcional

El sistema expone una app de consola para operar TAD en tres dominios:

- Estructuras secuenciales
- Estructuras jerarquicas
- Grafos

## 3. Arquitectura

Arquitectura por capas:

- `app`: inicializacion y ciclo principal.
- `ui`: menus y presentacion.
- `controllers`: coordinacion de casos de uso.
- `tads`: logica de datos y algoritmos.
- `utils`: utilidades transversales.

Dependencias:

- Flujo descendente `app -> ui -> controllers -> tads`.
- `tads` se mantiene desacoplado de UI/controladores.

## 4. Modulos de TAD

### 4.1 Secuenciales

- lista
- lista_circular
- pila
- cola
- cola_prioridad
- sublista
- tabla_hash

### 4.2 Jerarquicos

- abb
- avl
- rojo_negro
- monticulo_binario

### 4.3 Grafos

- grafo dirigido/no dirigido
- recorridos, caminos minimos y MST

## 5. Pruebas

Estrategia:

- Pruebas unitarias por TAD en `tests/unit`.
- Runner de integracion en `tests/integration`.

Estado actual:

- Cobertura de pruebas en todos los TAD de la app.

## 6. Documentacion tecnica

- Documentacion API publica con Doxygen desde `include/tads/*.h`.
- Se evita duplicar documentacion API en implementaciones `src/tads/*.c`.
- Los comentarios en `.c` se reservan para detalles internos.

## 7. Criterios de calidad

- Compilacion con `-Wall -Wextra`.
- Manejo defensivo de punteros nulos.
- Invariantes internas en estructuras con contadores (`cantidad`, `tamano`) cuando aplica.
