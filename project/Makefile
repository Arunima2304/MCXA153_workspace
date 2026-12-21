SDK ?= ../mcux-devices-mcx/MCXA
CMSIS ?= ../CMSIS_5/CMSIS/Core/Include

CC = arm-none-eabi-gcc
SIZE = arm-none-eabi-size
OBJDUMP = arm-none-eabi-objdump

CPU_FLAGS = -mcpu=cortex-m33+nodsp -mthumb -mfloat-abi=soft

CFLAGS = $(CPU_FLAGS) \
         -std=c11 \
         -O1 -g3 \
         -Wall -Wextra \
         -Wshadow \
         -Wstrict-prototypes \
         -ffreestanding \
         -ffunction-sections \
         -fdata-sections \
         -DCPU_MCXA153VLH \
         -I$(SDK)/MCXA153 \
         -I$(SDK)/periph \
         -I$(CMSIS) \
         -I. \
         -Idrivers

LDFLAGS = -T linker.ld \
          -nostdlib \
          -Wl,--gc-sections \
          -Wl,-Map=blink.map

SRC = startup.c \
      main.c \
      drivers/gpio.c \
      drivers/uart.c \
      drivers/timer.c \
      drivers/pwm.c \
      drivers/spi.c \
      drivers/i2c.c

OBJDIR = build

OBJ = $(patsubst %.c,$(OBJDIR)/%.o,$(SRC))
DEP = $(OBJ:.o=.d)

.PHONY: all clean size disassemble

all: blink.elf

blink.elf: $(OBJ) linker.ld
	$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -lgcc -o $@
	$(SIZE) $@

$(OBJDIR)/%.o: %.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -MF $(@:.o=.d) -c $< -o $@

-include $(DEP)

size: blink.elf
	$(SIZE) blink.elf

disassemble: blink.elf
	$(OBJDUMP) -d -S blink.elf > blink.lst

clean:
	rm -rf $(OBJDIR) blink.elf blink.map blink.bin blink.hex blink.lst
