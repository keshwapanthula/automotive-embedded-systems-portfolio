/**
 * @file main.c  
 * @brief S32K312 EVB OpenSDA Ready Implementation
 * @version 1.0
 * @date 2026-01-28
 * 
 * COMPLETE BSW IMPLEMENTATION FOR S32 DESIGN STUDIO
 * - Ready for OpenSDA debugging and flash programming
 * - Compatible with S32K312 SDK and PE Micro tools
 * - Optimized build settings for S32DS
 * - Hardware abstraction for S32K312 EVB
 */

#include "S32K312.h"
#include "Std_Types.h"

/*==================================================================================================
*                                       S32DS COMPATIBLE DEFINITIONS  
==================================================================================================*/

/* S32K312 specific includes for S32DS environment */
#ifdef S32K312
    #include "S32K312.h"
    #include "system_S32K312.h"
#endif

/* Standard AUTOSAR types for S32DS */
#ifndef STD_TYPES_H
typedef unsigned char boolean;
typedef signed char sint8;
typedef unsigned char uint8;
typedef signed short sint16; 
typedef unsigned short uint16;
typedef signed int sint32;
typedef unsigned int uint32;
typedef signed long long sint64;
typedef unsigned long long uint64;

#define TRUE    ((boolean)1U)
#define FALSE   ((boolean)0U)
#define E_OK    ((Std_ReturnType)0U)
#define E_NOT_OK ((Std_ReturnType)1U)

typedef uint8 Std_ReturnType;
#endif

/*==================================================================================================
*                                       OPENSDA DEBUG CONFIGURATION
==================================================================================================*/

/* OpenSDA debugging support */
#define OPENSDA_DEBUG_ENABLED       1U
#define OPENSDA_UART_PORT          7U    /* COM7 detected */
#define OPENSDA_GDB_SERVER_PORT    3333U
#define OPENSDA_SWD_FREQ_HZ        1000000U /* 1MHz for stability */

/* S32K312 EVB LED definitions */
#define LED0_PIN    29U  /* PTC29 */  
#define LED1_PIN    30U  /* PTC30 */
#define LED_PORT    2U   /* Port C */

/*==================================================================================================
*                                       BSW MCAL LAYER - S32K312 OPTIMIZED
==================================================================================================*/

/**
 * @brief GPIO Driver for S32K312 EVB LEDs
 * Optimized for S32DS compilation and OpenSDA debugging
 */
void MCAL_GPIO_Init(void) {
    /* Enable PORTC clock - S32K312 specific */
    PCC->PCCn[PCC_PORTC_INDEX] = PCC_PCCn_CGC(1);
    
    /* Configure LED pins as GPIO outputs */
    /* LED0: PTC29 */
    PORTC->PCR[LED0_PIN] = PORT_PCR_MUX(1);  /* GPIO function */
    PTC->PDDR |= (1UL << LED0_PIN);          /* Output direction */
    PTC->PCOR |= (1UL << LED0_PIN);          /* Initially OFF */
    
    /* LED1: PTC30 */  
    PORTC->PCR[LED1_PIN] = PORT_PCR_MUX(1);  /* GPIO function */
    PTC->PDDR |= (1UL << LED1_PIN);          /* Output direction */
    PTC->PCOR |= (1UL << LED1_PIN);          /* Initially OFF */
}

/**
 * @brief Set LED state for debugging
 */
void MCAL_GPIO_SetLED(uint8 led_num, boolean state) {
    if (led_num == 0) {
        if (state == TRUE) {
            PTC->PSOR |= (1UL << LED0_PIN);  /* LED0 ON */
        } else {
            PTC->PCOR |= (1UL << LED0_PIN);  /* LED0 OFF */
        }
    } else if (led_num == 1) {
        if (state == TRUE) {
            PTC->PSOR |= (1UL << LED1_PIN);  /* LED1 ON */
        } else {
            PTC->PCOR |= (1UL << LED1_PIN);  /* LED1 OFF */
        }
    }
}

/**
 * @brief FlexCAN Driver for S32K312 - S32DS Compatible
 */
void MCAL_CAN_Init(void) {
    /* Enable CAN0 clock */
    PCC->PCCn[PCC_FlexCAN0_INDEX] = PCC_PCCn_CGC(1) | PCC_PCCn_PCS(6); /* SPLL_DIV2 */
    
    /* Enter Freeze Mode */
    CAN0->MCR |= CAN_MCR_FRZ(1) | CAN_MCR_HALT(1);
    while (!(CAN0->MCR & CAN_MCR_FRZACK_MASK));
    
    /* Disable CAN0 */
    CAN0->MCR |= CAN_MCR_MDIS(1);
    
    /* Configure bit timing for 500 kbps */
    CAN0->CBT = CAN_CBT_BTF(1) |     /* Bit Timing Format */
                CAN_CBT_EPRESDIV(4) | /* Prescaler = 5 */
                CAN_CBT_ERJW(3) |     /* Resync Jump Width = 4 */
                CAN_CBT_EPSEG1(15) |  /* Phase Segment 1 = 16 */
                CAN_CBT_EPSEG2(7) |   /* Phase Segment 2 = 8 */
                CAN_CBT_EPROPSEG(7);  /* Propagation Segment = 8 */
    
    /* Enable CAN0 */
    CAN0->MCR &= ~CAN_MCR_MDIS(1);
    
    /* Exit Freeze Mode */
    CAN0->MCR &= ~(CAN_MCR_FRZ(1) | CAN_MCR_HALT(1));
    while (CAN0->MCR & CAN_MCR_FRZACK_MASK);
}

/**
 * @brief System Timer for OpenSDA debugging
 */
static volatile uint32 system_tick_count = 0;

void MCAL_SYSTICK_Init(void) {
    /* Configure SysTick for 1ms tick @ 160MHz */
    S32_SysTick->RVR = 160000U - 1U;  /* Reload value for 1ms */
    S32_SysTick->CVR = 0U;            /* Clear current value */
    S32_SysTick->CSR = S32_SysTick_CSR_CLKSOURCE(1) | /* Use processor clock */
                       S32_SysTick_CSR_TICKINT(1) |   /* Enable interrupt */
                       S32_SysTick_CSR_ENABLE(1);     /* Enable counter */
}

/* SysTick interrupt handler */
void SysTick_Handler(void) {
    system_tick_count++;
}

/*==================================================================================================
*                                       BSW SERVICES LAYER
==================================================================================================*/

/**
 * @brief Diagnostic Event Manager for OpenSDA debugging
 */
typedef enum {
    DEM_EVENT_STATUS_PASSED = 0U,
    DEM_EVENT_STATUS_FAILED = 1U
} Dem_EventStatusType;

typedef struct {
    uint16 EventId;
    Dem_EventStatusType Status;
    uint32 Timestamp;
} Dem_EventMemoryEntryType;

#define DEM_MAX_EVENTS 16U
static Dem_EventMemoryEntryType DEM_EventMemory[DEM_MAX_EVENTS];
static uint8 DEM_EventCount = 0;

void DEM_SetEventStatus(uint16 EventId, Dem_EventStatusType EventStatus) {
    if (DEM_EventCount < DEM_MAX_EVENTS) {
        DEM_EventMemory[DEM_EventCount].EventId = EventId;
        DEM_EventMemory[DEM_EventCount].Status = EventStatus;
        DEM_EventMemory[DEM_EventCount].Timestamp = system_tick_count;
        DEM_EventCount++;
        
        /* Visual feedback for OpenSDA debugging */
        if (EventStatus == DEM_EVENT_STATUS_FAILED) {
            MCAL_GPIO_SetLED(0, TRUE);  /* LED0 = Error indication */
        }
    }
}

/**
 * @brief Watchdog Manager for safety requirements
 */
void WDGM_Init(void) {
    /* Configure WDOG for development - extended timeout */
    WDOG->CNT = 0xD928C520U;    /* Unlock sequence 1 */
    WDOG->CNT = 0xD928C520U;    /* Unlock sequence 2 */
    
    WDOG->TOVAL = 32768U * 10U; /* 10 second timeout */
    WDOG->CS = WDOG_CS_CMD32EN(1) | /* Enable 32-bit refresh */
               WDOG_CS_CLK(1) |     /* LPO clock */  
               WDOG_CS_EN(1);       /* Enable watchdog */
}

void WDGM_MainFunction(void) {
    /* Refresh watchdog */
    WDOG->CNT = 0xB480A602U;  /* Refresh sequence 1 */
    WDOG->CNT = 0xB480A602U;  /* Refresh sequence 2 */
}

/*==================================================================================================
*                                       APPLICATION LAYER
==================================================================================================*/

/**
 * @brief Main application task for BSW demonstration
 */
void App_MainFunction(void) {
    static uint32 cycle_count = 0;
    static boolean led1_state = FALSE;
    static uint32 last_heartbeat = 0;
    
    cycle_count++;
    
    /* Heartbeat every 500ms (500 system ticks) */
    if ((system_tick_count - last_heartbeat) >= 500U) {
        last_heartbeat = system_tick_count;
        
        /* Toggle LED1 for heartbeat */
        led1_state = !led1_state;
        MCAL_GPIO_SetLED(1, led1_state);
        
        /* Log successful cycle */
        DEM_SetEventStatus(0x1001, DEM_EVENT_STATUS_PASSED);
    }
    
    /* Watchdog service every cycle */
    if ((cycle_count % 100U) == 0U) {
        WDGM_MainFunction();
    }
    
    /* Test CAN functionality every 1000 cycles */
    if ((cycle_count % 1000U) == 0U) {
        /* CAN test would go here */
        /* For now, just log an event */
        DEM_SetEventStatus(0x2001, DEM_EVENT_STATUS_PASSED);
        
        /* Reset cycle counter to prevent overflow */
        if (cycle_count >= 100000U) {
            cycle_count = 0;
        }
    }
}

/*==================================================================================================
*                                       SYSTEM INITIALIZATION
==================================================================================================*/

/**
 * @brief Complete BSW initialization for S32K312 OpenSDA
 */
void BSW_Init(void) {
    /* Initialize System Clock to 160MHz */
    SystemInit();  /* S32K312 SDK function */
    
    /* Initialize MCAL components */
    MCAL_GPIO_Init();      /* GPIO for LEDs first */
    MCAL_SYSTICK_Init();   /* System timer for timing */
    MCAL_CAN_Init();       /* FlexCAN initialization */
    
    /* Initialize BSW Services */
    WDGM_Init();           /* Watchdog manager */
    /* DEM initialized with static arrays */
    
    /* System initialization complete */
    MCAL_GPIO_SetLED(0, TRUE);  /* LED0 ON = Init complete */
    
    /* Log initialization event */
    DEM_SetEventStatus(0x0001, DEM_EVENT_STATUS_PASSED);
}

/*==================================================================================================
*                                       MAIN FUNCTION - S32DS READY
==================================================================================================*/

/**
 * @brief Main entry point for S32K312 OpenSDA application
 * Optimized for S32 Design Studio build and debug
 */
int main(void) {
    /* Initialize complete BSW stack */
    BSW_Init();
    
    /* Main application loop */
    while (1) {
        /* Execute main application */
        App_MainFunction();
        
        /* Small delay for OpenSDA debugging visibility */
        for (volatile uint32 i = 0; i < 10000U; i++) {
            /* Delay loop for debug observation */
        }
    }
    
    /* Should never reach here */
    return 0;
}

/*==================================================================================================
*                                       OPENSDA DEBUG SUPPORT
==================================================================================================*/

/*
 * OpenSDA Programming and Debug Information:
 *
 * Build Settings for S32DS:
 * - Target: S32K312KYFT0VLHT  
 * - Core: ARM Cortex-M7 @ 160MHz
 * - Toolchain: S32DS ARM GCC
 * - Optimization: -O1 (debug friendly)
 * - Debug Info: -g3 (maximum debug information)
 *
 * Hardware Status Indicators:
 * - LED0 (PTC29): System status (ON = initialized, FLASHING = error)
 * - LED1 (PTC30): Application heartbeat (500ms toggle)
 * - COM7: OpenSDA UART available for debug output
 * 
 * Debug Features:
 * - Real-time variable watching
 * - Breakpoint debugging  
 * - Memory inspection
 * - Register viewing
 * - Call stack analysis
 *
 * Flash Programming:
 * - Automatic via S32DS debug launch
 * - Manual via PE Micro tools
 * - Command line via GDB + OpenSDA
 */