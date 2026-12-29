/* Convierte la tensión del sensor de distancia en puerta abierta o cerrada. */
#ifndef DOOR_H
#define DOOR_H

#include <stdbool.h>
#include <stdint.h>

/* Más tensión = más cerca. was_open es el resultado anterior: se conserva
 * entre los dos umbrales, para que el ruido no haga oscilar la lectura. */
bool door_is_open(int32_t sensor_mv, bool was_open);

#endif
