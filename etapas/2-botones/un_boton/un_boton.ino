// Etapa 2a: el LED prende mientras presionas el boton

const int LED = 6;
const int BOTON = 3;   // play/pausa

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BOTON, INPUT_PULLUP);  // suelto = HIGH, presionado = LOW
}

void loop() {
  if (digitalRead(BOTON) == LOW) {
    digitalWrite(LED, HIGH);     // lo estan presionando
  } else {
    digitalWrite(LED, LOW);
  }
}
