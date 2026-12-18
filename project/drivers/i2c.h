#ifndef I2C_H
#define I2C_H

#include <stdint.h>

void i2c_init(void);
int i2c_start(uint8_t address, uint8_t read);
int i2c_write(uint8_t data);
int i2c_read(uint8_t *data, uint8_t acknowledge);
void i2c_stop(void);

#endif
