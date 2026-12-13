// Fase 2: maquina de estados REPOSO / VIDEO / FOTO_GIRANDO / FOTO_PAUSA
// Requiere la libreria AccelStepper (Mike McCauley), desde el Gestor de Librerias.
#include <AccelStepper.h>

// ---------- Pines ----------
const uint8_t IN1 = 32, IN2 = 33, IN3 = 25, IN4 = 26;   // ULN2003
const uint8_t PIN_POT    = 34;                          // ADC1, solo entrada
const uint8_t PIN_VIDEO  = 18, PIN_FOTO = 19, PIN_STOP = 21;  // a GND, con pull-up interno
const uint8_t PIN_BUZZER = 27;                          // buzzer activo

// ---------- Mecanica (medida en la fase 1) ----------
const long PASOS_MOTOR    = 4096;                // medio paso por vuelta del eje
const long REDUCCION      = 3;                   // pinon 15T -> plato 45T
const long PASOS_PLATO    = PASOS_MOTOR * REDUCCION;   // 12288
const int  FOTOS          = 24;
const long PASOS_POR_FOTO = PASOS_PLATO / FOTOS;       // 512 = 15 grados

// ---------- Velocidades en pasos/s del motor ----------
// Limite medido sin rampa: 900 us/paso = 1111 pasos/s. Trabajamos con margen.
const float VEL_MIN  = 150;    // plato: ~82 s por vuelta
const float VEL_MAX  = 800;    // plato: ~15 s por vuelta
const float ACEL     = 400;    // pasos/s^2, rampa del modo foto
const unsigned long PAUSA_FOTO_MS = 2000;

// HALF4WIRE espera las bobinas en orden IN1, IN3, IN2, IN4 (ver README)
AccelStepper motor(AccelStepper::HALF4WIRE, IN1, IN3, IN2, IN4);

enum Estado { REPOSO, VIDEO, FOTO_GIRANDO, FOTO_PAUSA };
Estado estado = REPOSO;

int sentido = 1;
int fotoActual = 0;
unsigned long finPausa = 0;
unsigned long finBeep = 0;
bool beepActivo = false;
unsigned long ultimaLecturaPot = 0;

// ---------- Botones con antirrebote ----------
struct Boton { uint8_t pin; bool estable; bool ultimoLeido; unsigned long tCambio; };
Boton bVideo = {PIN_VIDEO, HIGH, HIGH, 0};
Boton bFoto  = {PIN_FOTO,  HIGH, HIGH, 0};
Boton bStop  = {PIN_STOP,  HIGH, HIGH, 0};

// Devuelve true una sola vez por cada pulsacion (flanco HIGH -> LOW estable)
bool apretado(Boton &b) {
  bool lectura = digitalRead(b.pin);
  if (lectura != b.ultimoLeido) { b.ultimoLeido = lectura; b.tCambio = millis(); }
  if (millis() - b.tCambio > 30 && lectura != b.estable) {
    b.estable = lectura;
    return b.estable == LOW;
  }
  return false;
}

// ---------- Buzzer sin bloquear ----------
void beep(unsigned long ms) {
  digitalWrite(PIN_BUZZER, HIGH);
  finBeep = millis() + ms;
  beepActivo = true;
}
void actualizarBuzzer() {
  if (beepActivo && (long)(millis() - finBeep) >= 0) {
    digitalWrite(PIN_BUZZER, LOW);
    beepActivo = false;
  }
}

// ---------- Potenciometro -> velocidad ----------
float leerVelocidad() {
  long suma = 0;
  for (int i = 0; i < 8; i++) suma += analogRead(PIN_POT);   // promedio: baja el ruido del ADC
  return VEL_MIN + (VEL_MAX - VEL_MIN) * (suma / 8) / 4095.0;
}

// ---------- Transiciones ----------
void irAReposo() {
  motor.setCurrentPosition(motor.currentPosition());  // velocidad 0 y sin pasos pendientes
  motor.disableOutputs();                             // bobinas apagadas: no calienta
  estado = REPOSO;
  Serial.println("REPOSO");
}

void moverAProximaFoto() {
  motor.enableOutputs();
  motor.move(PASOS_POR_FOTO);
  estado = FOTO_GIRANDO;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_VIDEO, INPUT_PULLUP);
  pinMode(PIN_FOTO,  INPUT_PULLUP);
  pinMode(PIN_STOP,  INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  motor.setMaxSpeed(VEL_MAX);
  motor.setAcceleration(ACEL);
  motor.disableOutputs();

  beep(100);
  Serial.println("Plataforma lista. REPOSO");
}

void loop() {
  bool v = apretado(bVideo);
  bool f = apretado(bFoto);
  bool s = apretado(bStop);

  // STOP tiene prioridad desde cualquier estado
  if (s && estado != REPOSO) { irAReposo(); beep(300); }

  switch (estado) {
    case REPOSO:
      if (v) {
        motor.enableOutputs();
        sentido = 1;
        ultimaLecturaPot = 0;
        estado = VIDEO;
        beep(80);
        Serial.println("VIDEO");
      } else if (f) {
        fotoActual = 0;
        beep(80);
        Serial.printf("FOTO: %d paradas de %ld pasos\n", FOTOS, PASOS_POR_FOTO);
        moverAProximaFoto();
      }
      break;

    case VIDEO:
      if (v) { sentido = -sentido; beep(50); }          // VIDEO otra vez: invierte el giro
      if (millis() - ultimaLecturaPot > 100) {          // el pote se lee 10 veces por segundo
        ultimaLecturaPot = millis();
        motor.setSpeed(sentido * leerVelocidad());
      }
      motor.runSpeed();                                 // velocidad constante, sin rampa
      break;

    case FOTO_GIRANDO:
      motor.run();                                      // con rampa de aceleracion
      if (motor.distanceToGo() == 0) {
        motor.disableOutputs();
        fotoActual++;
        Serial.printf("Parada %d/%d\n", fotoActual, FOTOS);
        beep(60);                                       // aviso: saca la foto
        finPausa = millis() + PAUSA_FOTO_MS;
        estado = FOTO_PAUSA;
      }
      break;

    case FOTO_PAUSA:
      if ((long)(millis() - finPausa) >= 0) {
        if (fotoActual >= FOTOS) {
          Serial.println("Vuelta completa");
          beep(500);
          estado = REPOSO;
        } else {
          moverAProximaFoto();
        }
      }
      break;
  }

  actualizarBuzzer();
}
