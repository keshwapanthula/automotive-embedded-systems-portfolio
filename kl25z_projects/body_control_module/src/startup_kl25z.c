/*
 * Startup file for KL25Z Body Control Module  
 * Target: MKL25Z128VLK4 (Cortex-M0+)
 * 
 * Provides:
 * - Vector table
 * - Reset handler 
 * - Default interrupt handlers
 * - System initialization
 */

#include <stdint.h>

/* Stack top address */
extern uint32_t __stack;

/* Linker symbols */
extern uint32_t __etext;
extern uint32_t __data_start__;
extern uint32_t __data_end__;
extern uint32_t __bss_start__;
extern uint32_t __bss_end__;

/* Main application entry point */
extern int main(void);

/* Function prototypes */
void Reset_Handler(void);
void Default_Handler(void);

/* Core exception handlers */
void NMI_Handler(void)                  __attribute__ ((weak, alias("Default_Handler")));
void HardFault_Handler(void)            __attribute__ ((weak, alias("Default_Handler")));
void SVC_Handler(void)                  __attribute__ ((weak, alias("Default_Handler")));  
void PendSV_Handler(void)               __attribute__ ((weak, alias("Default_Handler")));
void SysTick_Handler(void)              __attribute__ ((weak, alias("Default_Handler")));

/* KL25Z specific interrupt handlers */
void DMA0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void DMA1_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void DMA2_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void DMA3_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void MCM_IRQHandler(void)               __attribute__ ((weak, alias("Default_Handler")));
void FTFL_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void PMC_IRQHandler(void)               __attribute__ ((weak, alias("Default_Handler")));
void LLW_IRQHandler(void)               __attribute__ ((weak, alias("Default_Handler")));
void I2C0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void I2C1_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void SPI0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void UART0_IRQHandler(void)             __attribute__ ((weak, alias("Default_Handler")));
void UART1_IRQHandler(void)             __attribute__ ((weak, alias("Default_Handler")));
void UART2_IRQHandler(void)             __attribute__ ((weak, alias("Default_Handler")));
void ADC0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void CMP0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void TPM0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void TPM1_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void TPM2_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void RTC_IRQHandler(void)               __attribute__ ((weak, alias("Default_Handler")));
void RTC_Seconds_IRQHandler(void)       __attribute__ ((weak, alias("Default_Handler")));
void PIT_IRQHandler(void)               __attribute__ ((weak, alias("Default_Handler")));
void I2S0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void USB0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void DAC0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void TSI0_IRQHandler(void)              __attribute__ ((weak, alias("Default_Handler")));
void MCG_IRQHandler(void)               __attribute__ ((weak, alias("Default_Handler")));
void LPTimer_IRQHandler(void)           __attribute__ ((weak, alias("Default_Handler")));
void LCD_IRQHandler(void)               __attribute__ ((weak, alias("Default_Handler")));
void PORTA_IRQHandler(void)             __attribute__ ((weak, alias("Default_Handler")));
void PORTC_PORTD_IRQHandler(void)       __attribute__ ((weak, alias("Default_Handler")));

/*
 * Vector table - must be placed at address 0x00000000
 */
__attribute__ ((section(".vector_table")))
void (* const g_pfnVectors[])(void) = {
    (void (*)(void))(&__stack),         /* 0x00000000 - Initial stack pointer */
    Reset_Handler,                      /* 0x00000004 - Reset handler */
    NMI_Handler,                        /* 0x00000008 - NMI handler */
    HardFault_Handler,                  /* 0x0000000C - Hard fault handler */
    0,                                  /* 0x00000010 - Reserved */
    0,                                  /* 0x00000014 - Reserved */
    0,                                  /* 0x00000018 - Reserved */
    0,                                  /* 0x0000001C - Reserved */
    0,                                  /* 0x00000020 - Reserved */
    0,                                  /* 0x00000024 - Reserved */
    0,                                  /* 0x00000028 - Reserved */
    SVC_Handler,                        /* 0x0000002C - SVCall handler */
    0,                                  /* 0x00000030 - Reserved */
    0,                                  /* 0x00000034 - Reserved */
    PendSV_Handler,                     /* 0x00000038 - PendSV handler */
    SysTick_Handler,                    /* 0x0000003C - SysTick handler */
    
    /* External interrupts */
    DMA0_IRQHandler,                    /* 0x00000040 - DMA Channel 0 */
    DMA1_IRQHandler,                    /* 0x00000044 - DMA Channel 1 */
    DMA2_IRQHandler,                    /* 0x00000048 - DMA Channel 2 */
    DMA3_IRQHandler,                    /* 0x0000004C - DMA Channel 3 */
    MCM_IRQHandler,                     /* 0x00000050 - MCM */
    FTFL_IRQHandler,                    /* 0x00000054 - Flash memory */
    PMC_IRQHandler,                     /* 0x00000058 - Power management */
    LLW_IRQHandler,                     /* 0x0000005C - Low leakage wakeup */
    I2C0_IRQHandler,                    /* 0x00000060 - I2C0 */
    I2C1_IRQHandler,                    /* 0x00000064 - I2C1 */
    SPI0_IRQHandler,                    /* 0x00000068 - SPI0 */
    SPI1_IRQHandler,                    /* 0x0000006C - SPI1 */
    UART0_IRQHandler,                   /* 0x00000070 - UART0 Status and error */
    UART1_IRQHandler,                   /* 0x00000074 - UART1 Status and error */
    UART2_IRQHandler,                   /* 0x00000078 - UART2 Status and error */
    ADC0_IRQHandler,                    /* 0x0000007C - ADC0 */
    CMP0_IRQHandler,                    /* 0x00000080 - CMP0 */
    TPM0_IRQHandler,                    /* 0x00000084 - TPM0 */
    TPM1_IRQHandler,                    /* 0x00000088 - TPM1 */
    TPM2_IRQHandler,                    /* 0x0000008C - TPM2 */
    RTC_IRQHandler,                     /* 0x00000090 - RTC alarm */
    RTC_Seconds_IRQHandler,             /* 0x00000094 - RTC seconds */
    PIT_IRQHandler,                     /* 0x00000098 - PIT */
    I2S0_IRQHandler,                    /* 0x0000009C - I2S0 */
    USB0_IRQHandler,                    /* 0x000000A0 - USB0 */
    DAC0_IRQHandler,                    /* 0x000000A4 - DAC0 */
    TSI0_IRQHandler,                    /* 0x000000A8 - TSI0 */
    MCG_IRQHandler,                     /* 0x000000AC - MCG */
    LPTimer_IRQHandler,                 /* 0x000000B0 - LPTimer */
    LCD_IRQHandler,                     /* 0x000000B4 - LCD */
    PORTA_IRQHandler,                   /* 0x000000B8 - Port A */
    PORTC_PORTD_IRQHandler,             /* 0x000000BC - Port C and D */
};

/*
 * Reset handler - System startup code
 */
void Reset_Handler(void) {
    uint32_t *pSrc, *pDest;
    
    /* Copy initialized data from flash to RAM */
    pSrc = &__etext;
    for (pDest = &__data_start__; pDest < &__data_end__; ) {
        *pDest++ = *pSrc++;
    }
    
    /* Zero-fill uninitialized data (BSS) */
    for (pDest = &__bss_start__; pDest < &__bss_end__; ) {
        *pDest++ = 0;
    }
    
    /* Initialize system clocks */
    SystemInit();
    
    /* Call main application */
    main();
    
    /* Should never return from main */
    while(1) {
        /* Infinite loop */
    }
}

/*
 * Default interrupt handler
 */
void Default_Handler(void) {
    /* Unhandled interrupt - enter infinite loop */
    while(1) {
        /* For debugging: breakpoint here to catch unexpected interrupts */
        __asm("bkpt #0");
    }
}

/*
 * System initialization - Configure basic clocks and peripherals
 */
void SystemInit(void) {
    /* Disable watchdog */
    /* (Watchdog is disabled by default on reset) */
    
    /* Configure system clocks for 48MHz operation */
    /* MCG (Multipurpose Clock Generator) setup */
    
    /* Enable clock to all port modules */
    /* This is done in the main application GPIO_Init() */
    
    /* Additional system setup can be added here */
}

/* 
 * Provide weak definitions for common C library functions 
 */
void __attribute__((weak)) _init(void) {
    /* C library initialization */
}

void __attribute__((weak)) _fini(void) {
    /* C library finalization */
}