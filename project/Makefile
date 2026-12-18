SDK   ?= ../mcux-devices-mcx/MCXA
CMSIS ?= ../CMSIS_5/CMSIS/Core/Include

CC = arm-none-eabi-gcc

CFLAGS = -mcpu=cortex-m33+nodsp -mthumb -mfloat-abi=soft -O1 -g3 -Wall -Wextra \
         -ffreestanding -ffunction-sections -fdata-sections \
         -DCPU_MCXA153VLH \
         -I$(SDK)/MCXA153 \
         -I$(SDK)/periph \
         -I$(CMSIS) \
         -I. \
         -Idrivers

LDFLAGS = -T linker.ld -nostdlib -Wl,--gc-sections -Wl,-Map=blink.map

SRC = startup.c \
      main.c \
      drivers/gpio.c \
      drivers/uart.c \
      drivers/timer.c \
      drivers/pwm.c \
      drivers/spi.c \
      drivers/i2c.c

HEADERS = drivers/gpio.h \
          drivers/uart.h \
          drivers/timer.h \
          drivers/pwm.h \
          drivers/spi.h \
          drivers/i2c.h

.PHONY: all clean

all: blink.elf

blink.elf: $(SRC) $(HEADERS) linker.ld
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -lgcc -o $@
	arm-none-eabi-size $@

clean:
	rm -f blink.elf blink.map blink.bin blink.hex *.o
