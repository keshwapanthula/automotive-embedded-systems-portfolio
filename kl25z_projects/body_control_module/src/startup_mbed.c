/*
 * Minimal startup for KL25Z MBED compatibility
 */

#include <stdint.h>

extern uint32_t __StackTop;
extern uint32_t __data_start__;
extern uint32_t __data_end__;
extern uint32_t __etext;
extern uint32_t __bss_start__;
extern uint32_t __bss_end__;

extern int main(void);

void Reset_Handler(void);
void Default_Handler(void) __attribute__((weak));

// Minimal vector table
__attribute__((section(".vector_table")))
void (*const g_pfnVectors[])(void) = {
    (void (*)(void))(&__StackTop),  // Stack pointer
    Reset_Handler,                  // Reset handler
    Default_Handler,                // NMI
    Default_Handler,                // Hard Fault
    0, 0, 0, 0, 0, 0, 0,           // Reserved
    Default_Handler,                // SVCall
    0, 0,                          // Reserved
    Default_Handler,                // PendSV
    Default_Handler,                // SysTick
};

void Reset_Handler(void) {
    uint32_t *pSrc, *pDest;
    
    // Copy data section
    pSrc = &__etext;
    pDest = &__data_start__;
    while (pDest < &__data_end__) {
        *pDest++ = *pSrc++;
    }
    
    // Clear BSS
    pDest = &__bss_start__;
    while (pDest < &__bss_end__) {
        *pDest++ = 0;
    }
    
    // Call main
    main();
    
    // Should never reach here
    while(1);
}

void Default_Handler(void) {
    while(1);
}