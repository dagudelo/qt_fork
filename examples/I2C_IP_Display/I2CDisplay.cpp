#include "I2CDisplay.h"
#include <SPI.h>
#include <Wire.h>

// Include the correct setup file for your board
#include <User_Setup_Select.h>

void I2CDisplay::init() {
  tft.init();
  tft.setRotation(1); // Adjust rotation as needed
  tft.fillScreen(TFT_BLACK);
  tft.setTextFont(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
}

void I2CDisplay::clearScreen() {
  tft.fillScreen(TFT_BLACK);
}

void I2CDisplay::displayText(const String& text, int x, int y) {
  tft.drawString(text, x, y);
}