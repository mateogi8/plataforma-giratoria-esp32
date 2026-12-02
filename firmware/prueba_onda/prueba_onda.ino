// Prueba de paso de onda: una bobina por vez (A, B, C, D)
// Si una bobina no funciona, el motor vibra en vez de girar
const uint8_t PINES[4] = {32, 33, 25, 26};
const uint8_t ONDA[4][4] = {
  {1,0,0,0}, {0,1,0,0}, {0,0,1,0}, {0,0,0,1}
};

void setup() {
  for (int i = 0; i < 4; i++) pinMode(PINES[i], OUTPUT);
}

void loop() {
  for (long p = 0; p < 2038; p++) {          // ~1 vuelta en paso completo
    for (int i = 0; i < 4; i++) digitalWrite(PINES[i], ONDA[p % 4][i]);
    delayMicroseconds(3000);
  }
  for (int i = 0; i < 4; i++) digitalWrite(PINES[i], LOW);
  delay(1000);
}