#include "U8glib.h"
U8GLIB_SH1106_128X64 u8g(U8G_I2C_OPT_NONE);

//U8G2_ST7920_128X64_1_SW_SPI u8g2(U8G2_R0, 13, 11, 10, 8);


void draw(void) {
//  u8g.setFont(u8g_font_profont12);
//  u8g.setPrintPos(0, 10);
//  u8g.print("This is the 1.3\"");
//  u8g.setPrintPos(0, 25);
//  u8g.print("White i2c OLED from");
//  u8g.setPrintPos(0, 40);
//  u8g.print("ICStation.com.");

//  u8g.setFont(u8g_font_profont12);
//  u8g.setPrintPos(0, 10);
//  u8g.print("Hello TOMAS CAMPUZANO");
//  u8g.setPrintPos(0, 25);
//  u8g.print("This is your MP3 palyer!!");
//  u8g.setPrintPos(0, 40);
//  u8g.print("Papa helped a bit...");
//   u8g.setPrintPos(0, 55);
//  u8g.print("POTONO");
    text_test();

}

void draw2(void) {
  u8g.setFont(u8g_font_profont12);
  u8g.setPrintPos(0, 10);
  u8g.print("Check out the project");
  u8g.setPrintPos(0, 25);
  u8g.print("and review on");
  u8g.setPrintPos(0, 40);
  u8g.setFont(u8g_font_profont10);
  u8g.print("electorials.weebly.com.");
  
}

void setup(void) {
}

void loop(void) {
  u8g.firstPage();
  do {
    draw();
  } while (u8g.nextPage() );
  delay(3500);
//  u8g.firstPage();
//  do {
//    draw2();
//  } while (u8g.nextPage());
//  delay(3500);
}
