/**
 * @file S32K312_bootloader.ld
 * @brief Linker script for Bootloader on S32K312
 * @details Defines memory layout for bootloader region (0x00000000 - 0x00007FFF)
 * 
 * Memory Layout:
 * - Flash: 0x00000000 - 0x00007FFF (32KB Bootloader)
 * - RAM:   0x20000000 - 0x20001FFF (8KB for bootloader)
 * 
 * Usage: arm-none-eabi-gcc -T S32K312_bootloader.ld bootloader.o -o bootloader.elf
 */

ENTRY(main)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 32K   /* Bootloader region */
    RAM (rwx)   : ORIGIN = 0x20000000, LENGTH = 8K    /* Bootloader RAM */
}

/* Stack and heap sizes */
_stack_size = 0x1000;  /* 4KB stack */
_heap_size  = 0x0400;  /* 1KB heap */

/* End of stack (top of RAM) */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* Vector table must be at 0x00000000 */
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

    /* ARM exception unwinding (optional) */
    .ARM.extab : { *(.ARM.extab* .gnu.linkonce.armextab.*) } > FLASH
    .ARM : { *(.ARM.exidx*) } > FLASH

    /* Initialized data (copied from Flash to RAM at startup) */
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

    /* Uninitialized data (zeroed at startup) */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        __bss_start__ = _sbss;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
        __bss_end__ = _ebss;
    } > RAM

    /* Symbol for end of BSS */
    end = .;
    _end = .;

    /* Heap section */
    .heap :
    {
        . = ALIGN(8);
        _heap_start = .;
        . = . + _heap_size;
        _heap_end = .;
    } > RAM

    /* Stack section (grows downward) */
    .stack :
    {
        . = ALIGN(8);
        _stack_start = .;
        . = . + _stack_size;
        _stack_end = .;
    } > RAM
}
