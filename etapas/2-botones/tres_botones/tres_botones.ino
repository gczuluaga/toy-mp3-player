// Etapa 2b: tres botones, el LED y el monitor

const int LED = 6;
const int SIGUIENTE = 2;
const int PLAY = 3;
const int ANTERIOR = 4;

bool sonando = false;   // empieza en pausa

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(SIGUIENTE, INPUT_PULLUP);
  pinMode(PLAY, INPUT_PULLUP);
  pinMode(ANTERIOR, INPUT_PULLUP);
  Serial.begin(9600);           // para hablar con el computador
  Serial.println("Listo! Presiona un boton");
}

void loop() {
  if (digitalRead(PLAY) == LOW) {
    sonando = !sonando;          // ! = "al reves"
    digitalWrite(LED, sonando);
    Serial.println(sonando ? "Play" : "Pausa");
    esperarSoltar(PLAY);
  }
  if (digitalRead(SIGUIENTE) == LOW) {
    Serial.println("Siguiente cancion >>");
    esperarSoltar(SIGUIENTE);
  }
  if (digitalRead(ANTERIOR) == LOW) {
    Serial.println("<< Cancion anterior");
    esperarSoltar(ANTERIOR);
  }
}

void esperarSoltar(int pin) {
  delay(30);                         // deja pasar el rebote
  while (digitalRead(pin) == LOW) {} // espera a que suelten
  delay(30);
}
