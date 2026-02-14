/**
 * @file Simple_Bootloader_main.c
 * @brief Minimal S32K312 Bootloader for Testing
 * @version 1.0
 * @date 2026-02-04
 * 
 * Simplified bootloader that demonstrates:
 * - Boot pin checking (SW2 button)
 * - LED status indication
 * - Application jump functionality
 */

#include "S32K312.h"
#include "Std_Types.h"

/*==================================================================================================
*                                    CONFIGURATION CONSTANTS
==================================================================================================*/

/* Memory layout */
#define APPLICATION_START_ADDR      (0x00010000UL)
#define APPLICATION_SIZE            (448U * 1024U)

/* Boot pin: PTB0 (SW2 button on EVB) */
#define BOOT_PIN_PORT              PTB
#define BOOT_PIN_BIT               (0U)

/* LEDs on S32K312 EVB */
#define LED_RED_PORT               PTC
#define LED_RED_PIN                (29U)
#define LED_GREEN_PORT             PTC  
#define LED_GREEN_PIN              (28U)
#define LED_BLUE_PORT              PTC
#define LED_BLUE_PIN               (30U)

/*==================================================================================================
*                                    HARDWARE FUNCTIONS
==================================================================================================*/

/**
 * @brief Initialize system clocks (simplified)
 */
static void Simple_Clock_Init(void)
{
    /* Use FIRC (48 MHz) as system clock for simplicity */
    SCG->FIRCCSR |= SCG_FIRCCSR_FIRCEN_MASK;
    
    /* Wait for FIRC to be valid */
    while((SCG->FIRCCSR & SCG_FIRCCSR_FIRCVLD_MASK) == 0) {
        /* Wait for stabilization */
    }
    
    /* Switch system clock to FIRC */
    SCG->RCCR = SCG_RCCR_SCS(3) |     /* Select FIRC */
                SCG_RCCR_DIVCORE(1) | /* Core = 24MHz */
                SCG_RCCR_DIVBUS(1);   /* Bus = 24MHz */
    
    /* Wait for clock switch */
    while((SCG->CSR & SCG_CSR_SCS_MASK) != SCG_CSR_SCS(3)) {
        /* Wait */
    }
}

/**
 * @brief Initialize GPIO for bootloader
 */
static void Simple_GPIO_Init(void)
{
    /* Enable PORTB and PORTC clocks */
    PCC->PCCn[PCC_PORTB_INDEX] = PCC_PCCn_CGC_MASK;
    PCC->PCCn[PCC_PORTC_INDEX] = PCC_PCCn_CGC_MASK;
    
    /* Configure Boot Pin (PTB0) as input with pull-up */
    PORTB->PCR[0] = PORT_PCR_MUX(1) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
    PTB->PDDR &= ~(1U << 0);
    
    /* Configure LED pins as outputs */
    PORTC->PCR[LED_RED_PIN] = PORT_PCR_MUX(1);
    PORTC->PCR[LED_GREEN_PIN] = PORT_PCR_MUX(1);
    PORTC->PCR[LED_BLUE_PIN] = PORT_PCR_MUX(1);
    
    PTC->PDDR |= (1U << LED_RED_PIN) | (1U << LED_GREEN_PIN) | (1U << LED_BLUE_PIN);
    
    /* Turn off all LEDs initially (LEDs are active low) */
    PTC->PSOR = (1U << LED_RED_PIN) | (1U << LED_GREEN_PIN) | (1U << LED_BLUE_PIN);
}

/**
 * @brief Check if boot pin is pressed
 * @return TRUE if SW2 is pressed (force bootloader mode)
 */
static boolean Simple_CheckBootPin(void)
{
    /* Button is active low */
    if((PTB->PDIR & (1U << BOOT_PIN_BIT)) == 0) {
        /* Debounce delay */
        for(volatile uint32 i = 0; i < 100000; i++);
        
        /* Check again */
        if((PTB->PDIR & (1U << BOOT_PIN_BIT)) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @brief Control LEDs
 * @param red Red LED state
 * @param green Green LED state  
 * @param blue Blue LED state
 */
static void Simple_SetLED(boolean red, boolean green, boolean blue)
{
    /* LEDs are active low */
    if(red) {
        PTC->PCOR = (1U << LED_RED_PIN);
    } else {
        PTC->PSOR = (1U << LED_RED_PIN);
    }
    
    if(green) {
        PTC->PCOR = (1U << LED_GREEN_PIN);
    } else {
        PTC->PSOR = (1U << LED_GREEN_PIN);
    }
    
    if(blue) {
        PTC->PCOR = (1U << LED_BLUE_PIN);
    } else {
        PTC->PSOR = (1U << LED_BLUE_PIN);
    }
}

/**
 * @brief Simple delay function
 * @param count Delay count
 */
static void Simple_Delay(uint32 count)
{
    for(volatile uint32 i = 0; i < count; i++) {
        /* Delay loop */
    }
}

/**
 * @brief Check if application is valid
 * @return TRUE if application appears valid
 */
static boolean Simple_IsApplicationValid(void)
{
    uint32 *pApp = (uint32 *)APPLICATION_START_ADDR;
    uint32 stackPointer = pApp[0];
    uint32 resetHandler = pApp[1];
    
    /* Basic validation checks */
    if((stackPointer & 0x3) != 0) return FALSE;           /* Stack not aligned */
    if(stackPointer < 0x20000000) return FALSE;           /* Stack not in RAM */
    if(stackPointer > 0x20010000) return FALSE;           /* Stack beyond RAM */
    if(resetHandler < APPLICATION_START_ADDR) return FALSE;/* Reset handler not in app */
    if((resetHandler & 0x1) == 0) return FALSE;           /* Thumb bit not set */
    
    return TRUE;
}

/**
 * @brief Jump to application
 */
static void Simple_JumpToApplication(void)
{
    uint32 *pApp = (uint32 *)APPLICATION_START_ADDR;
    uint32 stackPointer = pApp[0];
    uint32 resetHandler = pApp[1];
    
    /* Disable interrupts */
    __disable_irq();
    
    /* Reset SysTick */
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL = 0;
    
    /* Set vector table to application */
    SCB->VTOR = APPLICATION_START_ADDR;
    
    /* Set stack pointer */
    __set_MSP(stackPointer);
    
    /* Jump to application */
    ((void(*)(void))resetHandler)();
}

/*==================================================================================================
*                                    BOOTLOADER MAIN LOGIC
==================================================================================================*/

/**
 * @brief Bootloader main function
 */
int main(void)
{
    /* Initialize hardware */
    Simple_Clock_Init();
    Simple_GPIO_Init();
    
    /* Check boot pin state */
    boolean forceBootloader = Simple_CheckBootPin();
    
    if(forceBootloader) {
        /* SW2 pressed - Enter bootloader mode */
        
        /* Turn on RED LED to indicate bootloader mode */
        Simple_SetLED(TRUE, FALSE, FALSE);
        
        /* Bootloader mode: Flash RED LED in pattern */
        while(1) {
            /* Slow flash indicates bootloader mode */
            Simple_SetLED(TRUE, FALSE, FALSE);   /* Red ON */
            Simple_Delay(2000000);               /* Long delay */
            Simple_SetLED(FALSE, FALSE, FALSE);  /* All OFF */
            Simple_Delay(500000);                /* Short delay */
        }
    } else {
        /* SW2 not pressed - Try to jump to application */
        
        /* Blink BLUE LED to show bootloader is checking application */
        Simple_SetLED(FALSE, FALSE, TRUE);
        Simple_Delay(500000);
        Simple_SetLED(FALSE, FALSE, FALSE);
        Simple_Delay(100000);
        
        /* Check if application is valid */
        if(Simple_IsApplicationValid()) {
            /* Application is valid - GREEN LED then jump */
            Simple_SetLED(FALSE, TRUE, FALSE);   /* GREEN ON */
            Simple_Delay(1000000);
            
            /* Jump to application */
            Simple_JumpToApplication();
            
            /* Should never reach here */
        }
        
        /* Application invalid - Flash YELLOW (Red + Green) */
        while(1) {
            Simple_SetLED(TRUE, TRUE, FALSE);    /* YELLOW = Invalid App */
            Simple_Delay(1000000);
            Simple_SetLED(FALSE, FALSE, FALSE);
            Simple_Delay(1000000);
        }
    }
    
    /* Should never reach here */
    return 0;
}

/*==================================================================================================
*                                    EXCEPTION HANDLERS
==================================================================================================*/

/**
 * @brief Default exception handler
 */
void Default_Handler(void)
{
    /* Flash all LEDs rapidly to indicate fault */
    while(1) {
        Simple_SetLED(TRUE, TRUE, TRUE);       /* All ON */
        Simple_Delay(200000);
        Simple_SetLED(FALSE, FALSE, FALSE);    /* All OFF */
        Simple_Delay(200000);
    }
}

/*==================================================================================================
*                                    STARTUP CODE
==================================================================================================*/

/* External symbols from linker */
extern uint32 _estack;
extern uint32 _sdata, _edata, _sidata;
extern uint32 _sbss, _ebss;

/* Vector table */
__attribute__((section(".isr_vector")))
const uint32 simple_vector_table[48] = {
    (uint32)&_estack,                    /* 0: Initial stack pointer */
    (uint32)&main,                       /* 1: Reset handler */
    (uint32)&Default_Handler,            /* 2: NMI handler */
    (uint32)&Default_Handler,            /* 3: Hard fault handler */
    (uint32)&Default_Handler,            /* 4: Memory management fault */
    (uint32)&Default_Handler,            /* 5: Bus fault handler */
    (uint32)&Default_Handler,            /* 6: Usage fault handler */
    0, 0, 0, 0,                         /* 7-10: Reserved */
    (uint32)&Default_Handler,            /* 11: SVCall handler */
    (uint32)&Default_Handler,            /* 12: Debug monitor handler */
    0,                                   /* 13: Reserved */
    (uint32)&Default_Handler,            /* 14: PendSV handler */
    (uint32)&Default_Handler,            /* 15: SysTick handler */
    
    /* External interrupts (16-47) - all use default handler */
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
 * @brief Reset handler - called after system reset
 */
void Reset_Handler(void)
{
    /* Copy initialized data from flash to RAM */
    uint32 *src = &_sidata;
    uint32 *dst = &_sdata;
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
    
    /* Should never return */
    while(1);
}