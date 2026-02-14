/*
 * Linker script for KL25Z Body Control Module
 * Target: MKL25Z128VLK4 (Cortex-M0+)
 * 
 * Memory Layout:
 * - Flash: 128KB (0x00000000 - 0x0001FFFF) 
 * - RAM:   16KB  (0x1FFFF000 - 0x20002FFF)
 * - Stack: 2KB
 * - Heap:  1KB
 */

MEMORY
{
    /* Flash memory - 128KB */
    FLASH (rx) : ORIGIN = 0x00000000, LENGTH = 128K
    
    /* RAM memory - 16KB */
    RAM (rwx)  : ORIGIN = 0x1FFFF000, LENGTH = 16K
}

/* Stack size */
__stack_size = 2048;

/* Heap size */ 
__heap_size = 1024;

/* Entry point */
ENTRY(Reset_Handler)

SECTIONS
{
    /* Vector table and startup code */
    .vectors :
    {
        . = ALIGN(4);
        KEEP(*(.vector_table))
        KEEP(*(.startup_code))
        . = ALIGN(4);
    } > FLASH
    
    /* Program code and constants */
    .text :
    {
        . = ALIGN(4);
        *(.text)           /* Main program code */
        *(.text*)          /* Additional code sections */
        *(.rodata)         /* Read-only data */
        *(.rodata*)        /* Additional read-only data */
        
        KEEP(*(.init))
        KEEP(*(.fini))
        
        /* C++ constructors/destructors */
        . = ALIGN(4);
        PROVIDE_HIDDEN(__preinit_array_start = .);
        KEEP(*(.preinit_array*))
        PROVIDE_HIDDEN(__preinit_array_end = .);
        
        . = ALIGN(4);
        PROVIDE_HIDDEN(__init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array*))
        PROVIDE_HIDDEN(__init_array_end = .);
        
        . = ALIGN(4);
        PROVIDE_HIDDEN(__fini_array_start = .);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array*))
        PROVIDE_HIDDEN(__fini_array_end = .);
        
        . = ALIGN(4);
    } > FLASH
    
    /* ARM unwind tables for exception handling */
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
    
    /* Copy table for data initialization */
    .copy.table :
    {
        . = ALIGN(4);
        __copy_table_start__ = .;
        LONG (__etext)                /* Source address */
        LONG (__data_start__)         /* Destination start */
        LONG (__data_end__ - __data_start__) /* Size */
        __copy_table_end__ = .;
    } > FLASH
    
    /* Zero table for BSS initialization */  
    .zero.table :
    {
        . = ALIGN(4);
        __zero_table_start__ = .;
        LONG (__bss_start__)          /* BSS start */
        LONG (__bss_end__ - __bss_start__) /* BSS size */
        __zero_table_end__ = .;
    } > FLASH
    
    /* End of flash content */
    __etext = .;
    
    /* Initialized data section */
    .data : AT (__etext)
    {
        . = ALIGN(4);
        __data_start__ = .;
        *(.data)
        *(.data*)
        
        . = ALIGN(4);
        /* All data end */
        __data_end__ = .;
    } > RAM
    
    /* Uninitialized data section */
    .bss :
    {
        . = ALIGN(4);
        __bss_start__ = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        
        . = ALIGN(4);
        __bss_end__ = .;
    } > RAM
    
    /* End symbol for C library */
    . = ALIGN(8);
    end = .;
    _end = .;
    
    /* Heap section */
    .heap (COPY):
    {
        . = ALIGN(8);
        __heap_start__ = .;
        . = . + __heap_size;
        . = ALIGN(8);
        __heap_end__ = .;
    } > RAM
    
    /* Stack section */
    .stack (COPY):
    {
        . = ALIGN(8);
        . = . + __stack_size;
        . = ALIGN(8);
        __stack_top__ = .;
    } > RAM
    
    /* Set stack pointer */
    __StackTop = ORIGIN(RAM) + LENGTH(RAM);
    __stack = __StackTop;
    
    /* Memory usage check */
    __ram_end__ = ORIGIN(RAM) + LENGTH(RAM);
    
    ASSERT(__stack_top__ <= __ram_end__, "Stack overflow! Reduce stack size or optimize memory usage")
    
    /* Provide symbols for memory usage calculation */
    __flash_used__ = __etext - ORIGIN(FLASH);
    __ram_used__ = __stack_top__ - ORIGIN(RAM);
    
    /* Debug sections */
    
    /* DWARF debug sections */
    .debug_info     0 : { *(.debug_info .gnu.linkonce.wi.*) }
    .debug_abbrev   0 : { *(.debug_abbrev) }
    .debug_line     0 : { *(.debug_line .debug_line.* .debug_line_end) }
    .debug_frame    0 : { *(.debug_frame) }
    .debug_str      0 : { *(.debug_str) }
    .debug_loc      0 : { *(.debug_loc) }
    .debug_macinfo  0 : { *(.debug_macinfo) }
    .debug_weaknames 0 : { *(.debug_weaknames) }
    .debug_funcnames 0 : { *(.debug_funcnames) }
    .debug_typenames 0 : { *(.debug_typenames) }
    .debug_varnames  0 : { *(.debug_varnames) }
    
    /* Discard sections */
    /DISCARD/ :
    {
        libc.a (*)
        libm.a (*)
        libgcc.a (*)
    }
}