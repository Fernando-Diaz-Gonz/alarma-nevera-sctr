#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

#include "alarm.h"
#include "alarm_config.h"
#include "door.h"

static const struct adc_dt_spec sensor = ADC_DT_SPEC_GET(DT_PATH(zephyr_user));
static const struct gpio_dt_spec buzzer = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), buzzer_gpios);
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

/* Avisa al hilo de que toca revisar la puerta; no cuenta eventos */
static K_SEM_DEFINE(review_sem, 0, 1);

/* La ISR solo despierta al hilo principal */
static void review_timer_isr(struct k_timer *timer)
{
	ARG_UNUSED(timer);
	k_sem_give(&review_sem);
}

static K_TIMER_DEFINE(review_timer, review_timer_isr, NULL);

static const char *state_name(enum alarm_state state)
{
	switch (state) {
	case ALARM_CLOSED:
		return "CERRADA";
	case ALARM_WAITING:
		return "ESPERA";
	case ALARM_ACTIVE:
		return "ALARMA";
	}
	return "?";
}

static int setup(void)
{
	int err;

	if (!adc_is_ready_dt(&sensor) || !gpio_is_ready_dt(&buzzer) || !gpio_is_ready_dt(&led)) {
		return -ENODEV;
	}

	err = gpio_pin_configure_dt(&buzzer, GPIO_OUTPUT_INACTIVE);
	if (err < 0) {
		return err;
	}
	err = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
	if (err < 0) {
		return err;
	}
	return adc_channel_setup_dt(&sensor);
}

/* Mide la tensión del sensor en mV. El hilo duerme mientras convierte el ADC. */
static int read_sensor(int32_t *mv)
{
	uint16_t raw = 0;
	struct adc_sequence sequence = {
		.buffer = &raw,
		.buffer_size = sizeof(raw),
	};
	int err = adc_sequence_init_dt(&sensor, &sequence);

	if (err < 0) {
		return err;
	}
	err = adc_read_dt(&sensor, &sequence);
	if (err < 0) {
		return err;
	}
	*mv = raw;
	return adc_raw_to_millivolts_dt(&sensor, mv);
}

static int write_outputs(const struct alarm *a)
{
	int buzzer_err = gpio_pin_set_dt(&buzzer, alarm_buzzer_on(a));
	int led_err = gpio_pin_set_dt(&led, alarm_led_on(a));

	return buzzer_err < 0 ? buzzer_err : led_err;
}

/* Bucle de control: solo termina, devolviendo el error, si falla el hardware */
static int run(void)
{
	struct alarm alarm;
	int32_t sensor_mv;
	int err = read_sensor(&sensor_mv);

	if (err < 0) {
		return err;
	}

	/* Si arranca entre los dos umbrales, se supone abierta */
	bool door_open = door_is_open(sensor_mv, true);
	int64_t last_log = k_uptime_get();

	alarm_init(&alarm, door_open, last_log);
	k_timer_start(&review_timer, K_MSEC(ALARM_REVIEW_PERIOD_MS),
		      K_MSEC(ALARM_REVIEW_PERIOD_MS));

	while (true) {
		k_sem_take(&review_sem, K_FOREVER);

		err = read_sensor(&sensor_mv);
		if (err < 0) {
			return err;
		}
		door_open = door_is_open(sensor_mv, door_open);

		enum alarm_state previous = alarm.state;
		int64_t now = k_uptime_get();

		alarm_update(&alarm, door_open, now);

		err = write_outputs(&alarm);
		if (err < 0) {
			return err;
		}

		if (alarm.state != previous) {
			printk("[%lld ms] %s\n", now, state_name(alarm.state));
		}
		if (now - last_log >= SENSOR_LOG_PERIOD_MS) {
			last_log = now;
			printk("sensor: %d mV\n", sensor_mv);
		}
	}
}

int main(void)
{
	printk("Alarma de nevera: T=%d ms, D=%d ms, P=%d ms\n", ALARM_OPEN_LIMIT_MS,
	       ALARM_DEBOUNCE_MS, ALARM_REVIEW_PERIOD_MS);
	printk("Cerrada desde %d mV, abierta hasta %d mV\n", DOOR_CLOSED_MV, DOOR_OPEN_MV);

	int err = setup();

	if (err == 0) {
		err = run();
	}

	/* Solo se llega aquí por un error: parar y apagar todo */
	k_timer_stop(&review_timer);
	(void)gpio_pin_set_dt(&buzzer, 0);
	(void)gpio_pin_set_dt(&led, 0);
	printk("Error de hardware (%d): alarma detenida\n", err);
	return 0;
}
