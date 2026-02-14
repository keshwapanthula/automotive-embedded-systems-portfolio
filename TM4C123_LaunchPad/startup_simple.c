/*
 * TM4C123GH6PM Simple Startup Code
 * Minimal version for hardware testing
 */

#include <stdint.h>

/* Stack pointer (defined by linker) */
extern uint32_t _estack;

/* Main application entry point */
extern int main(void);

/* Exception handlers */
void Reset_Handler(void);
void Default_Handler(void);

/* Exception handler aliases */
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* Simple vector table */
__attribute__((section(".vectors")))
const void* vector_table[] = {
    (void*)0x20008000,      // Initial Stack Pointer (top of 32KB SRAM)
    Reset_Handler,          // Reset Handler
    NMI_Handler,           // NMI Handler  
    HardFault_Handler,     // Hard Fault Handler
    MemManage_Handler,     // MPU Fault Handler
    BusFault_Handler,      // Bus Fault Handler
    UsageFault_Handler,    // Usage Fault Handler
    0, 0, 0, 0,            // Reserved
    SVC_Handler,           // SVCall Handler
    DebugMon_Handler,      // Debug Monitor Handler
    0,                     // Reserved
    PendSV_Handler,        // PendSV Handler
    SysTick_Handler,       // SysTick Handler
    
    /* First few external interrupts (rest default to Default_Handler) */
    Default_Handler,       // GPIO Port A
    Default_Handler,       // GPIO Port B
    Default_Handler,       // GPIO Port C
    Default_Handler,       // GPIO Port D
    Default_Handler,       // GPIO Port E
    Default_Handler,       // UART0
    Default_Handler,       // UART1
    Default_Handler,       // SSI0
    Default_Handler,       // I2C0
    Default_Handler,       // PWM Fault
    Default_Handler,       // PWM Generator 0
    Default_Handler,       // PWM Generator 1
    Default_Handler,       // PWM Generator 2
    Default_Handler,       // QEI0
    Default_Handler,       // ADC0 Sequence 0
    Default_Handler,       // ADC0 Sequence 1
    Default_Handler,       // ADC0 Sequence 2
    Default_Handler,       // ADC0 Sequence 3
    Default_Handler,       // Watchdog Timer
    Default_Handler,       // Timer0A
    Default_Handler,       // Timer0B
    Default_Handler,       // Timer1A
    Default_Handler,       // Timer1B
    Default_Handler,       // Timer2A
    Default_Handler,       // Timer2B
    Default_Handler,       // Analog Comparator 0
    Default_Handler,       // Analog Comparator 1
    Default_Handler,       // Analog Comparator 2
    Default_Handler,       // System Control
    Default_Handler,       // Flash Control
    Default_Handler,       // GPIO Port F
};

/* Reset Handler */
void Reset_Handler(void)
{
    /* Enable FPU if needed */
    __asm volatile (
        "LDR.W  R0, =0xE000ED88    \n"  // CPACR
        "LDR    R1, [R0]           \n"  
        "ORR    R1, R1, #(0xF << 20) \n"  // Enable CP10,CP11  
        "STR    R1, [R0]           \n"
        "DSB                       \n"
        "ISB                       \n"
    );
    
    /* Call main */
    main();
    
    /* Should never return */
    while (1) {}
}

/* Default exception handler */
void Default_Handler(void)
{
    while (1) {}
}