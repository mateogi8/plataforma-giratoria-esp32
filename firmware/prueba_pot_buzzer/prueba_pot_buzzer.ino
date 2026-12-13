// Prueba aislada: potenciometro (GPIO34) y buzzer (GPIO27)
// Imprime la lectura cruda del ADC y hace sonar el buzzer 0,5 s cada 2 s.
const uint8_t PIN_POT    = 34;
const uint8_t PIN_BUZZER = 27;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZER, OUTPUT);
  Serial.println("Prueba pot + buzzer. Gira el potenciometro.");
}

void loop() {
  static unsigned long tBuzzer = 0;
  static unsigned long tPot = 0;

  // Buzzer: 0,5 s encendido cada 2 s
  unsigned long fase = (millis() - tBuzzer) % 2000;
  digitalWrite(PIN_BUZZER, fase < 500 ? HIGH : LOW);

  // Potenciometro: lectura cruda (0 a 4095) y tension aproximada, 5 veces por segundo
  if (millis() - tPot > 200) {
    tPot = millis();
    int crudo = analogRead(PIN_POT);
    Serial.printf("ADC = %4d   (~%.2f V)\n", crudo, crudo * 3.3 / 4095.0);
  }
}
