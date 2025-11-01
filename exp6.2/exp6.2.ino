#include <SPI.h>
#include <U8g2lib.h>

U8G2_SH1106_128X64_NONAME_F_4W_HW_SPI u8g2(U8G2_R0, 10, 8, 9);

const char* message = "VERTICAL SCROLL";
int y;

void setup() {
  u8g2.begin();
  u8g2.setFont(u8g2_font_6x12_tr);   // small readable font
  y = 0;                             // start from top
}

void loop() {
  u8g2.clearBuffer();
  u8g2.drawStr(10, y, message);      // draw text at x=10, variable y
  u8g2.sendBuffer();

  y++;                               // move downward
  if (y > u8g2.getDisplayHeight()) { // if text goes off bottom
    y = 0;                           // reset to top
  }

  delay(50);                         // adjust speed
}