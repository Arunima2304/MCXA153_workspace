
SDK   ?= ../mcux-devices-mcx/MCXA
CMSIS ?= ../CMSIS_5/CMSIS/Core/Include

CC     = arm-none-eabi-gcc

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
      drivers/uart.c

blink.elf: $(SRC) linker.ld
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -lgcc -o $@
	arm-none-eabi-size $@

flash: blink.elf
	LinkServer flash MCXA153 load blink.elf

clean:
	rm -f blink.elf blink.map
