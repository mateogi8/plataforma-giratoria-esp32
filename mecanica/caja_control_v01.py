import cadquery as cq

# ---------- Parametros (mm) ----------
H = 0.5                        # holgura medida (encastres)
IX, IY, IZ = 120.0, 68.0, 40.0 # interior de la caja
P = 2.0                        # pared y piso
TAPA = 2.4                     # espesor de la tapa
LABIO_H, LABIO_E = 4.0, 1.6    # labio de la tapa que entra en la caja

# Placa perforada 50x70 sobre postes
PB_X, PB_Y, PB_E = 70.0, 50.0, 1.6
PB_ALTO = 5.0                  # luz bajo la placa (soldaduras)
PB_X0 = 3.0                    # distancia a la pared izquierda (lado USB)

# ULN2003 36x33 en bolsillo
ULN_X, ULN_Y = 36.0, 33.0
ULN_X0 = PB_X0 + PB_X + H + 8.0

# Torres de tornillo en las esquinas
TORRE_D, AG_TORRE = 7.0, 2.9   # M3 autorroscante en plastico
AG_TAPA = 3.7                  # paso M3 (3.2 real tras holgura de agujero chico)

# Componentes de la tapa
BOTON = 12.0; BOTON_PROF = 3.0; BOTON_REBAJE = 1.2; AG_BOTON = 8.5
POT_AG = 7.0 + H
BUZ_D = 13.0

# ---------- Caja ----------
OX, OY = IX + 2 * P, IY + 2 * P
caja = (cq.Workplane("XY").box(OX, OY, IZ + P, centered=(True, True, False))
        .faces(">Z").workplane().rect(IX, IY).cutBlind(-IZ))

x_izq = -IX / 2
# Postes de la placa perforada: 4 esquinas con escalon (apoyo + tope lateral)
px0, px1 = x_izq + PB_X0, x_izq + PB_X0 + PB_X + H
py0, py1 = -(PB_Y + H) / 2, (PB_Y + H) / 2
for cx, cy in [(px0, py0), (px0, py1), (px1, py0), (px1, py1)]:
    poste = cq.Workplane("XY").box(8, 8, PB_ALTO + PB_E + 1.5, centered=(True, True, False)).translate((cx, cy, P))
    caja = caja.union(poste)
hueco_pb = cq.Workplane("XY").box(px1 - px0, py1 - py0, 20, centered=(False, False, False)).translate((px0, py0, P + PB_ALTO))
caja = caja.cut(hueco_pb)

# Bolsillo del ULN2003 (paredes bajas)
ux0 = x_izq + ULN_X0
ul = ULN_X + H; uw = ULN_Y + H
marco = (cq.Workplane("XY").box(ul + 3.2, uw + 3.2, 3.0, centered=(False, False, False))
         .translate((ux0 - 1.6, -uw / 2 - 1.6, P)))
marco = marco.cut(cq.Workplane("XY").box(ul, uw, 5, centered=(False, False, False)).translate((ux0, -uw / 2, P)))
caja = caja.union(marco)

# Torres de las esquinas
tx, ty = IX / 2 - TORRE_D / 2 + 0.8, IY / 2 - TORRE_D / 2 + 0.8
torres = [(sx * tx, sy * ty) for sx in (-1, 1) for sy in (-1, 1)]
for x, y in torres:
    t = cq.Workplane("XY").circle(TORRE_D / 2).extrude(IZ).translate((x, y, P))
    caja = caja.union(t)
    caja = caja.cut(cq.Workplane("XY").circle(AG_TORRE / 2).extrude(15).translate((x, y, P + IZ - 15)))

# Ventana USB-C (pared izquierda), cubre ESP32 sobre pines hembra o soldado directo
usb_z0 = P + PB_ALTO + PB_E + 1.0
usb = cq.Workplane("XY").box(10, 14, 16, centered=(True, True, False)).translate((-OX / 2, 0, usb_z0))
caja = caja.cut(usb)

# Salida del cable del motor (pared derecha, abierta desde arriba no: agujero)
cable = cq.Workplane("XY").box(10, 14, 9, centered=(True, True, False)).translate((OX / 2, 0, P + 6))
caja = caja.cut(cable)

# ---------- Tapa (modelada boca arriba; se imprime boca abajo) ----------
tapa = cq.Workplane("XY").box(OX, OY, TAPA, centered=(True, True, False))
li_x, li_y = IX - H, IY - H
labio = (cq.Workplane("XY").box(li_x, li_y, LABIO_H, centered=(True, True, False))
         .cut(cq.Workplane("XY").box(li_x - 2 * LABIO_E, li_y - 2 * LABIO_E, LABIO_H, centered=(True, True, False)))
         .translate((0, 0, -LABIO_H)))
# recortar el labio en las esquinas para que no choque con las torres
for x, y in torres:
    labio = labio.cut(cq.Workplane("XY").circle(TORRE_D / 2 + 0.6).extrude(LABIO_H).translate((x, y, -LABIO_H)))
tapa = tapa.union(labio)
for x, y in torres:
    tapa = tapa.cut(cq.Workplane("XY").circle(AG_TAPA / 2).extrude(10).translate((x, y, -5)))

# Botones: zocalo cuadrado bajo la tapa + rebaje + agujero del pulsador
botones = [("VIDEO", -38.0), ("FOTO", -14.0), ("STOP", 10.0)]
BY = 10.0
s = BOTON + H
for nombre, bx in botones:
    pared = (cq.Workplane("XY").box(s + 3.2, s + 3.2, BOTON_PROF, centered=(True, True, False))
             .cut(cq.Workplane("XY").box(s, s, BOTON_PROF, centered=(True, True, False)))
             .translate((bx, BY, -BOTON_PROF)))
    tapa = tapa.union(pared)
    tapa = tapa.cut(cq.Workplane("XY").box(s, s, BOTON_REBAJE, centered=(True, True, False)).translate((bx, BY, 0)))
    tapa = tapa.cut(cq.Workplane("XY").circle(AG_BOTON / 2).extrude(TAPA + 1).translate((bx, BY, -0.5)))

# Potenciometro
POT_X, POT_Y = 38.0, 0.0
tapa = tapa.cut(cq.Workplane("XY").circle(POT_AG / 2).extrude(TAPA + 1).translate((POT_X, POT_Y, -0.5)))

# Buzzer: anillo bajo la tapa + agujeros de sonido
BZ_X, BZ_Y = -38.0, -16.0
anillo = (cq.Workplane("XY").circle((BUZ_D + H) / 2 + 1.6).circle((BUZ_D + H) / 2).extrude(4).translate((BZ_X, BZ_Y, -4)))
tapa = tapa.union(anillo)
for dx, dy in [(0, 0), (3, 0), (-3, 0), (0, 3), (0, -3)]:
    tapa = tapa.cut(cq.Workplane("XY").circle(0.9).extrude(TAPA + 1).translate((BZ_X + dx, BZ_Y + dy, -0.5)))

# Textos grabados en la cara de arriba (0.6 mm)
def grabar(t, txt, x, y, size=5):
    letras = (cq.Workplane("XY").workplane(offset=TAPA - 0.6)
              .text(txt, size, 0.6, combine=False, halign="center", valign="center", kind="bold")
              .translate((x, y, 0)))
    return t.cut(letras)

for nombre, bx in botones:
    tapa = grabar(tapa, nombre, bx, BY - 12.5)
tapa = grabar(tapa, "VEL", POT_X, POT_Y - 11)
tapa = grabar(tapa, "- / +", POT_X, POT_Y + 10, 4)
tapa = grabar(tapa, "PLATAFORMA GIRATORIA", -14, 26, 4.5)

cq.exporters.export(caja, "/tmp/caja/caja_control_v01.stl", tolerance=0.02, angularTolerance=0.15)
cq.exporters.export(tapa, "/tmp/caja/tapa_control_v01.stl", tolerance=0.02, angularTolerance=0.15)
cq.exporters.export(caja, "/tmp/caja/caja_control_v01.step")
cq.exporters.export(tapa, "/tmp/caja/tapa_control_v01.step")
print("ok")
