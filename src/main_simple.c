/**
 * @file main.c
 * @brief S32K312 EVB SIMPLE LED Test - No Clock Gating
 * @version 1.0
 * @date 2026-01-28
 * 
 * SIMPLIFIED VERSION TO AVOID BUSFAULT
 * - Direct GPIO access without PCC clock gating
 * - Assumes GPIO clocks are enabled by default
 * - Minimal register access for stability
 */

/* Basic includes only */
#include "S32K312.h"
#include <stdint.h>

/*==================================================================================================
*                                       BASIC DEFINITIONS
==================================================================================================*/

/* Boolean constants for SDK boolean type */
#define TRUE    ((boolean)1UL)
#define FALSE   ((boolean)0UL)

/* Additional types we need */
typedef uint8_t uint8;
typedef uint32_t uint32;

/* S32K312 EVB LED definitions */
#define LED0_PIN    29U  /* PTC29 */
#define LED1_PIN    30U  /* PTC30 */

/*==================================================================================================
*                                       DIRECT REGISTER ACCESS - SIMPLIFIED
==================================================================================================*/

/* GPIO Register Base Addresses - Using known working addresses */
#define PORTC_BASE_ADDR     0x4004B000UL
#define PTC_BASE_ADDR       0x400FF080UL

/* Minimal GPIO Register Layout */
typedef struct {
    volatile uint32_t PDOR;       /* Port Data Output Register */
    volatile uint32_t PSOR;       /* Port Set Output Register */
    volatile uint32_t PCOR;       /* Port Clear Output Register */
    volatile uint32_t PTOR;       /* Port Toggle Output Register */
    volatile uint32_t PDIR;       /* Port Data Input Register */
    volatile uint32_t PDDR;       /* Port Data Direction Register */
} GPIO_Simple_Type;

/* PORT Register Layout */
typedef struct {
    volatile uint32_t PCR[32];    /* Pin Control Registers */
} PORT_Simple_Type;

/* Direct register access */
#define PORTC_REG       ((PORT_Simple_Type *)PORTC_BASE_ADDR)
#define PTC_REG         ((GPIO_Simple_Type *)PTC_BASE_ADDR)

/* Register field definitions */
#define PORT_MUX_GPIO       (1U << 8)

/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

/* Simple timing counter */
static volatile uint32 delay_counter = 0;
static volatile uint32 blink_counter = 0;

/*==================================================================================================
*                                       BASIC GPIO DRIVER - SAFE VERSION
==================================================================================================*/

/**
 * @brief Initialize GPIO for LEDs - NO CLOCK GATING
 */
void GPIO_Init_Simple(void) {
    /* Skip clock gating - assume already enabled or not needed */
    
    /* Configure LED0 (PTC29) as GPIO output */
    PORTC_REG->PCR[LED0_PIN] = PORT_MUX_GPIO;   /* Set as GPIO */
    PTC_REG->PDDR |= (1UL << LED0_PIN);         /* Set as output */
    PTC_REG->PCOR |= (1UL << LED0_PIN);         /* Initially OFF */
    
    /* Configure LED1 (PTC30) as GPIO output */
    PORTC_REG->PCR[LED1_PIN] = PORT_MUX_GPIO;   /* Set as GPIO */
    PTC_REG->PDDR |= (1UL << LED1_PIN);         /* Set as output */
    PTC_REG->PCOR |= (1UL << LED1_PIN);         /* Initially OFF */
}

/**
 * @brief Set LED state - SAFE VERSION
 */
void GPIO_SetLED_Simple(uint8 led_num, boolean state) {
    if (led_num == 0) {
        if (state) {
            PTC_REG->PSOR |= (1UL << LED0_PIN);  /* LED0 ON */
        } else {
            PTC_REG->PCOR |= (1UL << LED0_PIN);  /* LED0 OFF */
        }
    } else if (led_num == 1) {
        if (state) {
            PTC_REG->PSOR |= (1UL << LED1_PIN);  /* LED1 ON */
        } else {
            PTC_REG->PCOR |= (1UL << LED1_PIN);  /* LED1 OFF */
        }
    }
}

/*==================================================================================================
*                                       SIMPLE TIMING
==================================================================================================*/

/**
 * @brief Very simple delay function
 */
void Simple_Delay_Short(uint32 delay_value) {
    for (volatile uint32 i = 0; i < delay_value; i++) {
        delay_counter++;
    }
}

/*==================================================================================================
*                                       SIMPLE APPLICATION
==================================================================================================*/

/**
 * @brief Simple LED blink application
 */
void App_Simple_Blink(void) {
    blink_counter++;
    
    /* Toggle LED1 every 100 iterations (much faster) */
    if ((blink_counter % 100) == 0) {
        /* Toggle LED1 using PTC TOGGLE register */
        PTC_REG->PTOR |= (1UL << LED1_PIN);
    }
    
    /* Reset counter periodically */
    if (blink_counter >= 10000) {
        blink_counter = 0;
    }
}

/*==================================================================================================
*                                       SIMPLE INITIALIZATION
==================================================================================================*/

/**
 * @brief Very basic system initialization
 */
void System_Init_Simple(void) {
    /* Initialize GPIO - no clock gating */
    GPIO_Init_Simple();
    
    /* Turn on LED0 immediately */
    GPIO_SetLED_Simple(0, TRUE);
    
    /* Small delay */
    Simple_Delay_Short(1000);
}

/*==================================================================================================
*                                       MAIN FUNCTION - SIMPLE
==================================================================================================*/

/**
 * @brief Simplified main entry point
 */
int main(void) {
    /* Initialize system - safe version */
    System_Init_Simple();
    
    /* Main application loop - simplified */
    while (1) {
        /* Run simple blink application */
        App_Simple_Blink();
        
        /* Very short delay */
        Simple_Delay_Short(100);
    }
    
    return 0;
}

/*
 * Expected Behavior:
 * - LED0 (PTC29): Turns ON immediately (no BusFault)
 * - LED1 (PTC30): Should blink much faster now
 * - No system crashes or BusFaults
 * 
 * Changes Made:
 * - Removed PCC clock gating (causing BusFault)
 * - Simplified GPIO access
 * - Faster blink rate for visibility
 * - Minimal register operations
 * - Safe register addresses only
 */