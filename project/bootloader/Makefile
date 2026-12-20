
CC = arm-none-eabi-gcc

SDK   = ../../mcux-devices-mcx/MCXA
CMSIS = ../../CMSIS_5/CMSIS/Core/Include

CFLAGS = -mcpu=cortex-m33+nodsp -mthumb -mfloat-abi=soft \
         -O1 -g3 -Wall -Wextra \
         -ffreestanding -ffunction-sections -fdata-sections \
         -DCPU_MCXA153VLH \
         -I$(SDK)/MCXA153 \
         -I$(SDK)/periph \
         -I$(CMSIS)

LDFLAGS = -T linker.ld -nostdlib \
          -Wl,--gc-sections \
          -Wl,-Map=bootloader.map

SRC = startup.c bootloader.c

.PHONY: all clean

all: bootloader.elf

bootloader.elf: $(SRC) linker.ld
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -lgcc -o $@
	arm-none-eabi-size $@

clean:
	rm -f bootloader.elf bootloader.map *.o

