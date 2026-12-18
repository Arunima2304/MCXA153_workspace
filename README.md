# MCXA153_workspace

## Bare-Metal Register-Level Drivers for FRDM-MCXA153

A bare-metal embedded firmware project for the NXP FRDM-MCXA153 development board, based on the ARM Cortex-M33 processor.

The objective is to develop low-level peripheral drivers by directly configuring microcontroller registers, understanding hardware initialization, memory layout, startup code, and peripheral communication.

---

## 1. Project Overview

This project implements a custom bare-metal firmware foundation using C and the ARM GNU Toolchain.

Instead of depending on a high-level application framework, the project focuses on understanding how embedded peripherals are initialized and controlled at register level.

### Current implementation

- GPIO driver
- UART driver
- Startup code and interrupt vector
- Custom linker script
- Makefile-based build system
- CMSIS core support
- NXP MCXA153 device headers

---

## 2. Hardware and Software Requirements

### Hardware

| Component | Details |
|---|---|
| Development board | FRDM-MCXA153 |
| Microcontroller | NXP MCXA153 |
| Processor core | ARM Cortex-M33 |
| Debug interface | On-board MCU-Link |
| LED | Board LED (verify pin against schematic) |

### Software

| Tool | Purpose |
|---|---|
| C | Firmware development |
| ARM GNU Toolchain | Cross-compilation |
| GNU Make | Build automation |
| VS Code | Source-code editing |
| WSL Ubuntu | Linux development environment |
| CMSIS | ARM Cortex-M core support |
| NXP MCUX Device Headers | MCU register definitions |

---

## 3. Repository Structure

```text
MCXA153_workspace/
│
├── CMSIS_5/                     # ARM CMSIS dependency
│
├── mcux-devices-mcx/             # NXP MCX device headers
│
├── project/
│   │
│   ├── drivers/
│   │   ├── gpio.c               # GPIO driver implementation
│   │   ├── gpio.h               # GPIO driver declarations
│   │   ├── uart.c               # UART driver implementation
│   │   └── uart.h               # UART driver declarations
│   │
│   ├── main.c                   # Main application
│   ├── startup.c                # Startup and vector table
│   ├── linker.ld                # Flash and RAM memory layout
│   └── Makefile                 # Build configuration
│
├── .gitignore
├── .gitmodules
└── README.md
```

---

## 4. GPIO Driver

The GPIO driver provides low-level control of general-purpose input/output pins.

### Concepts involved

- Peripheral clock enabling
- GPIO port configuration
- Pin direction configuration
- Output data control
- Register-level bit manipulation

The current application includes GPIO-related firmware intended for LED control.

The actual LED operation must be verified on the physical development board.

---

## 5. UART Driver

The UART driver provides serial communication functionality.

### Concepts involved

- UART peripheral initialization
- Baud-rate configuration
- Transmit data handling
- Peripheral register access
- Serial communication debugging

UART can be used to print debugging information and monitor firmware execution.

Physical UART communication is pending hardware verification.

---

## 6. Startup Code

The startup file is responsible for preparing the microcontroller before the main application executes.

It includes the startup and interrupt-vector configuration required by this firmware.

Important concepts:

- Reset handler
- Vector table
- Stack initialization
- C application entry point
- Interrupt handler configuration

---

## 7. Linker Script

The custom linker script defines the memory layout of the application.

It specifies the placement of:

- Interrupt vector table
- Program code
- Read-only data
- Initialized data
- Uninitialized data
- Stack and RAM sections

The linker configuration must match the actual MCXA153 memory organization.

---

## 8. Build System

The project uses a Makefile and the ARM GNU Toolchain.

### Compiler

```bash
arm-none-eabi-gcc
```

### Build firmware

Navigate to the project directory:

```bash
cd ~/MCXA153_workspace/project
```

Run:

```bash
make
```

### Clean generated files

```bash
make clean
```

### Check firmware size

```bash
arm-none-eabi-size blink.elf
```

### Inspect ELF sections

```bash
arm-none-eabi-objdump -h blink.elf
```

### Inspect symbols

```bash
arm-none-eabi-nm blink.elf
```

---

## 9. Build Outputs

The build system generates the following firmware artifacts:

| File | Purpose |
|---|---|
| blink.elf | Executable and debugging information |
| blink.bin | Raw binary firmware image |
| blink.hex | Intel HEX firmware image |
| blink.map | Linker memory map |

These are generated files and are excluded from version control.

---

## 10. Build Verification

A previous build produced the following size report:

```text
text    data    bss    dec    hex
344     0       4      348    15c
```

This confirms that the ELF contained the reported code and data sections.

It does not by itself confirm that the firmware has been programmed or tested on the physical board.

---

## 11. Hardware Validation Status

| Test | Status |
|---|---|
| Project structure created | Completed |
| ARM GCC compilation | Completed |
| ELF generation | Completed |
| BIN generation | Completed |
| HEX generation | Completed |
| GPIO LED operation | Pending hardware verification |
| UART transmission | Pending hardware verification |
| Physical board debugging | Pending |

---

## 12. Future Improvements

Planned development:

1. Timer driver
2. PWM driver
3. SPI driver
4. I2C driver
5. ADC driver
6. DMA-based data transfer
7. Interrupt-driven peripheral handling
8. FreeRTOS-based sensor system
9. Bootloader implementation

The goal is to progressively build a deeper understanding of embedded firmware development, peripheral programming, and real-time systems.

---

## 13. Dependencies

This project uses the following upstream repositories:

- ARM CMSIS 5:
  https://github.com/ARM-software/CMSIS_5

- NXP MCUX Device Support:
  https://github.com/nxp-mcuxpresso/mcux-devices-mcx

Dependencies are maintained as Git submodules.

Clone the repository with all dependencies:

```bash
git clone --recurse-submodules https://github.com/YOUR_USERNAME/MCXA153_workspace.git
```

Replace `YOUR_USERNAME` with your GitHub username.

---

## 14. Author

**Arunima Chakraborty**

B.Tech Electrical Engineering  
NIT Jamshedpur

---

## License

License and third-party dependency terms should be reviewed before redistribution.
