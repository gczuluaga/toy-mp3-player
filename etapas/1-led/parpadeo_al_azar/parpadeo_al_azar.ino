// Etapa 1c: el LED parpadea al azar

const int LED = 6;

void setup() {
  pinMode(LED, OUTPUT);
  randomSeed(analogRead(A0));  // lee "ruido" de un pin libre para empezar distinto
}

void loop() {
  digitalWrite(LED, HIGH);
  delay(random(50, 600));    // prendido entre 0.05 y 0.6 segundos
  digitalWrite(LED, LOW);
  delay(random(50, 1000));   // apagado entre 0.05 y 1 segundo
}
