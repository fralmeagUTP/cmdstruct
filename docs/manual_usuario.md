# Manual de Usuario - Demostrador de Estructuras

## Interfaz Principal
Al ejecutar `consola_estructuras.exe`, verás el menú principal. Puedes navegar usando las teclas numéricas y presionando Enter.
Si ingresas letras o valores inválidos, el sistema te pedirá que reingreses la opción sin cerrarse.

## Módulo de Árboles
Selecciona la opción `2. Arboles` en el menú principal. Verás:
1. **Árbol Binario de Búsqueda - ABB**
2. **Árbol AVL**
3. **Árbol Rojo-Negro**
4. **Montículo Binario**

Elige el que desees probar. Dentro de cada submenú operativo encontrarás opciones para:
- **Insertar valor:** Te pedirá un número entero para ingresar en la estructura. Se rechazarán duplicados de acuerdo a las reglas del TAD.
- **Buscar valor:** Comprobará si el valor dado existe. En el AVL, también reportará el factor de equilibrio del nodo.
- **Eliminar valor:** Eliminará un valor existente, reestructurando el árbol internamente según proceda (rotaciones en AVL, recoloreo en RN).
- **Recorridos:** (Inorden, Preorden, Postorden). Mostrando los valores separados por espacios.
- **Métricas:** Muestra número de hojas, tamaño, altura, validación del árbol, y su mínimo y máximo.
- **Representación:** Imprimirá en pantalla un recorrido de niveles del árbol, especificando nivel y (en el caso del Rojo-Negro) el color asignado.
- **Reiniciar:** Vacia y limpia el árbol actual.

Para salir de un submenú de árbol y regresar al menú anterior, usa siempre la opción `0`.

### Submenú Montículo Binario
Al elegir la opción `4. Monticulo Binario` podrás instanciar un Heap y seleccionar si quieres que la raíz concentre el valor menor (Min-Heap) o el valor mayor (Max-Heap). Sus opciones incluyen construir desde un arreglo, insertar dinámicamente y extraer la raíz sucesivamente, preservando siempre la propiedad de montículo.

## Módulo de Tablas Hash
Seleccionando la opción `7. Tablas hash` dentro del menú de Estructuras Secuenciales podrás instanciar una tabla hash con resolución de colisiones por encadenamiento separado. Podrás:
- **Crear o reiniciar tabla**: Define la capacidad en buckets de la tabla.
- **Insertar clave-valor**: Guarda pares de números enteros. Las claves repetidas actualizan el valor.
- **Consultas**: Busca una clave para obtener su valor, o simplemente verificar si existe.
- **Estadísticas y visualización**: Revisa el factor de carga, cantidad de colisiones y cómo están distribuidos los buckets.

## Pruebas
Si cuentas con la herramienta `make`, ejecuta `make test` en la consola para disparar la suite de pruebas unitarias y de integración que garantizarán el buen funcionamiento en segundo plano.
