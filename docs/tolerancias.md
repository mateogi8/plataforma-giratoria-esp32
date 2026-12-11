# Tolerancias de impresión — Bambu Lab A1 (boquilla 0,4 mm)

Valores medidos con probetas reales. Se aplican a todos los diseños nuevos del proyecto.

## Agujeros chicos sobre ejes (Ø ≈ 5 mm)

**Problema:** el piñón v01 (agujero Ø5,15 mm, caras planas a 3,10 mm) no entró en el eje del 28BYJ-48 (nominal Ø5,0 mm, caras a 3,0 mm). Los agujeros chicos impresos salen más chicos que el modelo: el extrusor redondea las curvas cerradas y el plástico se contrae hacia adentro.

**Probeta:** `mecanica/pinones_prueba_v02.3mf`. Tres piñones iguales con distinta holgura, identificados con puntos en la cara superior.

Parámetros de impresión: capa 0,16 mm, 3 paredes, relleno 30 %, sin soportes, compensación de pata de elefante 0,15 mm.

| Variante | Marca | Ø agujero | Caras planas | Resultado |
|---|---|---|---|---|
| v02-1 | 1 punto | 5,30 mm | 3,20 mm | No entra |
| v02-2 | 2 puntos | 5,40 mm | 3,30 mm | No entra |
| v02-3 | 3 puntos | 5,50 mm | 3,40 mm | **Entra** ✅ |

## Holgura adoptada

| Medida | Holgura sobre la nominal |
|---|---|
| Diámetro de agujero chico (≈ 5 mm) | **+0,5 mm** |
| Distancia entre caras planas | **+0,4 mm** |

El piñón definitivo es `mecanica/pinon_15T_v02.stl` (copia de v02-3).

Pendiente: verificar si la misma holgura vale para otros diámetros (M3, ejes de potenciómetro) o si escala con el tamaño del agujero.
