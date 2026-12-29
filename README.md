# Alarma de puerta abierta (Nevera) - SCTR

Prototipo que avisa cuando la puerta de una nevera se queda abierta demasiado tiempo.
Usa una Raspberry Pi Pico con Zephyr y es un proyecto de Sistemas de Control en Tiempo
Real (Grado en Ingeniería Electrónica Industrial y Automática, UVigo).

> **Estado:** el código compila y pasa las pruebas en el PC; falta probarlo en la placa.

## Funcionamiento

| Situación | LED | Zumbador |
|---|---|---|
| Puerta cerrada | Apagado | Apagado |
| Puerta abierta menos de 5 s | Encendido | Apagado |
| Puerta abierta 5 s o más | Encendido | Encendido |

Al cerrar la puerta se apaga todo y el tiempo vuelve a cero. Los 5 s son un valor
inicial, configurable.

## Hardware previsto

- Raspberry Pi Pico (RP2040)
- Sensor de distancia Sharp GP2Y0A21 apuntando a la puerta: salida a GP26, alimentado a 5 V
- Zumbador activo TMB12A03, gobernado desde GP15 mediante un transistor NPN
- LED integrado de la placa: GP25

Antes de conectar nada, consultar [el montaje, las comprobaciones y la calibración](specs/02-hardware.md).

## Probar la lógica en el PC

```text
python tests/run_tests.py
```

Necesita GCC. En Windows, si no está instalado, el script usa el de WSL.

## Compilar y grabar

Desde el espacio de trabajo de Zephyr (en WSL o Linux) y con su entorno activado:

```bash
cd ~/zephyrproject
source .venv/bin/activate
west build -p auto -b rpi_pico -S cdc-acm-console -d ~/build-alarma RUTA_DE_ESTE_REPO
```

`-S cdc-acm-console` envía los mensajes por el propio USB de la Pico. Compilado con
Zephyr 4.5.0 y su SDK 1.0.1.

Para grabar, conectar la Pico manteniendo pulsado BOOTSEL y copiar
`~/build-alarma/zephyr/zephyr.uf2` en la unidad `RPI-RP2` que aparece.

Los tiempos y los umbrales del sensor se cambian en [include/alarm_config.h](include/alarm_config.h) y los pines
en [app.overlay](app.overlay).

## Documentación

- [Requisitos](specs/01-requisitos.md)
- [Hardware](specs/02-hardware.md)
- [Diseño](specs/03-diseno.md)
- [Plan de validación](specs/04-validacion.md)

## Próximos pasos

- [ ] Colocar el sensor, calibrar sus umbrales y confirmar los tiempos
- [x] Implementar la lógica de la alarma y sus pruebas unitarias
- [x] Crear el proyecto Zephyr con sensor, LED y salida del zumbador
- [ ] Montar el zumbador con su transistor
- [ ] Validar en la placa y medir tiempos
