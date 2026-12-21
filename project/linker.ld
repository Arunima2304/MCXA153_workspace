
ENTRY(Reset_Handler)

MEMORY
{
    /* First 32 KB reserved for bootloader */
    FLASH (rx)  : ORIGIN = 0x00008000, LENGTH = 96K

    /* Keep the existing application RAM allocation */
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 24K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    .isr_vector :
    {
        . = ALIGN(128);
        KEEP(*(.isr_vector))
    } > FLASH

    .text :
    {
        *(.text*)
        *(.rodata*)
        *(.ARM.extab*)
        *(.ARM.exidx*)
        . = ALIGN(4);
    } > FLASH

    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    ASSERT(ADDR(.isr_vector) == 0x00008000,
           "Application vector table is not at 0x8000")

    ASSERT(_ebss <= ORIGIN(RAM) + LENGTH(RAM),
           "Application exceeds RAM")
}
