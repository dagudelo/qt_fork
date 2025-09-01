#ifndef I2C_DISPLAY_H
#define I2C_DISPLAY_H

#include <TFT_eSPI.h>

class I2CDisplay {
public:
  void init();
  void clearScreen();
  void displayText(const String& text, int x, int y);

private:
  TFT_eSPI tft;
};

#endif