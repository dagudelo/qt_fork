#include "I2CDisplay.h"
#include "I2CMaster.h"

I2CDisplay display;
I2CMaster i2cMaster;

void setup() {
  Serial.begin(115200);
  display.init();
  i2cMaster.init();
}

void loop() {
  String ipAddress = i2cMaster.readIPAddress();
  if (ipAddress.length() > 0) {
    display.clearScreen();
    display.displayText("IP Address:", 0, 0);
    display.displayText(ipAddress, 0, 20);
  }
  delay(1000);
}