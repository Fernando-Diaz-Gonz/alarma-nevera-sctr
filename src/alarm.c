#include "alarm.h"
#include "alarm_config.h"

void alarm_init(struct alarm *a, bool door_open, int64_t now_ms)
{
	a->state = ALARM_CLOSED;
	a->last_open = door_open;
	a->last_change = now_ms;
	a->opened_at = 0;
}

void alarm_update(struct alarm *a, bool door_open, int64_t now_ms)
{
	/* Antirrebote: cada cambio de lectura reinicia la cuenta de D */
	if (door_open != a->last_open) {
		a->last_open = door_open;
		a->last_change = now_ms;
	}

	bool stable = (now_ms - a->last_change) >= ALARM_DEBOUNCE_MS;

	switch (a->state) {
	case ALARM_CLOSED:
		if (stable && door_open) {
			a->state = ALARM_WAITING;
			a->opened_at = now_ms;
		}
		break;

	case ALARM_WAITING:
		/* El cierre se mira antes que T: si coinciden, no suena */
		if (stable && !door_open) {
			a->state = ALARM_CLOSED;
		} else if (now_ms - a->opened_at >= ALARM_OPEN_LIMIT_MS) {
			a->state = ALARM_ACTIVE;
		}
		break;

	case ALARM_ACTIVE:
		if (stable && !door_open) {
			a->state = ALARM_CLOSED;
		}
		break;
	}
}

bool alarm_led_on(const struct alarm *a)
{
	return a->state != ALARM_CLOSED;
}

bool alarm_buzzer_on(const struct alarm *a)
{
	return a->state == ALARM_ACTIVE;
}
