/*
 * Simple TM4C123 Linker Script
 * Basic memory layout for hardware testing
 */

MEMORY
{
    FLASH (rx) : ORIGIN = 0x00000000, LENGTH = 256K
    SRAM (rwx) : ORIGIN = 0x20000000, LENGTH = 32K
}

ENTRY(Reset_Handler)

SECTIONS
{
    .vectors 0x00000000 :
    {
        KEEP(*(.vectors))
    } > FLASH
    
    .text :
    {
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
    } > FLASH
    
    .data : AT (ADDR(.text) + SIZEOF(.text))
    {
        _data_start = .;
        *(.data)
        *(.data*)
        _data_end = .;
    } > SRAM
    
    .bss :
    {
        _bss_start = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        _bss_end = .;
    } > SRAM
    
    _estack = ORIGIN(SRAM) + LENGTH(SRAM);
}