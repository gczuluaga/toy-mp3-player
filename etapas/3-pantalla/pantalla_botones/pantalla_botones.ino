// Etapa 3b: la pantalla obedece a los botones

#include <U8g2lib.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C pantalla(U8G2_R0, U8X8_PIN_NONE);

const int LED = 6;
const int SIGUIENTE = 2;
const int PLAY = 3;
const int ANTERIOR = 4;
const int TOTAL = 5;     // cuantas canciones hay

bool sonando = false;
int cancion = 1;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(SIGUIENTE, INPUT_PULLUP);
  pinMode(PLAY, INPUT_PULLUP);
  pinMode(ANTERIOR, INPUT_PULLUP);
  pantalla.begin();
  dibujar();
}

void loop() {
  if (digitalRead(PLAY) == LOW) {
    sonando = !sonando;
    digitalWrite(LED, sonando);
    dibujar();
    esperarSoltar(PLAY);
  }
  if (digitalRead(SIGUIENTE) == LOW) {
    cancion = cancion + 1;
    if (cancion > TOTAL) cancion = 1;     // despues de la ultima, la primera
    dibujar();
    esperarSoltar(SIGUIENTE);
  }
  if (digitalRead(ANTERIOR) == LOW) {
    cancion = cancion - 1;
    if (cancion < 1) cancion = TOTAL;     // antes de la primera, la ultima
    dibujar();
    esperarSoltar(ANTERIOR);
  }
}

void dibujar() {
  pantalla.clearBuffer();

  // 1. el titulo, con letra grande
  pantalla.setFont(u8g2_font_ncenB14_tr);
  pantalla.setCursor(0, 20);
  pantalla.print("Cancion ");
  pantalla.print(cancion);

  // 2. el estado, con letra pequena
  pantalla.setFont(u8g2_font_ncenB08_tr);
  pantalla.drawStr(0, 50, sonando ? "Sonando" : "Pausa");

  // 3. la carita: diablito si suena, dormida en pausa
  pantalla.setFont(u8g2_font_unifont_t_emoticons);
  pantalla.drawGlyphX2(94, 60, sonando ? 0x28 : 0x54);

  pantalla.sendBuffer();
}

void esperarSoltar(int pin) {
  delay(30);
  while (digitalRead(pin) == LOW) {}
  delay(30);
}
