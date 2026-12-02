// Fase 1: 28BYJ-48 con secuencia de medio paso propia (sin librerias)
const uint8_t PINES[4] = {32, 33, 25, 26};   // IN1..IN4 del ULN2003

// Medio paso: 1 bobina, 2 bobinas, 1 bobina... -> 8 estados
const uint8_t SECUENCIA[8][4] = {
  {1,0,0,0}, {1,1,0,0}, {0,1,0,0}, {0,1,1,0},
  {0,0,1,0}, {0,0,1,1}, {0,0,0,1}, {1,0,0,1}
};
const bool RETENER = false;   // true: bobinas energizadas en reposo / false: apagadas
const unsigned int US_POR_PASO = 1200;   // experimento 2: bajalo de a poco (1200, 1000, 900...)
const long PASOS_POR_VUELTA = 4096;   // 64 x 63,684 en medio paso
int fase = 0;

void escribirFase(int f) {
  for (int i = 0; i < 4; i++) digitalWrite(PINES[i], SECUENCIA[f][i]);
}

void apagarBobinas() {                // sin carga no hace falta torque de retencion
  for (int i = 0; i < 4; i++) digitalWrite(PINES[i], LOW);
}

void darPasos(long n, int dir, unsigned int us_por_paso) {
  for (long i = 0; i < n; i++) {
    fase = (fase + dir + 8) % 8;      // dir = +1 o -1; el +8 evita modulos negativos
    escribirFase(fase);
    delayMicroseconds(us_por_paso);
  }
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) pinMode(PINES[i], OUTPUT);
  apagarBobinas();
}

void loop() {
  darPasos(PASOS_POR_VUELTA, +1, US_POR_PASO);   // una vuelta
  if (!RETENER) apagarBobinas();                 // con RETENER = true, la ultima fase queda energizada
  Serial.printf("Vuelta lista. Reposo 30 s con bobinas %s\n",
                RETENER ? "ENERGIZADAS" : "APAGADAS");
  delay(30000);                                  // el motor pasa casi todo el tiempo quieto
}