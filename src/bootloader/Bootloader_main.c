/**
 * @file Bootloader_main.c
 * @brief S32K312 UART Bootloader Main Entry Point
 * @details Checks boot condition and starts UART bootloader or jumps to application
 */

#include "S32K312_Bootloader_Config.h"
#include "S32K312_Uart.h"
#include "Bootloader_Protocol.h"
#include "Std_Types.h"

/*==================================================================================================
*                                    MAIN FUNCTION
==================================================================================================*/

/**
 * @brief Bootloader main entry point
 * @details This function is called after reset. It:
 *          1. Checks boot pin state
 *          2. If boot pin is active -> Enter bootloader mode (UART)
 *          3. If boot pin is inactive -> Jump to application (if valid)
 */
int main(void)
{
    boolean bootPinActive;
    
    /* Initialize clock system */
    S32K312_Clock_Init();
    
    /* Initialize hardware (GPIO, LED) */
    S32K312_Bootloader_Init();
    
    /* Check boot pin state */
    bootPinActive = S32K312_CheckBootPin();
    
    if(bootPinActive == TRUE) {
        /* Boot pin is active (LOW) - Enter bootloader mode */
        
        /* Turn on RED LED to indicate bootloader mode */
        S32K312_SetLED(TRUE, FALSE, FALSE);
        
        /* Initialize protocol handler */
        Bootloader_Protocol_Init();
        
        /* Process bootloader commands (infinite loop) */
        /* This function returns only on fatal error */
        Bootloader_Protocol_ProcessCommands();
        
        /* If we get here, something went wrong */
        /* Flash RED LED rapidly to indicate error */
        while(1) {
            S32K312_SetLED(TRUE, FALSE, FALSE);
            for(volatile uint32 i = 0; i < 1000000; i++);
            S32K312_SetLED(FALSE, FALSE, FALSE);
            for(volatile uint32 i = 0; i < 1000000; i++);
        }
    }
    else {
        /* Boot pin is inactive (HIGH/Floating) - Try to jump to application */
        
        /* Blink BLUE LED briefly to show bootloader is running */
        S32K312_SetLED(FALSE, FALSE, TRUE);
        for(volatile uint32 i = 0; i < 500000; i++);
        S32K312_SetLED(FALSE, FALSE, FALSE);
        
        /* Attempt to jump to application */
        Bootloader_JumpToApplication();
        
        /* If we get here, application is invalid */
        /* Flash YELLOW LED (Red + Green) to indicate invalid application */
        while(1) {
            S32K312_SetLED(TRUE, TRUE, FALSE);  /* Yellow = Invalid App */
            for(volatile uint32 i = 0; i < 1000000; i++);
            S32K312_SetLED(FALSE, FALSE, FALSE);
            for(volatile uint32 i = 0; i < 1000000; i++);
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
 * @details Called for unhandled exceptions in bootloader
 */
void Default_Handler(void)
{
    /* Flash all LEDs rapidly to indicate fault */
    while(1) {
        S32K312_SetLED(TRUE, TRUE, TRUE);
        for(volatile uint32 i = 0; i < 500000; i++);
        S32K312_SetLED(FALSE, FALSE, FALSE);
        for(volatile uint32 i = 0; i < 500000; i++);
    }
}

/* Weak aliases for exception handlers */
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/*==================================================================================================
*                                    VECTOR TABLE
==================================================================================================*/

/* External symbols from linker script */
extern uint32 _estack;

/* Vector table for bootloader */
__attribute__((section(".isr_vector")))
const void* VectorTable[] = {
    /* ARM Cortex-M7 System Exceptions */
    (void*)&_estack,              /* Initial Stack Pointer */
    (void*)main,                  /* Reset Handler */
    (void*)NMI_Handler,           /* NMI Handler */
    (void*)HardFault_Handler,     /* Hard Fault Handler */
    (void*)MemManage_Handler,     /* MPU Fault Handler */
    (void*)BusFault_Handler,      /* Bus Fault Handler */
    (void*)UsageFault_Handler,    /* Usage Fault Handler */
    0,                            /* Reserved */
    0,                            /* Reserved */
    0,                            /* Reserved */
    0,                            /* Reserved */
    (void*)SVC_Handler,           /* SVCall Handler */
    (void*)DebugMon_Handler,      /* Debug Monitor Handler */
    0,                            /* Reserved */
    (void*)PendSV_Handler,        /* PendSV Handler */
    (void*)SysTick_Handler,       /* SysTick Handler */
    
    /* External Interrupts (S32K312) */
    /* NOTE: Bootloader typically doesn't use interrupts */
    /* These are set to Default_Handler for safety */
    (void*)Default_Handler,       /* DMA0 */
    (void*)Default_Handler,       /* DMA1 */
    (void*)Default_Handler,       /* DMA2 */
    /* ... Add more interrupt vectors as needed ... */
};
