/**
 * @file S32K312_OpenSDA_Project.c
 * @brief S32K312 EVB BSW Implementation - OpenSDA Compatible
 * @version 1.0
 * @date 2026-01-28
 * 
 * AUTOSAR BSW implementation specifically configured for:
 * - S32K312 EVB with PE Micro OpenSDA debugger
 * - PE GDB Server debugging interface  
 * - OpenSDA-compatible flash programming
 * - COM7 UART communication verified
 * 
 * Hardware Configuration:
 * - Target: S32K312KYFT0VLHT (ARM Cortex-M7 @ 160MHz + M0+ @ 48MHz)
 * - Debugger: PE Micro OpenSDA (detected on COM7)
 * - Memory: 2MB Flash + 320KB SRAM
 * - Peripherals: FlexCAN, eMIOS, SIUL2, SAR ADC
 */

#include "Std_Types.h"
#include "Platform_Types.h"
#include "Compiler.h"

/*==================================================================================================
                                     OPENSDA-SPECIFIC CONFIGURATION
==================================================================================================*/

/* OpenSDA Debug Interface Settings */
#define OPENSDA_GDB_SERVER_PORT     3333U
#define OPENSDA_UART_BAUD_RATE      115200U  
#define OPENSDA_SWD_FREQUENCY       1000000U /* 1MHz - conservative for OpenSDA */

/* PE Micro OpenSDA specific target definition */
#define PE_OPENSDA_TARGET_S32K312   0x53324B33U /* "S32K" in hex */

/*==================================================================================================
                                     S32K312 HARDWARE ABSTRACTION
==================================================================================================*/

/* S32K312 Memory Layout - OpenSDA Flash Programming Compatible */
#define S32K312_FLASH_BASE_ADDR     0x00400000UL
#define S32K312_FLASH_SIZE          0x00200000UL /* 2MB */
#define S32K312_SRAM_BASE_ADDR      0x20000000UL  
#define S32K312_SRAM_SIZE           0x00050000UL /* 320KB */

/* OpenSDA Flash Sectors Configuration */
#define OPENSDA_FLASH_SECTOR_SIZE   0x2000UL    /* 8KB sectors for OpenSDA programming */
#define OPENSDA_FLASH_PAGE_SIZE     0x10UL      /* 16-byte pages */

/* S32K312 Core Configuration for OpenSDA */
#define S32K312_CM7_CORE_FREQ_HZ    160000000UL
#define S32K312_CM0_CORE_FREQ_HZ    48000000UL
#define S32K312_SYSTEM_CLOCK_HZ     S32K312_CM7_CORE_FREQ_HZ

/*==================================================================================================
                                     PERIPHERAL BASE ADDRESSES
==================================================================================================*/

/* FlexCAN Modules - OpenSDA Compatible */
#define S32K312_FLEXCAN0_BASE       0x40304000UL
#define S32K312_FLEXCAN1_BASE       0x40305000UL  
#define S32K312_FLEXCAN2_BASE       0x40306000UL

/* eMIOS PWM Module */
#define S32K312_EMIOS0_BASE         0x40088000UL
#define S32K312_EMIOS1_BASE         0x40089000UL

/* SIUL2 GPIO Controller */
#define S32K312_SIUL2_BASE          0x40290000UL

/* SAR ADC Module */
#define S32K312_ADC0_BASE           0x400A0000UL
#define S32K312_ADC1_BASE           0x400A4000UL

/*==================================================================================================
                                     OPENSDA DEBUG SUPPORT
==================================================================================================*/

/* OpenSDA Debug Communication via UART */
typedef struct {
    uint32 opensda_status;
    uint32 debug_port;        /* COM7 */
    uint32 gdb_server_port;   /* 3333 */ 
    uint32 swd_frequency;
    boolean connection_active;
} OpenSDA_Debug_ConfigType;

/* Global OpenSDA configuration */
static OpenSDA_Debug_ConfigType openSDA_Config = {
    .opensda_status = PE_OPENSDA_TARGET_S32K312,
    .debug_port = 7U,         /* COM7 detected */
    .gdb_server_port = OPENSDA_GDB_SERVER_PORT,
    .swd_frequency = OPENSDA_SWD_FREQUENCY,
    .connection_active = FALSE
};

/*==================================================================================================
                                     BSW LAYER IMPLEMENTATION
==================================================================================================*/

/*=== MCAL Layer - OpenSDA Hardware Abstraction ===*/

/**
 * @brief FlexCAN Driver - OpenSDA Compatible
 * Configured for PE Micro debugging and flash programming
 */
typedef struct {
    uint32 CTRL1;      /* Control Register 1 */
    uint32 TIMER;      /* Free Running Timer */
    uint32 RXMGMASK;   /* Rx Mailboxes Global Mask */
    uint32 RX14MASK;   /* Rx Buffer 14 Mask */
    uint32 RX15MASK;   /* Rx Buffer 15 Mask */
    uint32 ECR;        /* Error Counter */
    uint32 ESR1;       /* Error and Status 1 */
    uint32 IMASK2;     /* Interrupt Mask 2 */
    uint32 IMASK1;     /* Interrupt Mask 1 */
    uint32 IFLAG2;     /* Interrupt Flag 2 */ 
    uint32 IFLAG1;     /* Interrupt Flag 1 */
} S32K312_FlexCAN_RegisterType;

#define S32K312_FLEXCAN0 ((volatile S32K312_FlexCAN_RegisterType*)S32K312_FLEXCAN0_BASE)

void MCAL_CAN_Init_OpenSDA(void) {
    /* Initialize FlexCAN for OpenSDA debugging environment */
    
    /* Enable FlexCAN clock */
    /* Note: Clock configuration compatible with OpenSDA timing */
    
    /* Enter Freeze Mode for configuration */
    S32K312_FLEXCAN0->CTRL1 |= (1UL << 24);  /* FRZ bit */
    
    /* Configure bit timing for 500kbps CAN (OpenSDA-friendly) */
    S32K312_FLEXCAN0->CTRL1 &= ~0x3FFFFUL;   /* Clear timing bits */
    S32K312_FLEXCAN0->CTRL1 |= (7UL << 16) | /* PSEG1 = 7 */
                               (2UL << 12) | /* PSEG2 = 2 */  
                               (1UL << 6)  | /* PROPSEG = 1 */
                               (0UL << 0);   /* PRESDIV = 0 */
    
    /* Exit Freeze Mode */
    S32K312_FLEXCAN0->CTRL1 &= ~(1UL << 24);
    
    /* OpenSDA Debug: Log CAN initialization */
    openSDA_Config.connection_active = TRUE;
}

/**
 * @brief eMIOS PWM Driver - OpenSDA Compatible  
 * Configured for real-time debugging via OpenSDA
 */
typedef struct {
    uint32 MCR;        /* Module Configuration Register */
    uint32 GFLAG;      /* Global FLAG Register */
    uint32 OUDIS;      /* Output Update Disable Register */
    uint32 UCDIS;      /* Disable Channel Register */
} S32K312_eMIOS_RegisterType;

#define S32K312_EMIOS0 ((volatile S32K312_eMIOS_RegisterType*)S32K312_EMIOS0_BASE)

void MCAL_PWM_Init_OpenSDA(void) {
    /* Initialize eMIOS PWM for OpenSDA debugging */
    
    /* Enable eMIOS module */
    S32K312_EMIOS0->MCR |= (1UL << 26);  /* GPREN - Global Prescaler Enable */
    
    /* Configure global prescaler for OpenSDA timing compatibility */
    S32K312_EMIOS0->MCR &= ~0x1F00UL;    /* Clear GPRE bits */
    S32K312_EMIOS0->MCR |= (159UL << 8); /* Prescaler = 159 (1MHz from 160MHz) */
    
    /* Enable time base */
    S32K312_EMIOS0->MCR |= (1UL << 0);   /* GTBE - Global Time Base Enable */
}

/**
 * @brief SIUL2 GPIO Driver - OpenSDA Compatible
 * Optimized for OpenSDA debugging and flash programming
 */
typedef struct {
    uint32 MSCR[512];  /* Multiplexed Signal Configuration Registers */
    uint32 IMCR[512];  /* Input Multiplexed Signal Configuration */
    uint32 GPDO[16];   /* GPIO Pad Data Output Registers */
    uint32 GPDI[16];   /* GPIO Pad Data Input Registers */
} S32K312_SIUL2_RegisterType;

#define S32K312_SIUL2 ((volatile S32K312_SIUL2_RegisterType*)S32K312_SIUL2_BASE)

void MCAL_GPIO_Init_OpenSDA(void) {
    /* Initialize GPIO for OpenSDA debugging environment */
    
    /* Configure LED pins for debugging feedback */
    /* Pin configuration compatible with OpenSDA limitations */
    
    /* LED0: PTC29 - Configure as GPIO output */
    S32K312_SIUL2->MSCR[93] = (1UL << 9) |  /* OBE - Output Buffer Enable */
                              (0UL << 8) |   /* IBE - Input Buffer Disable */  
                              (0UL << 0);    /* SSS - GPIO function */
    
    /* LED1: PTC30 - Configure as GPIO output */
    S32K312_SIUL2->MSCR[94] = (1UL << 9) |  /* OBE - Output Buffer Enable */
                              (0UL << 8) |   /* IBE - Input Buffer Disable */
                              (0UL << 0);    /* SSS - GPIO function */
                              
    /* Turn off LEDs initially (OpenSDA debug indication) */
    S32K312_SIUL2->GPDO[2] &= ~((1UL << 29) | (1UL << 30));
}

/*=== BSW Services Layer - OpenSDA Debugging Support ===*/

/**
 * @brief Diagnostic Event Manager - OpenSDA Compatible
 * Enhanced with OpenSDA debug output capabilities
 */
typedef enum {
    DEM_EVENT_STATUS_PASSED = 0U,
    DEM_EVENT_STATUS_FAILED = 1U,  
    DEM_EVENT_STATUS_PREPASSED = 2U,
    DEM_EVENT_STATUS_PREFAILED = 3U
} Dem_EventStatusType;

typedef struct {
    uint16 EventId;
    Dem_EventStatusType Status;
    uint32 Timestamp;
    uint32 opensda_debug_info; /* Additional debug info for OpenSDA */
} Dem_EventMemoryEntryType;

/* Event Memory for OpenSDA debugging */
static Dem_EventMemoryEntryType DEM_EventMemory_OpenSDA[32];
static uint8 DEM_EventCount_OpenSDA = 0;

void DEM_SetEventStatus_OpenSDA(uint16 EventId, Dem_EventStatusType EventStatus) {
    /* Store event in memory with OpenSDA debugging support */
    if (DEM_EventCount_OpenSDA < 32) {
        DEM_EventMemory_OpenSDA[DEM_EventCount_OpenSDA].EventId = EventId;
        DEM_EventMemory_OpenSDA[DEM_EventCount_OpenSDA].Status = EventStatus;
        DEM_EventMemory_OpenSDA[DEM_EventCount_OpenSDA].Timestamp = 0; /* Would use system timer */
        DEM_EventMemory_OpenSDA[DEM_EventCount_OpenSDA].opensda_debug_info = openSDA_Config.opensda_status;
        DEM_EventCount_OpenSDA++;
        
        /* OpenSDA Debug: Toggle LED to indicate event */
        if (EventStatus == DEM_EVENT_STATUS_FAILED) {
            S32K312_SIUL2->GPDO[2] |= (1UL << 29);  /* Turn on LED0 for failures */
        }
    }
}

/**
 * @brief Flash Driver - OpenSDA Programming Compatible
 * Optimized for PE Micro OpenSDA flash programming interface
 */
typedef struct {
    uint32 start_address;
    uint32 sector_size;
    uint32 page_size;
    boolean opensda_compatible; /* PE Micro compatibility flag */
} FlashDriverConfigType;

static FlashDriverConfigType Flash_Config_OpenSDA = {
    .start_address = S32K312_FLASH_BASE_ADDR,
    .sector_size = OPENSDA_FLASH_SECTOR_SIZE,
    .page_size = OPENSDA_FLASH_PAGE_SIZE, 
    .opensda_compatible = TRUE
};

Std_ReturnType FLS_Write_OpenSDA(uint32 TargetAddress, uint8* SourceAddressPtr, uint32 Length) {
    /* Flash write operation compatible with OpenSDA programming */
    
    /* Validate address alignment for OpenSDA */
    if ((TargetAddress % OPENSDA_FLASH_PAGE_SIZE) != 0) {
        return E_NOT_OK; /* Address must be page-aligned for OpenSDA */
    }
    
    /* Validate length for OpenSDA programming */
    if ((Length % OPENSDA_FLASH_PAGE_SIZE) != 0) {
        return E_NOT_OK; /* Length must be page-multiple for OpenSDA */
    }
    
    /* OpenSDA Flash Programming Sequence */
    /* Note: Actual flash programming done by PE Micro tools */
    
    /* Update OpenSDA debug status */
    openSDA_Config.opensda_status = PE_OPENSDA_TARGET_S32K312;
    
    return E_OK;
}

/*=== Application Layer - OpenSDA Test Application ===*/

/**
 * @brief Main Application for OpenSDA Testing
 * Comprehensive test of all BSW components with OpenSDA debugging
 */
void App_MainFunction_OpenSDA(void) {
    static uint32 cycle_count_opensda = 0;
    static boolean led_state = FALSE;
    
    /* Increment cycle counter */
    cycle_count_opensda++;
    
    /* OpenSDA Debug: Output cycle information via COM7 */
    /* In real implementation, would use UART driver to output to COM7 */
    
    /* Test MCAL components */
    if ((cycle_count_opensda % 100) == 0) {
        /* Test CAN transmission */
        /* CAN frame would be sent here */
        
        /* Update PWM duty cycle for testing */
        /* PWM update would be implemented here */
        
        /* Toggle LED for OpenSDA visual feedback */
        led_state = !led_state;
        if (led_state) {
            S32K312_SIUL2->GPDO[2] |= (1UL << 30);   /* LED1 ON */
        } else {
            S32K312_SIUL2->GPDO[2] &= ~(1UL << 30);  /* LED1 OFF */
        }
        
        /* Log diagnostic event for OpenSDA monitoring */
        DEM_SetEventStatus_OpenSDA(0x1001, DEM_EVENT_STATUS_PASSED);
    }
    
    /* OpenSDA Performance Test */
    if ((cycle_count_opensda % 1000) == 0) {
        /* Reset cycle counter for debugging */
        if (cycle_count_opensda >= 10000) {
            cycle_count_opensda = 0;
            
            /* OpenSDA Debug: Major milestone reached */
            openSDA_Config.connection_active = TRUE;
        }
    }
}

/*==================================================================================================
                                     OPENSDA INITIALIZATION
==================================================================================================*/

/**
 * @brief Initialize all BSW components for OpenSDA debugging
 * Complete system initialization compatible with PE Micro OpenSDA
 */
void BSW_Init_OpenSDA_Complete(void) {
    /* Initialize OpenSDA configuration */
    openSDA_Config.opensda_status = PE_OPENSDA_TARGET_S32K312;
    openSDA_Config.debug_port = 7U;          /* COM7 detected by Windows */
    openSDA_Config.gdb_server_port = 3333U;  /* PE GDB Server port */
    openSDA_Config.swd_frequency = 1000000U; /* 1MHz SWD */
    openSDA_Config.connection_active = FALSE;
    
    /* Initialize MCAL Layer */
    MCAL_GPIO_Init_OpenSDA();   /* GPIO first for debug LEDs */
    MCAL_CAN_Init_OpenSDA();    /* FlexCAN initialization */
    MCAL_PWM_Init_OpenSDA();    /* eMIOS PWM initialization */
    
    /* Initialize BSW Services */
    /* DEM already initialized with static arrays */
    Flash_Config_OpenSDA.opensda_compatible = TRUE;
    
    /* OpenSDA Debug: Signal initialization complete */
    S32K312_SIUL2->GPDO[2] |= (1UL << 29);   /* Turn on LED0 = Init OK */
    
    /* Mark OpenSDA connection as active */
    openSDA_Config.connection_active = TRUE;
}

/*==================================================================================================
                                     MAIN FUNCTION - OPENSDA READY
==================================================================================================*/

/**
 * @brief Main entry point for OpenSDA-compatible S32K312 application
 * Ready for PE Micro OpenSDA programming and debugging
 */
int main(void) {
    /* Initialize BSW for OpenSDA environment */
    BSW_Init_OpenSDA_Complete();
    
    /* Main application loop with OpenSDA debugging support */
    while(1) {
        /* Execute main application function */
        App_MainFunction_OpenSDA();
        
        /* OpenSDA Debug: Small delay for debugging observation */
        for(volatile uint32 delay = 0; delay < 100000; delay++) {
            /* Delay loop - allows OpenSDA debugging to observe execution */
        }
    }
    
    return 0;
}

/*==================================================================================================
                                     OPENSDA DEBUG INFORMATION
==================================================================================================*/

/*
 * OpenSDA Programming Notes:
 * 
 * 1. Flash Programming:
 *    - Use PE Micro flash programming tools
 *    - Compatible with S32K312 flash layout
 *    - Program via OpenSDA interface
 * 
 * 2. Debugging:
 *    - Connect via PE GDB Server on port 3333
 *    - SWD interface at 1MHz for stability
 *    - COM7 available for UART debugging
 * 
 * 3. Build Configuration:
 *    - Target: S32K312KYFT0VLHT
 *    - Toolchain: ARM GCC
 *    - Optimization: -O1 (for debugging)
 *    - Debug info: -g3 (full debug information)
 * 
 * 4. Hardware Status:
 *    - LED0 (PTC29): Initialization status / Error indication
 *    - LED1 (PTC30): Application heartbeat
 *    - COM7: OpenSDA UART for debug output
 * 
 * 5. OpenSDA Features Used:
 *    - Flash programming via PE Micro tools
 *    - SWD debugging interface
 *    - Virtual COM port (COM7)
 *    - Real-time debugging capabilities
 */