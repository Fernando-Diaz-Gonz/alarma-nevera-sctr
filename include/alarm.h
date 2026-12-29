/* Lógica de la alarma, independiente de Zephyr y del hardware. */
#ifndef ALARM_H
#define ALARM_H

#include <stdbool.h>
#include <stdint.h>

enum alarm_state {
	ALARM_CLOSED,  /* puerta cerrada: todo apagado */
	ALARM_WAITING, /* puerta abierta, aún no ha pasado T: solo LED */
	ALARM_ACTIVE,  /* puerta abierta durante T o más: LED y zumbador */
};

struct alarm {
	enum alarm_state state;
	bool last_open;        /* última lectura del sensor, sin filtrar */
	int64_t last_change;   /* instante en que cambió esa lectura */
	int64_t opened_at;     /* instante en que se confirmó la apertura */
};

/* Empieza en CERRADA; si la puerta ya está abierta, se confirmará tras D. */
void alarm_init(struct alarm *a, bool door_open, int64_t now_ms);

/* Procesa una lectura del sensor tomada en el instante now_ms. */
void alarm_update(struct alarm *a, bool door_open, int64_t now_ms);

bool alarm_led_on(const struct alarm *a);
bool alarm_buzzer_on(const struct alarm *a);

#endif
