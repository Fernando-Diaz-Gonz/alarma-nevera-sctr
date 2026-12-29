# 04. Plan de validación

## Pruebas unitarias en el PC

Comprueban la lógica de `src/alarm.c` y `src/door.c` sin placa, simulando la entrada y el reloj.
Se ejecutan desde la raíz con `python tests/run_tests.py` y necesitan GCC (en Windows
sirve el de WSL). Están en `tests/test_alarm.c`, con los mismos números.

| Caso | Requisitos | Situación | Resultado esperado |
|---|---|---|---|
| U01 | RF-01, RF-02 | Puerta cerrada | LED y zumbador apagados |
| U02 | RF-01, RF-02, RT-03 | Apertura estable durante D | LED encendido, sin sonido |
| U03 | RF-03, RF-05 | Apertura inferior a T | No suena; LED apagado al cerrar |
| U04 | RF-03, RF-04 | Apertura que alcanza T | Zumbador y LED encendidos |
| U05 | RF-05 | Cierre durante la alarma | Zumbador y LED apagados |
| U06 | RF-06 | Cierre antes de T y nueva apertura | El tiempo empieza de cero |
| U07 | RF-07 | Arranque con la puerta abierta | Igual que tras una apertura normal |
| U08 | RT-03 | Rebotes al abrir, más cortos que D | No se confirma la apertura |
| U09 | RT-03 | Rebotes al cerrar, más cortos que D | No se confirma el cierre |
| U10 | RF-03, RF-05 | Cierre confirmado en la misma revisión en que vence T | Prevalece el cierre; no suena |
| U11 | RF-03, RT-01 | Revisión retrasada más allá de T | Suena en esa revisión |
| U12 | RF-01, RT-05 | Tensión en los umbrales y más allá | Cerrada con tensión alta, abierta con tensión baja |
| U13 | RT-05 | Tensión entre los dos umbrales | Se conserva el resultado anterior |
| U14 | RT-05 | Entrada a 0 V (cable suelto) | Puerta abierta |

Estas pruebas no sustituyen la compilación con Zephyr ni las pruebas en placa.

## Pruebas en placa

| Caso | Requisitos | Acción | Resultado esperado | Medida real |
|---|---|---|---|---|
| V01 | RF-01, RF-02 | Encender con puerta cerrada | LED y zumbador apagados | Pendiente |
| V02 | RF-02, RF-03 | Abrir y cerrar antes de T | LED encendido al abrir; sin sonido; LED apagado al cerrar | Pendiente |
| V03 | RF-03, RF-04 | Mantener abierta más de T | LED encendido tras el antirrebote; alarma a partir de T | Pendiente |
| V04 | RF-05 | Cerrar mientras suena | LED y alarma apagados tras confirmar el cierre | Pendiente |
| V05 | RF-06 | Cerrar antes de T y volver a abrir | Se reinicia el tiempo | Pendiente |
| V06 | RF-07 | Arrancar con la puerta abierta | LED y después alarma según T | Pendiente |
| V07 | RT-03 | Tapar o descubrir el sensor durante un instante | No se confirma un cambio espurio de duración inferior a D | Pendiente |
| V08 | RT-01, RT-04 | Repetir V03 al menos tres veces y medir | Tiempo de alarma coherente con T y la latencia observada | Pendiente |
| V09 | RT-02 | Revisar las ISR y provocar cambios repetidos | ISR sin esperas bloqueantes; procesamiento en el hilo | Pendiente |
| V10 | RT-05 | Anotar los mV con la puerta cerrada y en la apertura mínima | Quedan a ambos lados de los umbrales, con margen | Pendiente |
| V11 | RT-05 | Soltar el cable de señal con la puerta cerrada | Se detecta puerta abierta | Pendiente |

En V08, indicar si se mide desde la apertura confirmada o desde la apertura física;
en el segundo caso el tiempo incluye también el antirrebote. La consola da el instante
de cada cambio de estado, útil para medir desde la apertura confirmada.

## Registro y evidencias

- Rellenar los resultados solo con valores medidos, nunca por anticipado.
- Anotar placa, sensor, zumbador, versión de Zephyr, commit probado, valores de
  T, D, P y umbrales, método de medida y fecha.
- Guardar en `docs/evidencias` las fotos del cableado, el vídeo o las capturas de la
  demostración y la tabla de tiempos, sin datos personales innecesarios.
