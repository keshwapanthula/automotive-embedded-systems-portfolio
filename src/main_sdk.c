/**
 * @file main.c
 * @brief S32K312 EVB Ultra-Simple LED Test - Using SDK Registers
 * @version 1.0
 * @date 2026-01-28
 * 
 * ULTRA SIMPLE VERSION - USING EXISTING SDK DEFINITIONS
 * - Uses built-in S32K312 register definitions
 * - Minimal clock setup
 * - Safe register access
 */

/* S32K312 SDK includes */
#include "S32K312.h"
#include <stdint.h>

/*==================================================================================================
*                                       BASIC DEFINITIONS
==================================================================================================*/

/* Boolean constants */
#define TRUE    1U
#define FALSE   0U

/* S32K312 EVB LED definitions */
#define LED0_PIN    29U  /* PTC29 */
#define LED1_PIN    30U  /* PTC30 */

/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

static volatile uint32_t delay_counter = 0;
static volatile uint32_t blink_counter = 0;

/*==================================================================================================
*                                       SIMPLE TIMING
==================================================================================================*/

/**
 * @brief Simple delay function
 */
void Simple_Delay(uint32_t delay_value) {
    for (volatile uint32_t i = 0; i < delay_value; i++) {
        delay_counter++;
    }
}

/*==================================================================================================
*                                       GPIO USING SDK REGISTERS
==================================================================================================*/

/**
 * @brief Initialize GPIO using SDK register definitions
 */
void GPIO_Init_SDK(void) {
    /* Enable PORTC clock using SDK register */
    PCC->PCCn[PCC_PORTC_INDEX] = PCC_PCCn_CGC_MASK;
    
    /* Wait for clock to stabilize */
    Simple_Delay(1000);
    
    /* Configure LED0 (PTC29) */
    PORTC->PCR[LED0_PIN] = PORT_PCR_MUX(1);  /* GPIO function */
    PTC->PDDR |= (1U << LED0_PIN);           /* Output direction */
    PTC->PCOR = (1U << LED0_PIN);            /* Initially OFF */
    
    /* Configure LED1 (PTC30) */
    PORTC->PCR[LED1_PIN] = PORT_PCR_MUX(1);  /* GPIO function */
    PTC->PDDR |= (1U << LED1_PIN);           /* Output direction */
    PTC->PCOR = (1U << LED1_PIN);            /* Initially OFF */
}

/**
 * @brief Set LED state using SDK registers
 */
void GPIO_SetLED_SDK(uint8_t led_num, uint8_t state) {
    if (led_num == 0) {
        if (state) {
            PTC->PSOR = (1U << LED0_PIN);  /* LED0 ON */
        } else {
            PTC->PCOR = (1U << LED0_PIN);  /* LED0 OFF */
        }
    } else if (led_num == 1) {
        if (state) {
            PTC->PSOR = (1U << LED1_PIN);  /* LED1 ON */
        } else {
            PTC->PCOR = (1U << LED1_PIN);  /* LED1 OFF */
        }
    }
}

/*==================================================================================================
*                                       APPLICATION LOGIC
==================================================================================================*/

/**
 * @brief Simple blink application
 */
void App_Blink(void) {
    blink_counter++;
    
    /* Toggle LED1 every 50 iterations */
    if ((blink_counter % 50) == 0) {
        /* Use toggle register for efficiency */
        PTC->PTOR = (1U << LED1_PIN);
    }
    
    /* Reset counter */
    if (blink_counter >= 5000) {
        blink_counter = 0;
    }
}

/*==================================================================================================
*                                       SYSTEM INITIALIZATION
==================================================================================================*/

/**
 * @brief Basic system initialization
 */
void System_Init(void) {
    /* Initialize GPIO */
    GPIO_Init_SDK();
    
    /* Turn on LED0 to show system is ready */
    GPIO_SetLED_SDK(0, TRUE);
    
    /* Small initialization delay */
    Simple_Delay(5000);
}

/*==================================================================================================
*                                       MAIN FUNCTION
==================================================================================================*/

/**
 * @brief Main entry point
 */
int main(void) {
    /* Initialize system */
    System_Init();
    
    /* Main application loop */
    while (1) {
        /* Run blink application */
        App_Blink();
        
        /* Short delay */
        Simple_Delay(1000);
    }
    
    return 0;
}

/*
 * Expected Behavior:
 * - LED0: Turns ON after initialization (system ready)
 * - LED1: Blinks continuously (application running)
 * - No BusFaults or crashes
 * 
 * This version uses:
 * - S32K312 SDK register definitions
 * - Proper clock enable sequence
 * - Safe register access patterns
 * - Simple but effective LED control
 */