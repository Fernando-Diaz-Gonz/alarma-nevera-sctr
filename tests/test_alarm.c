/* Pruebas de la lógica en el PC. Los casos U01-U14 están en specs/04-validacion.md */
#include <stdio.h>

#include "alarm.h"
#include "alarm_config.h"
#include "door.h"

#define T ALARM_OPEN_LIMIT_MS
#define D ALARM_DEBOUNCE_MS

static int failures;

#define CHECK(cond)                                                                                \
	do {                                                                                       \
		if (!(cond)) {                                                                     \
			printf("  fallo en la linea %d: %s\n", __LINE__, #cond);                   \
			failures++;                                                                \
		}                                                                                  \
	} while (0)

static struct alarm a;
static int64_t now;

static void boot(bool open)
{
	now = 1000;
	alarm_init(&a, open, now);
}

/* Mantiene la puerta en una posición durante ms, revisando cada milisegundo.
 * La primera lectura se hace sin avanzar el reloj: el cambio ocurre en now. */
static void hold(bool open, int64_t ms)
{
	alarm_update(&a, open, now);
	for (int64_t i = 0; i < ms; i++) {
		now++;
		alarm_update(&a, open, now);
	}
}

static bool outputs(bool led, bool buzzer)
{
	return alarm_led_on(&a) == led && alarm_buzzer_on(&a) == buzzer;
}

static void u01_closed(void)
{
	boot(false);
	CHECK(outputs(false, false));
	hold(false, 2 * T);
	CHECK(outputs(false, false));
}

static void u02_open_led(void)
{
	boot(false);
	hold(true, D - 1);
	CHECK(outputs(false, false));
	hold(true, 1);
	CHECK(outputs(true, false));
}

static void u03_short_open(void)
{
	boot(false);
	hold(true, T - 1);
	CHECK(outputs(true, false));
	hold(false, D);
	CHECK(outputs(false, false));
	hold(false, 2 * T);
	CHECK(outputs(false, false));
}

static void u04_timeout(void)
{
	boot(false);
	hold(true, D + T - 1);
	CHECK(outputs(true, false));
	hold(true, 1);
	CHECK(outputs(true, true));
	hold(true, 3 * T);
	CHECK(outputs(true, true));
}

static void u05_close_while_active(void)
{
	boot(false);
	hold(true, D + T);
	hold(false, D - 1);
	CHECK(outputs(true, true));
	hold(false, 1);
	CHECK(outputs(false, false));
}

static void u06_restart(void)
{
	boot(false);
	hold(true, D + T / 2);
	hold(false, D);
	CHECK(outputs(false, false));
	hold(true, D + T - 1);
	CHECK(outputs(true, false));
	hold(true, 1);
	CHECK(outputs(true, true));
}

static void u07_boot_open(void)
{
	boot(true);
	CHECK(outputs(false, false));
	hold(true, D);
	CHECK(outputs(true, false));
	hold(true, T - 1);
	CHECK(outputs(true, false));
	hold(true, 1);
	CHECK(outputs(true, true));
}

static void u08_bounce_open(void)
{
	boot(false);
	for (int i = 0; i < 10; i++) {
		hold(true, D - 1);
		CHECK(outputs(false, false));
		hold(false, D - 1);
		CHECK(outputs(false, false));
	}
}

static void u09_bounce_close(void)
{
	boot(false);
	hold(true, D + T);
	for (int i = 0; i < 10; i++) {
		hold(false, D - 1);
		CHECK(outputs(true, true));
		hold(true, D - 1);
		CHECK(outputs(true, true));
	}
}

static void u10_close_at_timeout(void)
{
	boot(false);
	hold(true, D);             /* apertura confirmada: empieza T */
	hold(true, T - D);         /* faltan D ms para T */
	hold(false, D - 1);
	CHECK(outputs(true, false));
	hold(false, 1);            /* coinciden el cierre confirmado y T */
	CHECK(outputs(false, false));
}

static void u11_late_review(void)
{
	boot(false);
	hold(true, D);
	now += 2 * T;              /* el hilo no se ejecuta durante 2T */
	alarm_update(&a, true, now);
	CHECK(outputs(true, true));
}

static void u12_door_thresholds(void)
{
	CHECK(!door_is_open(DOOR_CLOSED_MV, true));
	CHECK(!door_is_open(3150, true));
	CHECK(door_is_open(DOOR_OPEN_MV, false));
	CHECK(door_is_open(400, false));
}

static void u13_door_hysteresis(void)
{
	CHECK(door_is_open(DOOR_CLOSED_MV - 1, true));
	CHECK(!door_is_open(DOOR_CLOSED_MV - 1, false));
	CHECK(door_is_open(DOOR_OPEN_MV + 1, true));
	CHECK(!door_is_open(DOOR_OPEN_MV + 1, false));
}

static void u14_sensor_unplugged(void)
{
	CHECK(door_is_open(0, false));
	CHECK(door_is_open(-5, false));
}

#define RUN(test)                                                                                  \
	do {                                                                                       \
		int before = failures;                                                             \
		test();                                                                            \
		printf("%-24s %s\n", #test, failures == before ? "OK" : "FALLO");                  \
		total++;                                                                           \
		passed += failures == before;                                                      \
	} while (0)

int main(void)
{
	int total = 0;
	int passed = 0;

	RUN(u01_closed);
	RUN(u02_open_led);
	RUN(u03_short_open);
	RUN(u04_timeout);
	RUN(u05_close_while_active);
	RUN(u06_restart);
	RUN(u07_boot_open);
	RUN(u08_bounce_open);
	RUN(u09_bounce_close);
	RUN(u10_close_at_timeout);
	RUN(u11_late_review);
	RUN(u12_door_thresholds);
	RUN(u13_door_hysteresis);
	RUN(u14_sensor_unplugged);

	printf("%d/%d pruebas superadas\n", passed, total);
	return passed == total ? 0 : 1;
}
