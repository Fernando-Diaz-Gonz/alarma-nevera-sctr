# 02. Hardware

## Componentes

- Raspberry Pi Pico original (RP2040, sin W), como en el laboratorio 07 (por confirmar).
- Sensor de distancia por infrarrojos Sharp GP2Y0A21YK0F, con salida analógica.
- Resistencia de 1 kΩ en serie con la salida del sensor y condensador de 10 µF o más
  en su alimentación.
- LED integrado de la Pico, GP25, descrito por el alias `led0`.
- Zumbador TMB12A03 (confirmado).
- Etapa de mando del zumbador: transistor NPN (por ejemplo, 2N2222), resistencia de
  1 kΩ y diodo (por ejemplo, 1N4148).

### Sensor GP2Y0A21YK0F

| Característica | Valor |
|---|---|
| Alimentación | 4,5 a 5,5 V |
| Consumo medio | 30 mA (máximo 40 mA) |
| Alcance | 10 a 80 cm |
| Salida | Unos 2,3 V a 10 cm; 1,65 V a 15 cm; 1,3 V a 20 cm; 0,4 V a 80 cm |
| Periodo de medida | 38,3 ± 9,6 ms |

Fuente: [hoja de datos de Sharp](https://global.sharp/products/device/lineup/data/pdf/datasheet/gp2y0a21yk_e.pdf).

- **Cuanto más cerca, más tensión**, pero solo a partir de unos 6 cm. Por debajo la
  tensión vuelve a caer y una puerta muy cercana parecería lejana.
- **La tensión máxima de la curva es de unos 3,15 V**, dentro de los 3,3 V del ADC. La
  resistencia de 1 kΩ es una protección adicional del pin.

### Zumbador TMB12A03

| Característica | Valor |
|---|---|
| Tipo | Activo, electromagnético, con oscilador interno |
| Tensión nominal | 3 V (margen de 1,5 a 4 V) |
| Consumo | Unos 30 mA |
| Frecuencia | Unos 2,3 kHz, fija |

Los valores proceden de fichas de distribuidores; contrastarlos con la hoja de datos
del fabricante de la unidad comprada.

Al ser activo, suena con solo aplicarle tensión: basta una salida digital, sin PWM.
No se conectará directamente a GP15, porque sus 30 mA superan los 12 mA del nivel de
salida más alto configurable en el RP2040. GP15 solo gobernará el transistor.

## Conexiones

| Señal | GPIO | Pin físico Pico | Configuración |
|---|---:|---:|---|
| Salida del sensor (Vo) | GP26 / ADC0 | 31 | Entrada analógica con pull-down interno, mediante 1 kΩ |
| Masa del sensor | GND | 38 | GND del sensor |
| Alimentación del sensor | VBUS (5 V) | 40 | Vcc del sensor |
| Alarma | GP15 | 20 | Salida activa alto, a la base del transistor mediante 1 kΩ |
| Alimentación zumbador | 3V3(OUT) | 36 | Positivo del zumbador |
| LED | GP25 | Interno | Salida lógica mediante `led0` |

```text
Sensor 1 (Vo)  ---- 1 kΩ ---- GP26
Sensor 2 (GND) ---- GND
Sensor 3 (Vcc) ---- VBUS (5 V)
Condensador de 10 µF entre Vcc y GND, junto al sensor (- a GND)

3V3(OUT) ---- (+) zumbador (-) ---- colector NPN
GP15 ---- 1 kΩ ---- base NPN
GND  ---- emisor NPN
Diodo en paralelo con el zumbador: cátodo (banda) a 3V3, ánodo al colector

GP25 ---- LED integrado
```

VBUS solo tiene 5 V con la Pico alimentada por USB. Si el cable de señal se suelta, el
pull-down lleva la entrada a 0 V: se lee como puerta abierta y suena la alarma.

### Colocación y calibración

1. Fijar el sensor mirando a la puerta, de modo que cerrada quede a unos 12 cm
   (nunca a menos de 10) y abierta a más de 20, o fuera de su vista.
2. Anotar los mV que aparecen por consola con la puerta cerrada y con la apertura
   mínima que se quiera detectar.
3. Repartir los umbrales entre ambos valores, por ejemplo a 1/3 y 2/3 de la diferencia,
   en `include/alarm_config.h`.

Evitar que otro objeto pueda quedar delante del sensor: parecería la puerta cerrada.

### Montaje provisional sin transistor

Solo para pruebas breves, mientras no se disponga del transistor:

```text
GP15 ---- 100 Ω ---- (+) zumbador (-) ---- GND
```

La resistencia reduce la corriente a unos 16 mA (estimación, tomando el zumbador como
100 Ω), que sigue por encima de los 12 mA del nivel de salida más alto del RP2040.
Puede sonar más flojo y no debe quedar como montaje definitivo. El firmware es el mismo.

## Comprobaciones antes de conectar

- **Sensor:** identificar las patillas por su posición (1 = Vo, 2 = GND, 3 = Vcc), no por
  el color de los cables. Los 5 V van solo a Vcc, nunca a un GPIO.
- **Zumbador:** respetar la polaridad y alimentarlo a 3,3 V, nunca a los 5 V de VBUS.
- **Transistor:** comprobar en su hoja de datos el orden de las patillas, que cambia
  según el modelo.
- **Diodo:** comprobar su sentido; al revés cortocircuitaría la alimentación al sonar.
- **GPIO:** no aplicarles 5 V ni conectarles directamente una carga de potencia.

## Si cambian los componentes

- La asignación y polaridad de pines se definirá en `app.overlay`.
- Un zumbador pasivo necesitaría PWM, no solo una salida fija.
- Otro sensor obligará a cambiar la lectura en `main.c` y `door.c`. La lógica temporal
  de `alarm.c` se mantiene mientras reciba un booleano de puerta abierta.
