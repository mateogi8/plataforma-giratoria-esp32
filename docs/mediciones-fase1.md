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
## 3. Temperatura con bobinas energizadas en reposo

**Método:** ciclos de 1 vuelta (~6 s a 1500 µs/paso) + 30 s de reposo, durante 3 minutos.
Comparé las bobinas energizadas en reposo (`RETENER = true`) contra apagadas (`RETENER = false`).

**Cálculo previo** (bobina de ~50 Ω, ~1 V de caída en el ULN2003, así que quedan ~4 V en la bobina):
- Con 4096 pasos por vuelta, la fase final es 4096 mod 8 = 0, que es `{1,0,0,0}`: queda **1 bobina** energizada.
- Corriente: 4 V / 50 Ω = 80 mA
- Potencia en la bobina: 4² / 50 = **0,32 W** (con 2 bobinas sería 0,64 W)
- Potencia en el ULN2003: 1 V × 80 mA = 0,08 W

| Condición | Motor | ULN2003 |
|---|---|---|
| Bobinas energizadas en reposo | Tibio | Apenas tibio |
| Bobinas apagadas en reposo | Temperatura ambiente | Temperatura ambiente |

**Conclusiones:**
- Energizado en reposo, el motor disipa 0,32 W de forma continua. En 3 minutos todavía
  no llega a su temperatura final: el calentamiento sigue la exponencial de un circuito
  RC térmico (ΔT = P·Rth·(1 − e^(−t/τth))). En una sesión larga va a calentar más.
- La caja de engranajes de 64:1 casi no se puede mover desde la salida, así que el plato
  no necesita torque de retención. **Decisión: en el modo foto se apagan las bobinas en
  cada parada.**
- La fase en la que frena el motor depende de la cantidad de pasos (n mod 8): puede
  dejar 1 o 2 bobinas energizadas y cambiar la potencia al doble.

## Problemas encontrados
## Problemas encontrados

### 1. `LED_BUILTIN` no declarado al compilar Blink
- **Síntoma:** `'LED_BUILTIN' was not declared in this scope`.
- **Causa:** la placa genérica "ESP32 Dev Module" no define en qué pin está el LED,
  porque cada fabricante lo pone en un lugar distinto.
- **Solución:** `#define LED_BUILTIN 2` (en la NodeMCU-32S, el LED azul está en GPIO2).

### 2. La carga falla con "Failed to communicate with the flash chip"
- **Síntoma:** la carga llegaba al 100 % y después fallaba con
  `Serial data stream stopped: Possible serial noise or corruption`. Antes de eso
  aparecía el aviso de que no se podía comunicar con la memoria flash. Con el cable +
  del ULN2003 desconectado, la carga andaba.
- **Causa:** cableé guiándome por un diagrama de la ESP32 DevKit de **30 pines**, pero
  mi placa es la NodeMCU-32S de **38 pines**, que tiene otra distribución. La masa del
  ULN2003 terminó en **CMD** y la referencia de 3,3 V en **CLK**, que son pines de la
  memoria flash (GPIO6–11).
- **Solución:** volví a cablear leyendo la serigrafía de mi placa. **Regla:** no
  conectar nunca nada a CLK, SD0, SD1, SD2, SD3 ni CMD.
- **Además:** bajé la velocidad de carga a 115200 baudios para que sea más tolerante al
  ruido del motor sobre el USB.

### 3. El LED C del módulo ULN2003 no prende
- **Síntoma:** con el motor girando, los LEDs A, B y D titilan pero el C no.
- **Diagnóstico por eliminación:**
  1. Con IN3 conectado directo a 3V3, el LED C tampoco prende. Esto descarta el GPIO25
     y el código.
  2. Cambié el cable y siguió igual. Esto descarta el cable.
  3. Con una **prueba de paso de onda** (una sola bobina por vez), el motor gira parejo.
     Si el canal 3 estuviera muerto, entre B y D no habría ninguna bobina activa y el
     motor vibraría.
- **Conclusión:** la bobina C funciona y solo está roto el LED. El LED está en paralelo
  con la bobina, así que puede fallar sin afectar al motor.

### 4. La primera medición de pasos por vuelta dio un resultado equivocado
- **Síntoma:** la primera prueba indicaba 4076 pasos, y las siguientes se contradecían
  entre sí.
- **Causa:** el **juego de engranajes**. Al cambiar de sentido, los primeros pasos se
  usan para cerrar el espacio entre dientes y el eje no se mueve. Además, alineaba la
  marca sin un procedimiento fijo.
- **Solución:** medir siempre con el juego cerrado (girar un poco hacia adelante antes
  de alinear), en el mismo sentido y mirando solo la última vuelta. Con ese método:
  **4096 pasos por vuelta**, con reducción de 64:1 exacta.
- **Consecuencia de diseño:** en el modo foto la plataforma va a girar siempre en el
  mismo sentido, para que el juego no afecte las posiciones.

### 5. El Serial Monitor mostraba RPM aunque el motor no giraba
- **Síntoma:** a 700 y 800 µs/paso imprimía tiempos normales mientras el eje estaba
  trabado o perdía pasos.
- **Causa:** `millis()` mide cuánto tarda el programa en mandar los pasos, no si el eje
  giró. Como el sistema es de **lazo abierto**, no tiene forma de saber si el motor
  obedeció.
- **Solución:** verificar la posición real con una marca en el eje.

### 6. Commits con identidad incorrecta
- **Síntoma:** git armó el autor a partir del nombre de la Mac
  (`...@Mateos-MacBook-Pro.local`), así que GitHub no asociaba los commits a mi perfil.
- **Solución:** `git config --global user.name/user.email` con el mail de mi cuenta, y
  después `git commit --amend --reset-author` + `git push --force`. En este caso no hay
  riesgo, porque el repo es solo mío.