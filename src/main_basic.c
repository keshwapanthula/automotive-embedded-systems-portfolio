/**
 * @file main.c
 * @brief S32K312 EVB Simple BSW Demo - S32DS Basic Project Compatible
 * @version 1.0
 * @date 2026-01-28
 * 
 * MINIMAL WORKING VERSION FOR S32DS
 * - No external headers beyond basic S32K312.h
 * - Direct register access for maximum compatibility
 * - LED demonstration only
 * - OpenSDA debugging ready
 */

/* Basic includes only */
#include "S32K312.h"
#include <stdint.h>

/*==================================================================================================
*                                       BASIC DEFINITIONS
==================================================================================================*/

/* Use SDK's boolean type (avoid conflicts) */
/* boolean already defined in typedefs.h as unsigned long */

/* Boolean constants for SDK boolean type */
#define TRUE    ((boolean)1UL)
#define FALSE   ((boolean)0UL)

/* Additional types we need */
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint8_t Std_ReturnType;

#define E_OK    ((Std_ReturnType)0U)
#define E_NOT_OK ((Std_ReturnType)1U)

/* S32K312 EVB LED definitions */
#define LED0_PIN    29U  /* PTC29 */
#define LED1_PIN    30U  /* PTC30 */

/*==================================================================================================
*                                       DIRECT REGISTER ACCESS
==================================================================================================*/

/* S32K312 Register Base Addresses (from reference manual) */
#define PCC_BASE_ADDR       0x40065000UL
#define PORTC_BASE_ADDR     0x4004B000UL
#define PTC_BASE_ADDR       0x400FF080UL

/* PCC Register Layout */
typedef struct {
    volatile uint32_t PCCn[256];  /* Peripheral Clock Control */
} PCC_Type;

/* PORT Register Layout */
typedef struct {
    volatile uint32_t PCR[32];    /* Pin Control Registers */
} PORT_Type;

/* GPIO Register Layout */
typedef struct {
    volatile uint32_t PDOR;       /* Port Data Output Register */
    volatile uint32_t PSOR;       /* Port Set Output Register */
    volatile uint32_t PCOR;       /* Port Clear Output Register */
    volatile uint32_t PTOR;       /* Port Toggle Output Register */
    volatile uint32_t PDIR;       /* Port Data Input Register */
    volatile uint32_t PDDR;       /* Port Data Direction Register */
    volatile uint32_t PIDR;       /* Port Input Disable Register */
} GPIO_Type;

/* Direct register access */
#define PCC_REG         ((PCC_Type *)PCC_BASE_ADDR)
#define PORTC_REG       ((PORT_Type *)PORTC_BASE_ADDR)
#define PTC_REG         ((GPIO_Type *)PTC_BASE_ADDR)

/* Register field definitions */
#define PCC_PORTC_INDEX     44U
#define PCC_CGC_MASK        (1U << 30)
#define PORT_MUX_GPIO       (1U << 8)

/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

/* Simple timing counter */
static volatile uint32 delay_counter = 0;

/*==================================================================================================
*                                       BASIC GPIO DRIVER
==================================================================================================*/

/**
 * @brief Initialize GPIO for LEDs - Basic Implementation
 */
void GPIO_Init(void) {
    /* Enable PORTC clock */
    PCC_REG->PCCn[PCC_PORTC_INDEX] |= PCC_CGC_MASK;
    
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
 * @brief Set LED state
 */
void GPIO_SetLED(uint8 led_num, boolean state) {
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
 * @brief Simple delay function
 */
void Simple_Delay(uint32 delay_value) {
    for (volatile uint32 i = 0; i < delay_value; i++) {
        /* Simple delay loop */
        delay_counter++;
    }
}

/*==================================================================================================
*                                       BSW SERVICES (SIMPLIFIED)
==================================================================================================*/

/**
 * @brief Simplified Diagnostic Event Manager
 */
typedef enum {
    DEM_EVENT_PASSED = 0U,
    DEM_EVENT_FAILED = 1U
} DEM_EventStatus;

typedef struct {
    uint16 EventId;
    DEM_EventStatus Status;
    uint32 Counter;
} DEM_Event;

#define DEM_MAX_EVENTS 8U
static DEM_Event DEM_Events[DEM_MAX_EVENTS];
static uint8 DEM_Count = 0;

void DEM_SetEvent(uint16 EventId, DEM_EventStatus Status) {
    if (DEM_Count < DEM_MAX_EVENTS) {
        DEM_Events[DEM_Count].EventId = EventId;
        DEM_Events[DEM_Count].Status = Status;
        DEM_Events[DEM_Count].Counter = delay_counter;
        DEM_Count++;
        
        /* Visual feedback */
        if (Status == DEM_EVENT_FAILED) {
            GPIO_SetLED(0, TRUE);  /* LED0 = Error */
        }
    }
}

/*==================================================================================================
*                                       APPLICATION LAYER
==================================================================================================*/

/**
 * @brief Main application function
 */
void App_MainFunction(void) {
    static uint32 cycle_count = 0;
    static boolean led1_state = FALSE;
    
    cycle_count++;
    
    /* Toggle LED1 every 1000 cycles (heartbeat) */
    if ((cycle_count % 1000) == 0) {
        led1_state = !led1_state;
        GPIO_SetLED(1, led1_state);
        
        /* Log successful operation */
        DEM_SetEvent(0x1001, DEM_EVENT_PASSED);
    }
    
    /* Reset counter to prevent overflow */
    if (cycle_count >= 50000) {
        cycle_count = 0;
        
        /* Log major cycle completion */
        DEM_SetEvent(0x2001, DEM_EVENT_PASSED);
    }
}

/*==================================================================================================
*                                       SYSTEM INITIALIZATION
==================================================================================================*/

/**
 * @brief Basic system initialization
 */
void System_Init(void) {
    /* Initialize GPIO for LEDs */
    GPIO_Init();
    
    /* Signal initialization complete */
    GPIO_SetLED(0, TRUE);   /* LED0 ON = System ready */
    
    /* Log initialization */
    DEM_SetEvent(0x0001, DEM_EVENT_PASSED);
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
        /* Run main application */
        App_MainFunction();
        
        /* Add delay for visibility */
        Simple_Delay(50000);
    }
    
    return 0;
}

/*
 * Expected Behavior:
 * - LED0 (PTC29): Turns ON immediately (system initialized)
 * - LED1 (PTC30): Blinks approximately every 5 seconds (heartbeat)
 * - Debug session: All variables accessible
 * - Build: Should compile without errors
 * 
 * Debugging Notes:
 * - Set breakpoint in App_MainFunction() to observe execution
 * - Watch variables: cycle_count, led1_state, delay_counter
 * - Memory view: Check PTC_REG registers for GPIO state
 * - This version uses minimal SDK dependencies for maximum compatibility
 */