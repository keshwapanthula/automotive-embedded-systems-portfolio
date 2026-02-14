/*
 * TM4C123GH6PM Startup Code
 * ARM Cortex-M4F with FPU
 * 
 * This file provides:
 * - Vector table
 * - Reset handler
 * - Default exception handlers
 * - System initialization
 * - C runtime initialization
 */

#include <stdint.h>

/* Stack pointer value (defined by linker) */
extern uint32_t _initial_sp;

/* C runtime initialization symbols (defined by linker) */
extern uint32_t _data;
extern uint32_t _edata;
extern uint32_t _bss;
extern uint32_t _ebss;
extern uint32_t _etext;

/* Main application entry point */
extern int main(void);

/* Forward declarations for exception handlers */
void Reset_Handler(void);
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* TM4C123 specific interrupt handlers */
void GPIOPortA_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortB_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortD_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortE_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UART0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UART1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SSI0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void I2C0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PMW0_FAULT_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PWM0_0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PWM0_1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PWM0_2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void QEI0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void ADC0SS0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void ADC0SS1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void ADC0SS2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void ADC0SS3_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WDT0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer0A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer0B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer1A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer1B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer2A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer2B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Comp0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Comp1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Comp2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysCtrl_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Flash_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortF_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortG_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortH_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UART2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SSI1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer3A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer3B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void QEI1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void CAN0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Hibernate_Handler(void) __attribute__((weak, alias("Default_Handler")));
void USB0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PWM0_3_Handler(void) __attribute__((weak, alias("Default_Handler")));
void uDMA_Handler(void) __attribute__((weak, alias("Default_Handler")));
void uDMAErr_Handler(void) __attribute__((weak, alias("Default_Handler")));
void ADC1SS0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void ADC1SS1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void ADC1SS2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void ADC1SS3_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortJ_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortK_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortL_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SSI2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SSI3_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UART3_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UART4_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UART5_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UART6_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UART7_Handler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void I2C3_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer4A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer4B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer5A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void Timer5B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer0A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer0B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer1A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer1B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer2A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer2B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer3A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer3B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer4A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer4B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer5A_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WTimer5B_Handler(void) __attribute__((weak, alias("Default_Handler")));
void FPU_Handler(void) __attribute__((weak, alias("Default_Handler")));
void I2C4_Handler(void) __attribute__((weak, alias("Default_Handler")));
void I2C5_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortM_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortN_Handler(void) __attribute__((weak, alias("Default_Handler")));
void QEI2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortP0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortP1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortP2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortP3_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortP4_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortP5_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortP6_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortP7_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortQ0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortQ1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortQ2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortQ3_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortQ4_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortQ5_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortQ6_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortQ7_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortR_Handler(void) __attribute__((weak, alias("Default_Handler")));
void GPIOPortS_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PWM1_0_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PWM1_1_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PWM1_2_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PWM1_3_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PWM1_FAULT_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* Alias for Timer0A interrupt handler used in main.c */
void Timer0IntHandler(void) __attribute__((weak, alias("Timer0A_Handler")));

/*
 * Vector table for TM4C123GH6PM
 * Must be placed at address 0x00000000
 */
__attribute__((section(".vectors")))
const void* vector_table[] = {
    &_initial_sp,                // Initial Stack Pointer
    Reset_Handler,               // Reset Handler
    NMI_Handler,                 // NMI Handler
    HardFault_Handler,           // Hard Fault Handler
    MemManage_Handler,           // MPU Fault Handler
    BusFault_Handler,            // Bus Fault Handler
    UsageFault_Handler,          // Usage Fault Handler
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    SVC_Handler,                 // SVCall Handler
    DebugMon_Handler,            // Debug Monitor Handler
    0,                           // Reserved
    PendSV_Handler,              // PendSV Handler
    SysTick_Handler,             // SysTick Handler
    
    /* TM4C123 specific interrupts */
    GPIOPortA_Handler,           // GPIO Port A
    GPIOPortB_Handler,           // GPIO Port B
    GPIOPortC_Handler,           // GPIO Port C
    GPIOPortD_Handler,           // GPIO Port D
    GPIOPortE_Handler,           // GPIO Port E
    UART0_Handler,               // UART0 Rx and Tx
    UART1_Handler,               // UART1 Rx and Tx
    SSI0_Handler,                // SSI0 Rx and Tx
    I2C0_Handler,                // I2C0 Master and Slave
    PMW0_FAULT_Handler,          // PWM Fault
    PWM0_0_Handler,              // PWM Generator 0
    PWM0_1_Handler,              // PWM Generator 1
    PWM0_2_Handler,              // PWM Generator 2
    QEI0_Handler,                // Quadrature Encoder 0
    ADC0SS0_Handler,             // ADC Sequence 0
    ADC0SS1_Handler,             // ADC Sequence 1
    ADC0SS2_Handler,             // ADC Sequence 2
    ADC0SS3_Handler,             // ADC Sequence 3
    WDT0_Handler,                // Watchdog timer
    Timer0A_Handler,             // Timer 0 subtimer A
    Timer0B_Handler,             // Timer 0 subtimer B
    Timer1A_Handler,             // Timer 1 subtimer A
    Timer1B_Handler,             // Timer 1 subtimer B
    Timer2A_Handler,             // Timer 2 subtimer A
    Timer2B_Handler,             // Timer 2 subtimer B
    Comp0_Handler,               // Analog Comparator 0
    Comp1_Handler,               // Analog Comparator 1
    Comp2_Handler,               // Analog Comparator 2
    SysCtrl_Handler,             // System Control (PLL, OSC, BO)
    Flash_Handler,               // FLASH Control
    GPIOPortF_Handler,           // GPIO Port F
    GPIOPortG_Handler,           // GPIO Port G
    GPIOPortH_Handler,           // GPIO Port H
    UART2_Handler,               // UART2 Rx and Tx
    SSI1_Handler,                // SSI1 Rx and Tx
    Timer3A_Handler,             // Timer 3 subtimer A
    Timer3B_Handler,             // Timer 3 subtimer B
    I2C1_Handler,                // I2C1 Master and Slave
    QEI1_Handler,                // Quadrature Encoder 1
    CAN0_Handler,                // CAN0
    CAN1_Handler,                // CAN1
    CAN2_Handler,                // CAN2
    0,                           // Reserved
    Hibernate_Handler,           // Hibernate
    USB0_Handler,                // USB0
    PWM0_3_Handler,              // PWM Generator 3
    uDMA_Handler,                // uDMA Software Transfer
    uDMAErr_Handler,             // uDMA Error
    ADC1SS0_Handler,             // ADC1 Sequence 0
    ADC1SS1_Handler,             // ADC1 Sequence 1
    ADC1SS2_Handler,             // ADC1 Sequence 2
    ADC1SS3_Handler,             // ADC1 Sequence 3
    0,                           // Reserved
    0,                           // Reserved
    GPIOPortJ_Handler,           // GPIO Port J
    GPIOPortK_Handler,           // GPIO Port K
    GPIOPortL_Handler,           // GPIO Port L
    SSI2_Handler,                // SSI2 Rx and Tx
    SSI3_Handler,                // SSI3 Rx and Tx
    UART3_Handler,               // UART3 Rx and Tx
    UART4_Handler,               // UART4 Rx and Tx
    UART5_Handler,               // UART5 Rx and Tx
    UART6_Handler,               // UART6 Rx and Tx
    UART7_Handler,               // UART7 Rx and Tx
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    I2C2_Handler,                // I2C2 Master and Slave
    I2C3_Handler,                // I2C3 Master and Slave
    Timer4A_Handler,             // Timer 4 subtimer A
    Timer4B_Handler,             // Timer 4 subtimer B
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    0,                           // Reserved
    Timer5A_Handler,             // Timer 5 subtimer A
    Timer5B_Handler,             // Timer 5 subtimer B
    WTimer0A_Handler,            // Wide Timer 0 subtimer A
    WTimer0B_Handler,            // Wide Timer 0 subtimer B
    WTimer1A_Handler,            // Wide Timer 1 subtimer A
    WTimer1B_Handler,            // Wide Timer 1 subtimer B
    WTimer2A_Handler,            // Wide Timer 2 subtimer A
    WTimer2B_Handler,            // Wide Timer 2 subtimer B
    WTimer3A_Handler,            // Wide Timer 3 subtimer A
    WTimer3B_Handler,            // Wide Timer 3 subtimer B
    WTimer4A_Handler,            // Wide Timer 4 subtimer A
    WTimer4B_Handler,            // Wide Timer 4 subtimer B
    WTimer5A_Handler,            // Wide Timer 5 subtimer A
    WTimer5B_Handler,            // Wide Timer 5 subtimer B
    FPU_Handler,                 // FPU
    0,                           // Reserved
    0,                           // Reserved
    I2C4_Handler,                // I2C4 Master and Slave
    I2C5_Handler,                // I2C5 Master and Slave
    GPIOPortM_Handler,           // GPIO Port M
    GPIOPortN_Handler,           // GPIO Port N
    QEI2_Handler,                // Quadrature Encoder 2
    0,                           // Reserved
    0,                           // Reserved
    GPIOPortP0_Handler,          // GPIO Port P (Summary or P0)
    GPIOPortP1_Handler,          // GPIO Port P1
    GPIOPortP2_Handler,          // GPIO Port P2
    GPIOPortP3_Handler,          // GPIO Port P3
    GPIOPortP4_Handler,          // GPIO Port P4
    GPIOPortP5_Handler,          // GPIO Port P5
    GPIOPortP6_Handler,          // GPIO Port P6
    GPIOPortP7_Handler,          // GPIO Port P7
    GPIOPortQ0_Handler,          // GPIO Port Q (Summary or Q0)
    GPIOPortQ1_Handler,          // GPIO Port Q1
    GPIOPortQ2_Handler,          // GPIO Port Q2
    GPIOPortQ3_Handler,          // GPIO Port Q3
    GPIOPortQ4_Handler,          // GPIO Port Q4
    GPIOPortQ5_Handler,          // GPIO Port Q5
    GPIOPortQ6_Handler,          // GPIO Port Q6
    GPIOPortQ7_Handler,          // GPIO Port Q7
    GPIOPortR_Handler,           // GPIO Port R
    GPIOPortS_Handler,           // GPIO Port S
    PWM1_0_Handler,              // PWM 1 Generator 0
    PWM1_1_Handler,              // PWM 1 Generator 1
    PWM1_2_Handler,              // PWM 1 Generator 2
    PWM1_3_Handler,              // PWM 1 Generator 3
    PWM1_FAULT_Handler           // PWM 1 Fault
};

/*
 * Reset Handler - Entry point after reset
 * Initializes C runtime and calls main()
 */
void Reset_Handler(void)
{
    uint32_t *src, *dest;
    
    /* Copy the data segment initializers from flash to SRAM */
    src = &_etext;
    for (dest = &_data; dest < &_edata; ) {
        *dest++ = *src++;
    }
    
    /* Zero fill the bss segment */
    for (dest = &_bss; dest < &_ebss; ) {
        *dest++ = 0;
    }
    
    /* Enable the floating-point unit */
    __asm volatile (
        "LDR.W  R0, =0xE000ED88    \n\t"  // CPACR address
        "LDR    R1, [R0]           \n\t"  // Read CPACR
        "ORR    R1, R1, #(0xF << 20) \n\t"  // Enable CP10 and CP11 (FPU)
        "STR    R1, [R0]           \n\t"  // Write back CPACR
        "DSB                       \n\t"  // Data sync barrier
        "ISB                       \n\t"  // Instruction sync barrier
    );
    
    /* Call the application's entry point */
    main();
    
    /* If main() returns, enter infinite loop */
    while (1) {
        __asm volatile ("NOP");
    }
}

/*
 * Default exception handler
 * All undefined handlers will alias to this function
 */
void Default_Handler(void)
{
    /* Enter an infinite loop */
    while (1) {
        __asm volatile ("NOP");
    }
}