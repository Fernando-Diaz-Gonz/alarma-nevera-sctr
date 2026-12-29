# 01. Requisitos

## Alcance

Prototipo de alarma de puerta abierta para una nevera, desarrollado en Sistemas de
Control en Tiempo Real (Grado en Ingeniería Electrónica Industrial y Automática, UVigo).
Fuente de los requisitos de partida: guía «labs - guías proyecto», diapositiva 10.
No se incluyen conexión a red, alimentación de respaldo ni medidas de seguridad certificadas.

## Requisitos funcionales

| ID | Requisito | Criterio de aceptación |
|---|---|---|
| RF-01 | Detectar si la puerta está abierta o cerrada. | El estado interno coincide con la posición estable de la puerta. |
| RF-02 | Encender el LED mientras la puerta esté abierta. | LED encendido tanto en espera como en alarma; apagado al cerrar. |
| RF-03 | Detectar una apertura continua de duración igual o superior a T. | No hay sonido antes de T; al alcanzarse T con la puerta abierta se solicita sonido. |
| RF-04 | Activar la alarma sonora al cumplirse RF-03. | Zumbador y LED encendidos mientras la puerta siga abierta. |
| RF-05 | Desactivar la alarma cuando se cierre la puerta. | LED y zumbador apagados tras confirmar el cierre. |
| RF-06 | Reiniciar la temporización después de cada cierre. | Una nueva apertura debe durar T por sí sola. |
| RF-07 | Detectar si la puerta ya está abierta al arrancar. | Tras confirmar la entrada abierta, el comportamiento es el mismo que tras abrirla. |

RF-06 y RF-07 concretan casos límite no detallados explícitamente en la guía.

## Requisitos de implementación

| ID | Requisito | Criterio de aceptación |
|---|---|---|
| RT-01 | Usar Zephyr y su reloj monotónico para medir tiempos, sin espera activa. | La temporización usa `k_uptime_get` y el hilo espera en un semáforo. |
| RT-02 | Procesar la entrada en un hilo, con ISR breve. | La ISR del temporizador solo señala el semáforo; el hilo lee el sensor, decide y escribe las salidas. |
| RT-03 | Filtrar el ruido y las lecturas espurias del sensor. | Un cambio solo se acepta si las muestras observadas son coherentes durante D. |
| RT-04 | Revisar periódicamente la entrada y el tiempo transcurrido. | Temporizador periódico de P ms, sin contar iteraciones como tiempo. |
| RT-05 | Detectar la puerta con el sensor de distancia Sharp GP2Y0A21. | Lectura por ADC y dos umbrales; entre ambos se conserva el resultado anterior. |

## Parámetros

| Parámetro | Valor inicial |
|---|---:|
| T: apertura máxima permitida | 5000 ms |
| D: intervalo de confirmación (antirrebote) | 150 ms |
| P: intervalo de revisión | 10 ms |
| Umbral de puerta cerrada | 1600 mV o más (unos 15 cm o menos) |
| Umbral de puerta abierta | 1300 mV o menos (unos 20 cm o más) |

Se definen en `include/alarm_config.h`. Son valores propuestos, no proceden del
enunciado. D abarca al menos tres medidas del sensor, que tarda hasta 48 ms en cada una.
Los umbrales deben ajustarse con el montaje real. T se mide desde la confirmación de una apertura estable; el cierre
también se confirma por antirrebote.

## Decisiones pendientes

| Decisión | Propuesta de partida |
|---|---|
| Valores de T, D y P | Los de la tabla anterior; un T corto facilita la demostración. |
| Qué hacer si T vence mientras se está confirmando un cierre | Aceptar que suene hasta confirmar el cierre (como máximo, unos D ms). |
| Umbrales del sensor | Calibrar según [02-hardware.md](02-hardware.md). |
