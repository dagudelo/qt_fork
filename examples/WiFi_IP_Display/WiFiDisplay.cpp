#include "WiFiDisplay.h"
#include <SPI.h>
#include <Wire.h>

// Include the correct setup file for your board
#include <User_Setup_Select.h>

void WiFiDisplay::init() {
  tft.init();
  tft.setRotation(1); // Adjust rotation as needed
  tft.fillScreen(TFT_BLACK);
}

void WiFiDisplay::createSprite(int16_t w, int16_t h) {
  spr.createSprite(w, h);
  spr.setTextFont(2);
  spr.setTextColor(TFT_WHITE, TFT_BLACK);
}

void WiFiDisplay::deleteSprite() {
  spr.deleteSprite();
}

void WiFiDisplay::clearSprite() {
  spr.fillSprite(TFT_BLACK);
}

void WiFiDisplay::pushSprite(int32_t x, int32_t y) {
  tft.fillScreen(TFT_BLACK); // Clear the physical screen
  spr.pushSprite(x, y);
}

void WiFiDisplay::displayText(const String& text, int x, int y) {
  spr.drawString(text, x, y);
}

void WiFiDisplay::drawRedDot(int x, int y, int r) {
  spr.fillCircle(x, y, r, TFT_RED);
}

void WiFiDisplay::drawBlueCircle(int x, int y, int r) {
  spr.fillCircle(x, y, r, TFT_BLUE);
}
