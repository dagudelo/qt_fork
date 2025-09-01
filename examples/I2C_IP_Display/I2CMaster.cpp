#include "I2CMaster.h"
#include <Arduino.h>

void I2CMaster::init() {
  Wire.begin(); // Initialize I2C as master
  Serial.println("I2C Master Initialized");
}

String I2CMaster::readIPAddress() {
  String ipAddress = "";
  Wire.requestFrom(I2C_SLAVE_ADDRESS, 16); // Request up to 16 bytes (max IP string length)

  while (Wire.available()) {
    char c = Wire.read();
    if (c == '\0') { // Null terminator indicates end of string
      break;
    }
    ipAddress += c;
  }
  
  if (ipAddress.length() > 0) {
    Serial.print("Received IP: ");
    Serial.println(ipAddress);
  }
  return ipAddress;
}