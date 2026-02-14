/**
 * @file S32K312_Bootloader_Config.c
 * @brief S32K312 Hardware Configuration for Bootloader
 * @version 1.0
 * @date 2026-02-04
 * 
 * Hardware Configuration:
 * - Boot Pin: PTB0 (Button SW2 on EVB) - Active LOW
 * - Status LEDs: 
 *   - Red LED (PTC29): Bootloader Mode
 *   - Green LED (PTC28): Operation Status  
 *   - Blue LED (PTC30): Application Valid
 * - UART: LPUART0 on PTB16/PTB17 (115200 baud)
 */

#include "S32K312_Bootloader_Config.h"

/* Conditional compilation for different target architectures */
#ifdef __arm__
    /* ARM Cortex-M target - use real S32K312 headers */
    #include "S32K312.h"
#else
    /* x86 simulation target - provide mock definitions */
    #include <stdint.h>
    #include <stdio.h>
    
    /* Mock ARM intrinsics for x86 compilation */
    #define __disable_irq()     do { printf("[SIM] Interrupts disabled\n"); } while(0)
    #define __set_MSP(val)      do { printf("[SIM] MSP set to 0x%08X\n", (unsigned int)(val)); } while(0)
    
    /* Mock S32K312 register structures for compilation */
    typedef struct { volatile uint32_t FIRCCSR; } SCG_Type;
    typedef struct { volatile uint32_t RCCR; volatile uint32_t CSR; } SCG2_Type;
    typedef struct { volatile uint32_t VTOR; } SCB_Type;
    typedef struct { volatile uint32_t CTRL; volatile uint32_t LOAD; volatile uint32_t VAL; } SysTick_Type;
    typedef struct { volatile uint32_t PCCn[128]; } PCC_Type;
    typedef struct { volatile uint32_t PDOR; volatile uint32_t PSOR; volatile uint32_t PCOR; volatile uint32_t PTOR; volatile uint32_t PDIR; volatile uint32_t PDDR; } GPIO_Type;
    typedef struct { volatile uint32_t PCR[32]; } PORT_Type;
    
    /* Mock peripheral base addresses and instances */
    #define SCG_BASE            0x40064000UL
    #define SCB_BASE            0xE000ED00UL
    #define SysTick_BASE        0xE000E010UL
    #define PCC_BASE            0x40065000UL
    #define GPIOC_BASE          0x400F0080UL
    #define PORTC_BASE          0x4004C000UL
    
    #define SCG                 ((SCG_Type*)SCG_BASE)
    #define SCB                 ((SCB_Type*)SCB_BASE)
    #define SysTick             ((SysTick_Type*)SysTick_BASE)
    #define PCC                 ((PCC_Type*)PCC_BASE)
    #define GPIOC               ((GPIO_Type*)GPIOC_BASE)
    #define PORTC               ((PORT_Type*)PORTC_BASE)
    
    /* Mock register field definitions */
    #define SCG_FIRCCSR_FIRCEN_MASK     0x1U
    #define SCG_FIRCCSR_FIRCVLD_MASK    0x2U
    #define SCG_RCCR_SCS(x)            ((x) << 24)
    #define SCG_RCCR_DIVCORE(x)        ((x) << 16)
    #define SCG_RCCR_DIVBUS(x)         ((x) << 4)
    #define SCG_CSR_SCS_MASK           0x0F000000U
    #define SCG_CSR_SCS(x)             ((x) << 24)
    #define PORT_PCR_MUX(x)            ((x) << 8)
    #define PCC_PORTB_INDEX            43
    #define PCC_PORTC_INDEX            44
    
    /* Mock application addresses for simulation */
    #define APPLICATION_START_ADDR      0x00010000UL
    
    /* Simulation message */
    static void __attribute__((constructor)) sim_init(void) {
        printf("[SIMULATION] Compiling S32K312 code for x86 simulation\n");
    }
#endif

/*==================================================================================================
*                                    CLOCK CONFIGURATION
==================================================================================================*/

/**
 * @brief Initialize system clocks for bootloader
 * @details Configure FIRC at 48MHz for simple reliable operation
 */
void S32K312_Clock_Init(void)
{
    /* Use FIRC (48 MHz) as system clock for bootloader simplicity */
    /* This avoids complex PLL configuration in bootloader */
    
    /* Enable FIRC if not already enabled */
    SCG->FIRCCSR |= SCG_FIRCCSR_FIRCEN_MASK;
    
    /* Wait for FIRC to be valid */
    while((SCG->FIRCCSR & SCG_FIRCCSR_FIRCVLD_MASK) == 0) {
        /* Wait for FIRC to stabilize */
    }
    
    /* Switch system clock to FIRC */
    SCG->RCCR = SCG_RCCR_SCS(3) |     /* Select FIRC as system clock source */
                SCG_RCCR_DIVCORE(1) | /* Core clock = Source/2 = 24MHz */
                SCG_RCCR_DIVBUS(1);   /* Bus clock = Source/2 = 24MHz */
    
    /* Wait for clock switch to complete */
    while((SCG->CSR & SCG_CSR_SCS_MASK) != SCG_CSR_SCS(3)) {
        /* Wait for clock source switch */
    }
}

/*==================================================================================================
*                                    GPIO CONFIGURATION
==================================================================================================*/

/**
 * @brief Initialize GPIO for bootloader
 */
void S32K312_Bootloader_Init(void)
{
    /* Enable PORTB and PORTC clocks for GPIO */
    PCC->PCCn[PCC_PORTB_INDEX] = PCC_PCCn_CGC_MASK;
    PCC->PCCn[PCC_PORTC_INDEX] = PCC_PCCn_CGC_MASK;
    
    /* Configure Boot Pin - PTB0 (SW2 button) as input with pull-up */
    PORTB->PCR[0] = PORT_PCR_MUX(1) |    /* ALT1 = GPIO */
                    PORT_PCR_PE_MASK |    /* Pull enable */
                    PORT_PCR_PS_MASK;     /* Pull up */
    PTB->PDDR &= ~(1U << 0);             /* Configure as input */
    
    /* Configure LED pins as GPIO outputs */
    /* Red LED - PTC29 */
    PORTC->PCR[29] = PORT_PCR_MUX(1);    /* ALT1 = GPIO */
    PTC->PDDR |= (1U << 29);             /* Configure as output */
    PTC->PSOR = (1U << 29);              /* Turn off LED (active low) */
    
    /* Green LED - PTC28 */
    PORTC->PCR[28] = PORT_PCR_MUX(1);    /* ALT1 = GPIO */
    PTC->PDDR |= (1U << 28);             /* Configure as output */
    PTC->PSOR = (1U << 28);              /* Turn off LED (active low) */
    
    /* Blue LED - PTC30 */
    PORTC->PCR[30] = PORT_PCR_MUX(1);    /* ALT1 = GPIO */
    PTC->PDDR |= (1U << 30);             /* Configure as output */
    PTC->PSOR = (1U << 30);              /* Turn off LED (active low) */
}

/**
 * @brief Check boot pin state
 * @return TRUE if boot pin is active (button pressed), FALSE otherwise
 */
boolean S32K312_CheckBootPin(void)
{
    /* Boot pin (PTB0/SW2) is active low */
    if((PTB->PDIR & (1U << 0)) == 0) {
        /* Add debouncing delay */
        for(volatile uint32 i = 0; i < 100000; i++) {
            /* Debounce delay */
        }
        
        /* Check again after debounce */
        if((PTB->PDIR & (1U << 0)) == 0) {
            return TRUE;  /* Boot pin is active (pressed) */
        }
    }
    
    return FALSE;  /* Boot pin is inactive */
}

/**
 * @brief Control status LEDs
 * @param red Red LED state (TRUE = on, FALSE = off)
 * @param green Green LED state (TRUE = on, FALSE = off)  
 * @param blue Blue LED state (TRUE = on, FALSE = off)
 */
void S32K312_SetLED(boolean red, boolean green, boolean blue)
{
    /* LEDs are active low on S32K312 EVB */
    
    if(red) {
        PTC->PCOR = (1U << 29);  /* Turn on red LED */
    } else {
        PTC->PSOR = (1U << 29);  /* Turn off red LED */
    }
    
    if(green) {
        PTC->PCOR = (1U << 28);  /* Turn on green LED */
    } else {
        PTC->PSOR = (1U << 28);  /* Turn off green LED */
    }
    
    if(blue) {
        PTC->PCOR = (1U << 30);  /* Turn on blue LED */
    } else {
        PTC->PSOR = (1U << 30);  /* Turn off blue LED */
    }
}

/*==================================================================================================
*                                    APPLICATION JUMP
==================================================================================================*/

/**
 * @brief Jump to application if valid
 * @details Checks application validity and jumps to it
 */
void Bootloader_JumpToApplication(void)
{
    uint32 *pApplicationVector;
    uint32 applicationStackPointer;
    uint32 applicationResetHandler;
    
    /* Application start address */
    pApplicationVector = (uint32 *)APPLICATION_START_ADDR;
    
    /* Read application's initial stack pointer */
    applicationStackPointer = pApplicationVector[0];
    
    /* Read application's reset handler */
    applicationResetHandler = pApplicationVector[1];
    
    /* Basic validation checks */
    if((applicationStackPointer & 0x3) != 0) {
        /* Stack pointer not aligned - invalid application */
        return;
    }
    
    if(applicationStackPointer < 0x20000000 || applicationStackPointer > 0x20010000) {
        /* Stack pointer not in valid RAM range - invalid application */
        return;
    }
    
    if(applicationResetHandler < APPLICATION_START_ADDR || 
       applicationResetHandler > (APPLICATION_START_ADDR + APPLICATION_SIZE)) {
        /* Reset handler not in valid application range */
        return;
    }
    
    if((applicationResetHandler & 0x1) == 0) {
        /* Thumb bit not set - invalid ARM Cortex-M code */
        return;
    }
    
    /* Application appears valid - prepare for jump */
    
    /* Disable all interrupts */
    __disable_irq();
    
#ifdef __arm__
    /* ARM-specific cleanup */
#else
    printf("[SIM] Preparing to jump to application at 0x%08X\n", (unsigned int)APPLICATION_START_ADDR);
#endif
    
    /* Reset systick */
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL = 0;
    
    /* Disable all peripheral clocks to clean state */
    PCC->PCCn[PCC_PORTB_INDEX] = 0;
    PCC->PCCn[PCC_PORTC_INDEX] = 0;
    
    /* Set vector table to application */
    SCB->VTOR = APPLICATION_START_ADDR;
    
    /* Set stack pointer to application's stack pointer */
    __set_MSP(applicationStackPointer);
    
#ifdef __arm__
    /* Jump to application reset handler */
    ((void(*)(void))applicationResetHandler)();
#else
    /* Simulation: Just print what would happen */
    printf("[SIM] Would jump to application reset handler at 0x%08X\n", (unsigned int)applicationResetHandler);
    printf("[SIM] Bootloader jump simulation complete\n");
    return;  /* Exit gracefully in simulation */
#endif
    
    /* Should never reach here */
}

/*==================================================================================================
*                                    STARTUP CODE
==================================================================================================*/

/* Vector table for bootloader */
extern uint32 _estack;

/* Bootloader exception handlers */
void Reset_Handler(void);
void Default_Handler(void);

/* Vector table placed in flash at 0x00000000 */
__attribute__((section(".isr_vector")))
const uint32 bootloader_vector_table[48] = {
    (uint32)&_estack,                    /* Initial stack pointer */
    (uint32)&Reset_Handler,              /* Reset handler */
    (uint32)&Default_Handler,            /* NMI handler */
    (uint32)&Default_Handler,            /* Hard fault handler */
    (uint32)&Default_Handler,            /* Memory management fault */
    (uint32)&Default_Handler,            /* Bus fault handler */
    (uint32)&Default_Handler,            /* Usage fault handler */
    0,                                   /* Reserved */
    0,                                   /* Reserved */
    0,                                   /* Reserved */
    0,                                   /* Reserved */
    (uint32)&Default_Handler,            /* SVCall handler */
    (uint32)&Default_Handler,            /* Debug monitor handler */
    0,                                   /* Reserved */
    (uint32)&Default_Handler,            /* PendSV handler */
    (uint32)&Default_Handler,            /* SysTick handler */
    
    /* External interrupts (16-47) - all use default handler in bootloader */
    (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler,
    (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler,
    (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler,
    (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler,
    (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler,
    (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler,
    (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler,
    (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler, (uint32)&Default_Handler
};

/**
 * @brief Reset handler for bootloader
 */
void Reset_Handler(void)
{
    /* Initialize RAM */
    extern uint32 _sdata, _edata, _sbss, _ebss, _sidata;
    uint32 *src, *dst;
    
    /* Copy initialized data from flash to RAM */
    src = &_sidata;
    dst = &_sdata;
    while(dst < &_edata) {
        *dst++ = *src++;
    }
    
    /* Clear uninitialized data (BSS) */
    dst = &_sbss;
    while(dst < &_ebss) {
        *dst++ = 0;
    }
    
    /* Call main function */
    main();
    
    /* Should never reach here */
    while(1);
}