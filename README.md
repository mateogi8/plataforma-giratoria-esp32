# plataforma-giratoria-esp32

Plataforma giratoria para fotografía de producto con ESP32, motor paso a paso 28BYJ-48 y piezas impresas en 3D.

## Objetivo

- **Modo video:** giro continuo con velocidad regulable por potenciómetro.
- **Modo foto 360°:** avanza en N paradas iguales (por ejemplo, 24 de 15°), frena en cada una y avisa con un buzzer para sacar la foto.
- **Control remoto IR:** arrancar, frenar y cambiar de modo sin tocar la plataforma.

## Hardware

- NodeMCU-32S (ESP32, 38 pines, USB-C)
- Motor paso a paso 28BYJ-48 (5 V) + driver ULN2003
- Piezas diseñadas en Fusion 360 e impresas en una Bambu Lab A1 *(fase 3)*

## Estado del proyecto

| Fase | Contenido | Estado |
|---|---|---|
| 1 | Control del motor con secuencia de medio paso propia, diagnóstico de hardware y caracterización (pasos por vuelta, velocidad límite, temperatura) | ✅ [Mediciones](docs/mediciones-fase1.md) |
| 2 | Potenciómetro, botones, rampas de aceleración y máquina de estados (modos video y foto) | ⏳ |
| 3 | Diseño mecánico: base, plato, engranajes y rulemanes | ⏳ |
| 4 | Control remoto IR y armado final | ⏳ |
| 5 | Documentación final: fotos, GIF y mediciones | ⏳ |

## Resultados de la fase 1

- **4096 medios pasos por vuelta** (reducción de 64:1 exacta, medida con el juego de engranajes cerrado).
- **Límite de velocidad sin rampa:** 900 µs por paso (~16 RPM). Valor de trabajo: 1200 µs (~12 RPM).
- **En reposo con las bobinas energizadas el motor disipa 0,32 W.** Por eso en el modo foto se apagan las bobinas en cada parada.

## Estructura del repositorio

```
firmware/    sketches de Arduino por fase
hardware/    esquemático y cálculos
mecanica/    archivos de Fusion 360 y 3MF
docs/        mediciones, fotos y GIFs
```

## Licencia

MIT
