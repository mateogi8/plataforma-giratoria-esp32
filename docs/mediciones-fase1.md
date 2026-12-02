# Fase 1: mediciones y pruebas

## Setup
- Placa: NodeMCU-32S (38 pines, USB-C), core arduino-esp32 3.x
- Motor: 28BYJ-48 5 V + driver ULN2003
- Pines: IN1-IN4 → GPIO32, 33, 25, 26 · + → 5V · − → GND

## 1. Pasos por vuelta
| Valor | Resultado tras 10 vueltas (juego cerrado, mismo sentido) |
|---|---|
| 4096 | Vuelve a la marca |
| 4076 | Queda ~18° atrás (teórico: 200 pasos × 0,088° = 17,6°) |

Conclusión: este 28BYJ-48 tiene reducción 64:1 exacta (4096 medios pasos por vuelta).
La primera medición dio al revés por el juego de engranajes: hay que medir siempre
con el juego cerrado y en el mismo sentido.
## 2. Velocidad máxima

**Método:** bajé `US_POR_PASO` (tiempo entre medios pasos) y, en cada valor, verifiqué
que la aguja volviera a la marca después de una vuelta de ida y una de vuelta. También
escuché el sonido y frené el eje con los dedos para notar si perdía fuerza.

| us/paso | Tiempo/vuelta (Serial) | RPM | Resultado real |
|---|---|---|---|
| 1500 | 6,15 s | 9,8 | Gira limpio |
| 1200 | 4,90 s | 12,2 | Gira limpio |
| 1000 | 4,09 s | 14,7 | Gira limpio |
| **900** | **3,68 s** | **16,3** | **Gira limpio: límite arrancando sin rampa** |
| 800 | 3,27 s* | 18,3* | Pierde pasos: no vuelve a la marca y algunas vueltas no las completa |
| 750 | — | — | Se desincroniza: vibra y zumba, avanza solo unos grados |
| 700 | 2,87 s* | 20,9* | Se desincroniza |

\* Tiempo del programa, no del eje: el motor no seguía la secuencia.

**Tiempo teórico:** 4096 × us/paso. Lo medido coincide, con unos milisegundos de más
por el tiempo de ejecución del código.

**Valor de trabajo elegido: 1200 µs (~12 RPM),** con un 33 % de margen sobre el límite,
porque la carga, la temperatura y la tensión del USB varían.

### Por qué existe un límite
Cada bobina es un circuito RL: la corriente sube como i(t) = V/R · (1 − e^(−t/τ)), con
τ = L/R. Si el paso dura poco comparado con τ, la corriente no llega a su valor final y
el torque cae. Además, el programa arranca de golpe a la velocidad final, sin rampa de
aceleración, y la inercia del rotor hace más difícil arrancar que mantener la velocidad.
La temperatura también influye: al calentarse, la resistencia de las bobinas sube y la
corriente baja.

### Lo que aprendí
- **El Serial Monitor no confirma el movimiento.** A 700 y 800 µs imprimía tiempos
  normales con el eje trabado: `millis()` mide cuánto tarda el programa, no si el eje
  giró. En lazo abierto hay que verificar la posición real.
- **El cronómetro manual tiene ~0,5 s de error** por el tiempo de reacción (a 1200 µs
  medí 5,40 s contra 4,90 s del ESP32). Para medir tiempos me quedo con `millis()`,
  que se basa en el cristal de 40 MHz.
- **El juego de engranajes se confunde con pasos perdidos.** Como la prueba invierte el
  sentido, conviene comparar contra una referencia lenta (1500 µs) antes de decir que se
  pierden pasos.
## 3. Temperatura
- Con las bobinas apagadas en reposo:
- Con las bobinas energizadas 2 minutos:

## Problemas encontrados
- **Error de carga "Failed to communicate with the flash chip":** usé un diagrama de pines de la placa de 30 pines y la masa del ULN2003 terminó en CMD, un pin de la flash. Lo resolví cableando según la serigrafía de mi placa.
- **LED C del módulo no prende:** descarté el cable y la entrada (con 3V3 directo tampoco prende). Con una prueba de paso de onda confirmé que la bobina C funciona: solo está roto el LED.