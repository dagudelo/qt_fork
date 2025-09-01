#ifndef WIFI_DISPLAY_H
#define WIFI_DISPLAY_H

#include <TFT_eSPI.h>

class WiFiDisplay {
public:
  void init();
  void createSprite(int16_t w, int16_t h);
  void deleteSprite();
  void clearSprite();
  void pushSprite(int32_t x, int32_t y);
  void displayText(const String& text, int x, int y);
  void drawRedDot(int x, int y, int r);
  void drawBlueCircle(int x, int y, int r);

private:
  TFT_eSPI tft;
  TFT_eSprite spr = TFT_eSprite(&tft);
};

#endif
