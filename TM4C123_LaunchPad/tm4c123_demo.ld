/*
 * TM4C123GH6PM Linker Script
 * ARM Cortex-M4F Memory Layout
 * 
 * Memory configuration:
 * - Flash: 256KB (0x00000000 - 0x0003FFFF)
 * - SRAM:  32KB  (0x20000000 - 0x20007FFF)
 * 
 * Vector Table: 0x00000000 (Flash)
 * Application:  0x00000200+ (Flash)
 * RAM:          0x20000000+ (SRAM)
 */

MEMORY
{
    FLASH (rx) : ORIGIN = 0x00000000, LENGTH = 256K
    SRAM (rwx) : ORIGIN = 0x20000000, LENGTH = 32K
}

/* Entry point */
ENTRY(Reset_Handler)

/* Stack size configuration */
_stack_size = 2048;

/* Heap size configuration */
_heap_size = 1024;

SECTIONS
{
    /* Vector table in flash */
    .vectors :
    {
        KEEP(*(.vectors))
        . = ALIGN(4);
    } > FLASH
    
    /* Program code in flash */
    .text :
    {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
        
        /* C++ constructor/destructor tables */
        . = ALIGN(4);
        KEEP(*(.init))
        KEEP(*(.fini))
        
        . = ALIGN(4);
        __preinit_array_start = .;
        KEEP(*(.preinit_array*))
        __preinit_array_end = .;
        
        . = ALIGN(4);
        __init_array_start = .;
        KEEP(*(.init_array*))
        __init_array_end = .;
        
        . = ALIGN(4);
        __fini_array_start = .;
        KEEP(*(.fini_array*))
        __fini_array_end = .;
        
        . = ALIGN(4);
    } > FLASH
    
    /* ARM exception unwinding information */
    .ARM.extab :
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > FLASH
    
    .ARM :
    {
        __exidx_start = .;
        *(.ARM.exidx*)
        __exidx_end = .;
    } > FLASH
    
    /* End of flash content */
    _etext = .;
    
    /* Initialized data section (copied from flash to RAM at startup) */
    .data : AT(_etext)
    {
        _data = .;
        . = ALIGN(4);
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM
    
    /* Uninitialized data section (zero-initialized at startup) */
    .bss :
    {
        _bss = .;
        . = ALIGN(4);
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM
    
    /* Heap section (for dynamic memory allocation) */
    .heap :
    {
        _heap = .;
        . = . + _heap_size;
        . = ALIGN(4);
        _eheap = .;
    } > SRAM
    
    /* Stack section (grows downward from top of RAM) */
    .stack :
    {
        . = ALIGN(4);
        . = . + _stack_size;
        . = ALIGN(4);
        _estack = .;
    } > SRAM
    
    /* Debug information */
    .debug_info     0 : { *(.debug_info .gnu.linkonce.wi.*) }
    .debug_abbrev   0 : { *(.debug_abbrev) }
    .debug_line     0 : { *(.debug_line) }
    .debug_frame    0 : { *(.debug_frame) }
    .debug_str      0 : { *(.debug_str) }
    .debug_loc      0 : { *(.debug_loc) }
    .debug_macinfo  0 : { *(.debug_macinfo) }
    .debug_pubnames 0 : { *(.debug_pubnames) }
    .debug_ranges   0 : { *(.debug_ranges) }
    .debug_pubtypes 0 : { *(.debug_pubtypes) }
    .debug_gdb_scripts 0 : { *(.debug_gdb_scripts) }
    
    /* Remove unwanted sections */
    /DISCARD/ :
    {
        libc.a (*)
        libm.a (*)
        libgcc.a (*)
    }
}

/* Stack pointer initial value (top of RAM) */
_initial_sp = ORIGIN(SRAM) + LENGTH(SRAM);

/* Memory usage symbols */
_ram_start = ORIGIN(SRAM);
_ram_end = ORIGIN(SRAM) + LENGTH(SRAM);
_flash_start = ORIGIN(FLASH);
_flash_end = ORIGIN(FLASH) + LENGTH(FLASH);

/* Check for stack overflow */
ASSERT(_estack <= _ram_end, "Stack overflow detected!")
ASSERT(_eheap <= _estack - _stack_size, "Heap and stack collision!")