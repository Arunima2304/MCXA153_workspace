# MCXA153 Bare-Metal Driver Development

A bare-metal embedded C project for the **NXP FRDM-MCXA153 (ARM Cortex-M33)**, focused on understanding microcontroller peripherals through direct memory-mapped register access.

The project involves developing low-level drivers without relying on high-level peripheral APIs or an RTOS.

## Features

The project includes initial register-level implementations of six peripheral drivers:

| Driver | Purpose |
|---|---|
| GPIO | Digital input/output control |
| UART | Serial communication |
| Timer | Counter and interrupt-based timing |
| PWM | Frequency and duty-cycle control |
| SPI | Synchronous serial communication |
| I2C | Two-wire device communication |

It also includes:
- Custom startup code and interrupt vector table
- Linker script for memory layout
- Modular C source and header files
- Makefile-based ARM cross-compilation

## Project Structure

```text
MCXA153_workspace/
├── CMSIS_5/
├── mcux-devices-mcx/
├── project/
│   ├── drivers/
│   │   ├── gpio.c / gpio.h
│   │   ├── uart.c / uart.h
│   │   ├── timer.c / timer.h
│   │   ├── pwm.c / pwm.h
│   │   ├── spi.c / spi.h
│   │   └── i2c.c / i2c.h
│   ├── tests/
│   ├── main.c
│   ├── startup.c
│   ├── linker.ld
│   └── Makefile
├── .gitmodules
└── README.md
```

## Tools & Technologies

- Embedded C
- ARM Cortex-M33
- ARM GNU Toolchain
- CMSIS
- NXP MCX Device Headers
- GNU Make
- WSL Ubuntu
- Git and GitHub

## Build

Run the following commands in WSL Ubuntu:

```bash
cd ~/MCXA153_workspace/project

make clean
make
```

The build generates `blink.elf` and `blink.map`.

## Software Inspection

The generated firmware can be inspected without flashing the physical board.

```bash
arm-none-eabi-size blink.elf
arm-none-eabi-nm -C blink.elf
arm-none-eabi-objdump -d blink.elf
```

These commands help inspect memory usage, compiled symbols, and ARM machine instructions.


## References

- [NXP FRDM-MCXA153 Development Board](https://www.nxp.com/design/design-center/development-boards-and-designs/FRDM-MCXA153)

## Repository

[MCXA153_workspace – GitHub](https://github.com/Arunima2304/MCXA153_workspace)

