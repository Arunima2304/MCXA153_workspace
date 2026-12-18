#ifndef SPI_H
#define SPI_H

#include <stdint.h>

void spi_init(void);
uint8_t spi_transfer(uint8_t data);
void spi_write(const uint8_t *data, uint32_t length);
void spi_read(uint8_t *data, uint32_t length);

#endif
