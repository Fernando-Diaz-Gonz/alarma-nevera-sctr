# 03. Diseño software y tiempo real

## Máquina de estados

```mermaid
stateDiagram-v2
    [*] --> Cerrada
    Cerrada --> Espera: apertura confirmada / iniciar tiempo
    Espera --> Cerrada: cierre confirmado / reiniciar
    Espera --> Alarma: tiempo >= T
    Alarma --> Cerrada: cierre confirmado / reiniciar
```

| Estado | LED | Zumbador |
|---|---:|---:|
| CERRADA | 0 | 0 |
| ESPERA | 1 | 0 |
| ALARMA | 1 | 1 |

Si en una misma revisión se confirma el cierre y vence T, tendrá prioridad el cierre.

## Arquitectura

```mermaid
flowchart TD
    T[Temporizador periódico P] --> IT[ISR de expiración]
    IT --> S[Semáforo binario]
    S --> H[Hilo principal]
    H --> L[Leer sensor por ADC y reloj]
    L --> U[Umbrales: abierta o cerrada]
    U --> F[Filtro y máquina de estados]
    F --> O[Aplicar LED y zumbador]
```

- El temporizador periódico despierta al hilo cada P; su ISR solo llama a `k_sem_give`.
- No hay interrupción del sensor: su salida es analógica y debe muestrearse. Durante la
  conversión del ADC el hilo queda bloqueado, sin ocupar la CPU.
- La puerta se considera cerrada por encima de un umbral y abierta por debajo de otro
  menor. Entre ambos se conserva el resultado anterior (histéresis).
- El sensor da una medida nueva cada 38 ms aproximadamente. D es mayor que tres medidas
  para que una sola lectura errónea no cambie el estado.
- El hilo principal usará `k_sem_take` con `K_FOREVER`; no habrá espera ocupada.
- El semáforo binario puede agrupar eventos: solo avisa de que hay que hacer una
  nueva lectura, no cuenta los flancos.
- El tiempo se calculará con `k_uptime_get`, nunca multiplicando el número de avisos por P.
- El hilo será el único propietario de la máquina de estados y de las salidas; las
  ISR no accederán a ellas, por lo que no se necesita un mutex.
- El filtro confirma valores observados estables; no garantiza detectar pulsos que
  empiecen y terminen entre dos medidas del sensor.
- Cada cambio de estado se escribirá por consola con su instante en ms y, cada segundo,
  la tensión del sensor.
- Ante un error de inicialización, lectura o escritura se intentará apagar el
  zumbador y el LED, se informará por consola y se detendrá el hilo.

## Estructura del código

| Archivo | Responsabilidad |
|---|---|
| `src/main.c` | Parte de Zephyr: ADC, temporizador, ISR, semáforo y salidas |
| `src/door.c`, `include/door.h` | Umbrales: de tensión del sensor a puerta abierta o cerrada |
| `src/alarm.c` | Antirrebote, tiempos y estados; C independiente del hardware |
| `include/alarm.h` | Interfaz de la lógica |
| `include/alarm_config.h` | Parámetros T, D y P, y umbrales del sensor |
| `tests/test_alarm.c` | Pruebas unitarias de la lógica en el PC |
| `tests/run_tests.py` | Compila y ejecuta las pruebas con GCC |
| `app.overlay` | Pines, polaridades y canal del ADC |
| `prj.conf` | Funcionalidades de Zephyr habilitadas |
| `CMakeLists.txt` | Compilación del proyecto Zephyr |

`alarm.c` recibirá si la puerta se ve abierta y el instante actual, y devolverá el estado de
las salidas. No llamará a Zephyr, así que podrá probarse en el PC sin la placa.

## Orden de implementación

1. Lógica (`alarm.c`, `alarm.h`, `alarm_config.h`) y sus pruebas unitarias.
2. Proyecto Zephyr mínimo que compile y encienda el LED de la Pico.
3. Lectura del sensor por ADC, temporizador y semáforo, conectados a la lógica.
4. Salida digital del zumbador (TMB12A03, sin PWM) a través del transistor.
5. Pruebas en placa y medida de tiempos.

## Tiempos esperados

- **Aceptar un cambio de la puerta:** hasta unos 50 ms de medida del sensor, más D, más el
  retraso de muestreo y planificación.
- **Activar la alarma:** T desde la apertura confirmada, más el retraso de revisión y
  planificación.

Son estimaciones de diseño: los tiempos reales deberán medirse en la placa.
