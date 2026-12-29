#ifndef ALARM_CONFIG_H
#define ALARM_CONFIG_H

/* T: tiempo máximo con la puerta abierta antes de sonar */
#define ALARM_OPEN_LIMIT_MS 5000

/* D: tiempo que debe mantenerse estable la lectura para aceptar un cambio.
 * El sensor mide cada 38 ms (hasta 48): D abarca al menos tres medidas. */
#define ALARM_DEBOUNCE_MS 150

/* P: periodo de revisión del sensor y del tiempo */
#define ALARM_REVIEW_PERIOD_MS 10

/* Umbrales del sensor GP2Y0A21, en mV. Ajustar con el montaje real:
 * a partir de DOOR_CLOSED_MV está cerrada (unos 15 cm o menos);
 * hasta DOOR_OPEN_MV está abierta (unos 20 cm o más). */
#define DOOR_CLOSED_MV 1600
#define DOOR_OPEN_MV   1300

/* Cada cuánto se escribe la tensión del sensor por consola, para calibrar */
#define SENSOR_LOG_PERIOD_MS 1000

#endif
