// Etapa 1a: el LED de la placa parpadea

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);  // el pin 13 va a "hablar"
}

void loop() {                 // esto se repite para siempre
  digitalWrite(LED_BUILTIN, HIGH); // prender
  delay(500);                     // esperar medio segundo
  digitalWrite(LED_BUILTIN, LOW);  // apagar
  delay(500);
}
