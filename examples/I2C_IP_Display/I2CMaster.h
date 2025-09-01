#ifndef I2C_MASTER_H
#define I2C_MASTER_H

#include <Wire.h>

#define I2C_SLAVE_ADDRESS 0x08 // Example I2C address for the slave device

class I2CMaster {
public:
  void init();
  String readIPAddress();
};

#endif