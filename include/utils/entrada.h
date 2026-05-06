#ifndef ENTRADA_H
#define ENTRADA_H

#include <stdbool.h>

/**
 * @brief Lee un entero de forma segura desde la entrada estándar.
 *
 * @param mensaje Mensaje a mostrar antes de leer.
 * @param valor Puntero donde se almacenará el entero leído.
 * @return true si se leyó un entero válido, false en caso contrario.
 */
bool entrada_leer_entero(const char *mensaje, int *valor);

/**
 * @brief Lee un flotante de forma segura desde la entrada estándar.
 *
 * @param mensaje Mensaje a mostrar antes de leer.
 * @param valor Puntero donde se almacenará el flotante leído.
 * @return true si se leyó un flotante válido, false en caso contrario.
 */
bool entrada_leer_flotante(const char *mensaje, float *valor);

/**
 * @brief Pausa la ejecución hasta que el usuario presione Enter.
 */
void entrada_pausar(void);

#endif /* ENTRADA_H */
