/**
 * @file S32K312_application.ld
 * @brief Linker script for Application on S32K312
 * @details Defines memory layout for application region (0x00010000 - 0x0007FFFF)
 * 
 * Memory Layout:
 * - Flash: 0x00010000 - 0x0007FFFF (448KB Application)
 * - RAM:   0x20002000 - 0x2000FFFF (56KB for application)
 * 
 * Note: First 256 bytes of flash reserved for application header
 * 
 * Usage: arm-none-eabi-gcc -T S32K312_application.ld app.o -o application.elf
 */

ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00010000, LENGTH = 448K  /* Application region */
    RAM (rwx)   : ORIGIN = 0x20002000, LENGTH = 56K   /* Application RAM */
}

/* Stack and heap sizes */
_stack_size = 0x2000;  /* 8KB stack */
_heap_size  = 0x1000;  /* 4KB heap */

SECTIONS
{
    /* Application header (256 bytes) - must be first */
    .app_header :
    {
        . = ALIGN(4);
        KEEP(*(.app_header))
        . = 256;  /* Ensure header is exactly 256 bytes */
    } > FLASH

    /* Vector table follows header */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* Code section */
    .text :
    {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    .ARM.extab : { *(.ARM.extab* .gnu.linkonce.armextab.*) } > FLASH
    .ARM : { *(.ARM.exidx*) } > FLASH

    /* Initialized data */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT> FLASH

    _sidata = LOADADDR(.data);

    /* Uninitialized data */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* Heap */
    .heap :
    {
        . = ALIGN(8);
        _heap_start = .;
        . = . + _heap_size;
        _heap_end = .;
    } > RAM

    /* Stack */
    .stack :
    {
        . = ALIGN(8);
        _stack_start = .;
        . = . + _stack_size;
        _stack_end = .;
    } > RAM

    _end = .;
}
