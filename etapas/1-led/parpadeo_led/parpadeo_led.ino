// Etapa 1b: el LED verde del pin 6 parpadea

const int LED = 6;   // le ponemos nombre al pin

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  digitalWrite(LED, HIGH);
  delay(500);
  digitalWrite(LED, LOW);
  delay(500);
}
