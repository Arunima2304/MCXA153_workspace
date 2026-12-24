# MCXA153 Bare-Metal Embedded C Workspace

A register-level Embedded C development workspace for the **NXP MCXA153 Cortex-M33 microcontroller**, targeting the FRDM-MCXA153 development board.

This project focuses on understanding microcontroller initialization, startup code, peripheral registers, driver development, linker configuration, and firmware build workflows without relying on a high-level hardware abstraction framework.

## 1. Project Overview

**Target:** NXP MCXA153 (ARM Cortex-M33)  
**Development Board:** FRDM-MCXA153  
**Language:** C  
**Compiler:** GNU Arm Embedded Toolchain (`arm-none-eabi-gcc`)  
**Architecture:** ARM Cortex-M33  
**Development Environment:** Ubuntu 24.04 on WSL2  
**Build System:** GNU Make

### Implemented driver modules

- GPIO
- UART / LPUART
- Timer / CTIMER
- PWM
- SPI
- I2C

The workspace also contains startup code, linker configuration, and a separate bootloader development area.

## 2. System Architecture

The following diagram illustrates the intended firmware architecture and the relationship between startup code, application code, peripheral drivers, and the microcontroller.

```mermaid
flowchart TD
    A[Power ON / Reset] --> B[Reset Handler]
    B --> C[Initialize Runtime Environment]

    C --> D[Copy .data from Flash to RAM]
    D --> E[Clear .bss Section]
    E --> F[Call main]

    F --> G[Application Layer]

    G --> H[GPIO Driver]
    G --> I[UART Driver]
    G --> J[Timer Driver]
    G --> K[PWM Driver]
    G --> L[SPI Driver]
    G --> M[I2C Driver]

    H --> N[MCXA153 Peripheral Registers]
    I --> N
    J --> N
    K --> N
    L --> N
    M --> N

    N --> O[MCXA153 Cortex-M33 MCU]

    classDef startup fill:#dbeafe,stroke:#2563eb,color:#111827
    classDef application fill:#dcfce7,stroke:#16a34a,color:#111827
    classDef driver fill:#fef3c7,stroke:#d97706,color:#111827
    classDef hardware fill:#f3e8ff,stroke:#9333ea,color:#111827

    class A,B,C,D,E startup
    class F,G application
    class H,I,J,K,L,M driver
    class N,O hardware
```

*Note: This is the intended architectural organization, not a claim that every driver is currently invoked by the application.*

## 3. Startup and Initialization Flow

The startup code establishes the minimum C runtime environment before transferring execution to the application.

```mermaid
flowchart TD
    A[MCXA153 Reset] --> B[Reset_Handler]
    B --> C[Initialize Stack Pointer]
    C --> D[Copy .data Section]
    D --> E[Clear .bss Section]
    E --> F[Call main]
    F --> G[Application Execution]
    G --> H[Peripheral Driver Operations]
```

### Startup responsibilities

| Component | Responsibility |
|---|---|
| Vector Table | Defines exception and interrupt entry points |
| Reset Handler | Initial execution after reset |
| Stack Pointer | Establishes stack memory |
| `.data` | Copies initialized global/static variables into RAM |
| `.bss` | Initializes zero-initialized global/static variables |
| `main()` | Starts application execution |

## 4. Driver Architecture

The project maintains separate source and header files for individual peripheral drivers.

```mermaid
flowchart TD
    A[Application: main.c]

    A --> B[Peripheral Drivers]

    B --> C[GPIO]
    B --> D[UART]
    B --> E[Timer]
    B --> F[PWM]
    B --> G[SPI]
    B --> H[I2C]

    C --> I[Hardware Register Access]
    D --> I
    E --> I
    F --> I
    G --> I
    H --> I

    I --> J[MCXA153 MCU]
```

### Driver descriptions

| Driver | Purpose |
|---|---|
| GPIO | Digital input/output control |
| UART | Serial communication |
| Timer | Hardware timing and periodic events |
| PWM | Pulse-width modulation |
| SPI | Synchronous serial communication |
| I2C | Two-wire serial communication |

The driver organization separates peripheral-specific implementation from application-level code.

## 5. Build System and Compilation Flow

The project uses the GNU Arm Embedded Toolchain to compile and link firmware for the Cortex-M33 processor.

```mermaid
flowchart TD
    A[Embedded C Source Files] --> B[ARM GCC Compiler]
    B --> C[Object Files .o]
    C --> D[Linker]
    E[linker.ld] --> D
    D --> F[ELF Firmware]
    F --> G[Binary / HEX Output]
    F --> H[Map File and Size Analysis]
```

### Toolchain

- `arm-none-eabi-gcc` – Compilation
- `arm-none-eabi-ld` – Linking through GCC
- `arm-none-eabi-objcopy` – Binary and HEX generation
- `arm-none-eabi-size` – Firmware size analysis
- `arm-none-eabi-objdump` – Disassembly and inspection
- `arm-none-eabi-nm` – Symbol inspection
- GNU Make – Build automation

### Build instructions

```bash
# Clone the repository
git clone --recurse-submodules https://github.com/Arunima2304/MCXA153_workspace.git

# Enter the application directory
cd MCXA153_workspace/project

# Build firmware
make

# Inspect firmware size
arm-none-eabi-size blink.elf

# Inspect symbols
arm-none-eabi-nm blink.elf

# Inspect disassembly
arm-none-eabi-objdump -d blink.elf
```

## 6. Memory Layout

The application linker configuration defines the MCU memory regions.

| Memory Region | Start Address | Size |
|---|---:|---:|
| FLASH | `0x00000000` | 128 KB |
| RAM | `0x20000000` | 24 KB |

### Firmware memory organization

```mermaid
flowchart TD
    A[MCXA153 Memory Layout]

    A --> B[FLASH]
    A --> C[RAM]

    B --> D[Vector Table]
    B --> E[Program Code .text]
    B --> F[Read Only Data .rodata]
    B --> G[Initial .data Values]

    C --> H[Initialized Variables .data]
    C --> I[Zero Initialized Variables .bss]
    C --> J[Heap / Stack Reserved Space]
```

### Important linker sections

| Section | Purpose |
|---|---|
| `.isr_vector` | Interrupt vector table |
| `.text` | Executable instructions |
| `.rodata` | Read-only constants |
| `.data` | Initialized global/static variables |
| `.bss` | Zero-initialized variables |
| Stack | Function calls and local variables |
| Heap | Dynamic memory allocation, if configured |

The linker script controls the placement of these sections in Flash and RAM.

## 7. Repository Structure

```text
MCXA153_workspace/
│
├── project/
│   ├── drivers/
│   │   ├── gpio.c
│   │   ├── gpio.h
│   │   ├── uart.c
│   │   ├── uart.h
│   │   ├── timer.c
│   │   ├── timer.h
│   │   ├── pwm.c
│   │   ├── pwm.h
│   │   ├── spi.c
│   │   ├── spi.h
│   │   ├── i2c.c
│   │   └── i2c.h
│   │
│   ├── main.c
│   ├── startup.c
│   ├── linker.ld
│   └── Makefile
│
├── bootloader/
│   └── Separate bootloader development area
│
├── CMSIS_5/
│
├── mcux-devices-mcx/
│
├── README.md
└── .gitmodules
```

*The tree represents the documented workspace organization. Adjust individual filenames if your current checkout differs.*

## 8. Development and Debugging

The project uses a software-first development workflow to understand firmware behavior and compilation.

Key development activities:

- Register-level peripheral driver development.
- ARM Cortex-M33 compilation and linking.
- Startup code and runtime initialization.
- Linker script and memory section analysis.
- ELF, HEX and binary generation.
- Firmware size inspection.
- Symbol-table and disassembly analysis.
- Git-based source control and project organization.

## 9. Current Project Status

| Component | Status |
|---|---|
| ARM GCC build environment | Configured |
| Startup code | Implemented |
| Linker configuration | Configured |
| GPIO driver | Source module present |
| UART driver | Source module present |
| Timer driver | Source module present |
| PWM driver | Source module present |
| SPI driver | Source module present |
| I2C driver | Source module present |
| Bootloader | Separate development area |
| Physical peripheral validation | Not yet verified |

## 10. Learning Objectives

This project is intended to strengthen practical understanding of:

1. ARM Cortex-M33 architecture.
2. Bare-metal Embedded C programming.
3. Memory-mapped peripheral registers.
4. MCU startup and initialization.
5. Linker scripts and embedded memory organization.
6. Peripheral driver architecture.
7. Cross-compilation and firmware generation.
8. Low-level debugging and binary analysis.

---

**Repository:** [MCXA153_workspace](https://github.com/Arunima2304/MCXA153_workspace)

**Target Platform:** FRDM-MCXA153 | NXP MCXA153 | ARM Cortex-M33
