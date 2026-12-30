// Etapa 3a: la pantalla dice hola

#include <U8g2lib.h>   // la libreria que sabe dibujar en la pantalla

U8G2_SH1106_128X64_NONAME_F_HW_I2C pantalla(U8G2_R0, U8X8_PIN_NONE);

void setup() {
  pantalla.begin();                        // despertar la pantalla
  pantalla.clearBuffer();                  // hoja en blanco
  pantalla.setFont(u8g2_font_ncenB14_tr);  // letra grande
  pantalla.drawStr(0, 25, "Hola!");        // x, y, texto
  pantalla.setFont(u8g2_font_ncenB08_tr);  // letra pequena
  pantalla.drawStr(0, 50, "Soy tu MP3");
  pantalla.sendBuffer();                   // mostrar la hoja
}

void loop() {
  // nada: el mensaje se queda en la pantalla
}
