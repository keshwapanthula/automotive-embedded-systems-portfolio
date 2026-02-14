/**
 * @file S32K312_Bootloader_Config.h
 * @brief S32K312MINI-EVB Board-Specific Bootloader Configuration
 * @details Hardware-specific configuration for S32K312MINI-EVB board
 * 
 * Board Details:
 * - MCU: S32K312 (Cortex-M7 @ 160MHz)
 * - Flash: 512KB (0x00000000 - 0x0007FFFF)
 * - RAM: 64KB (0x20000000 - 0x2000FFFF)
 * - UART: LPUART0 (PTB16=TX, PTB17=RX) @ 115200 baud
 * - Boot Pin: PTB0 (SW2 button, Active LOW to force bootloader mode)
 * - LED: RGB LED (PTC29=Red, PTC28=Green, PTC30=Blue)
 * 
 * Memory Map:
 * 0x00000000 - 0x00007FFF : Bootloader (32KB)
 * 0x00008000 - 0x0000FFFF : Bootloader Config (32KB)
 * 0x00010000 - 0x0007FFFF : Application (448KB)
 */

#ifndef S32K312_BOOTLOADER_CONFIG_H
#define S32K312_BOOTLOADER_CONFIG_H

#include "Std_Types.h"

/*==================================================================================================
*                                    S32K312 HARDWARE CONFIGURATION
==================================================================================================*/

/** CPU Frequency */
#define S32K312_CPU_FREQ_HZ             (160000000UL)  /* 160 MHz */

/** Flash Configuration */
#define S32K312_FLASH_BASE              (0x00000000UL)
#define S32K312_FLASH_SIZE              (512U * 1024U)
#define S32K312_FLASH_SECTOR_SIZE       (8U * 1024U)   /* 8KB per sector */
#define S32K312_FLASH_PHRASE_SIZE       (8U)           /* 8-byte programming unit */

/** RAM Configuration */
#define S32K312_RAM_BASE                (0x20000000UL)
#define S32K312_RAM_SIZE                (64U * 1024U)

/** Bootloader Memory Layout */
#define S32K312_BL_START                (0x00000000UL)
#define S32K312_BL_SIZE                 (32U * 1024U)
#define S32K312_BL_END                  (S32K312_BL_START + S32K312_BL_SIZE - 1)

#define S32K312_BL_CONFIG_START         (0x00008000UL)
#define S32K312_BL_CONFIG_SIZE          (32U * 1024U)
#define S32K312_BL_CONFIG_END           (S32K312_BL_CONFIG_START + S32K312_BL_CONFIG_SIZE - 1)

#define S32K312_APP_START               (0x00010000UL)
#define S32K312_APP_START_ADDR          S32K312_APP_START  /* Alias for compatibility */
#define APPLICATION_START_ADDR          S32K312_APP_START  /* Alias for jump function */
#define S32K312_APP_SIZE                (448U * 1024U)
#define APPLICATION_SIZE                S32K312_APP_SIZE   /* Alias for jump function */
#define S32K312_APP_END                 (S32K312_APP_START + S32K312_APP_SIZE - 1)
#define S32K312_SECTOR_SIZE             (8U * 1024U)    /* 8 KB flash sectors */

/*==================================================================================================
*                                    UART CONFIGURATION (LPUART0)
==================================================================================================*/

/** LPUART0 Instance (Used for bootloader communication) */
#define BL_UART_INSTANCE                (0U)           /* LPUART0 */
#define BL_UART_BAUD_RATE               (115200UL)     /* 115200 bps */

/** LPUART0 Pins on S32K312 EVB */
#define BL_UART_TX_PORT                 (1U)           /* PTB */
#define BL_UART_TX_PIN                  (16U)          /* PTB16 */
#define BL_UART_TX_MUX                  (3U)           /* ALT3 = LPUART0_TX */

#define BL_UART_RX_PORT                 (1U)           /* PTB */
#define BL_UART_RX_PIN                  (17U)          /* PTB17 */
#define BL_UART_RX_MUX                  (3U)           /* ALT3 = LPUART0_RX */

/** UART Buffer Sizes */
#define BL_UART_TX_BUFFER_SIZE          (256U)
#define BL_UART_RX_BUFFER_SIZE          (256U)

/** UART Timeouts */
#define BL_UART_RX_TIMEOUT_MS           (1000U)        /* 1 second receive timeout */
#define BL_UART_TX_TIMEOUT_MS           (500U)         /* 500ms transmit timeout */

/*==================================================================================================
*                                    GPIO CONFIGURATION
==================================================================================================*/

/** Boot Mode Selection Pin (PTB0 - SW2 button) */
#define BL_BOOT_PIN_PORT                (1U)           /* PTB */
#define BL_BOOT_PIN                     (0U)           /* PTB0 */
#define BL_BOOT_PIN_ACTIVE_STATE        (0U)           /* Active LOW (pressed = GND) */

/** LED Configuration (RGB LED) */
#define BL_LED_RED_PORT                 (2U)           /* PTC */
#define BL_LED_RED_PIN                  (29U)          /* PTC29 */

#define BL_LED_GREEN_PORT               (2U)           /* PTC */
#define BL_LED_GREEN_PIN                (28U)          /* PTC28 */

#define BL_LED_BLUE_PORT                (2U)           /* PTC */
#define BL_LED_BLUE_PIN                 (30U)          /* PTC30 */

#define BL_LED_ACTIVE_STATE             (0U)           /* Active LOW */

/*==================================================================================================
*                                    BOOTLOADER PROTOCOL CONFIGURATION
==================================================================================================*/

/** Protocol Version */
#define BL_PROTOCOL_VERSION             (0x0100U)      /* Version 1.0 */

/** Protocol Commands */
#define BL_CMD_SYNC                     (0x01U)        /* Synchronization */
#define BL_CMD_GET_VERSION              (0x02U)        /* Get bootloader version */
#define BL_CMD_GET_ID                   (0x03U)        /* Get chip ID */
#define BL_CMD_READ_MEMORY              (0x04U)        /* Read memory */
#define BL_CMD_WRITE_MEMORY             (0x05U)        /* Write memory */
#define BL_CMD_ERASE_SECTOR             (0x06U)        /* Erase flash sector */
#define BL_CMD_ERASE_APP                (0x07U)        /* Erase application region */
#define BL_CMD_JUMP_TO_APP              (0x08U)        /* Jump to application */
#define BL_CMD_GET_STATUS               (0x09U)        /* Get bootloader status */
#define BL_CMD_RESET                    (0x0AU)        /* System reset */

/** Protocol Responses */
#define BL_RSP_OK                       (0x00U)        /* Command successful */
#define BL_RSP_ERROR                    (0x01U)        /* Command failed */
#define BL_RSP_BUSY                     (0x02U)        /* Bootloader busy */
#define BL_RSP_INVALID_CMD              (0x03U)        /* Invalid command */
#define BL_RSP_INVALID_ADDR             (0x04U)        /* Invalid address */
#define BL_RSP_INVALID_SIZE             (0x05U)        /* Invalid size */
#define BL_RSP_FLASH_ERROR              (0x06U)        /* Flash operation error */
#define BL_RSP_CRC_ERROR                (0x07U)        /* CRC mismatch */

/* Legacy aliases for compatibility */
#define BL_RESP_OK                      BL_RSP_OK
#define BL_RESP_ERROR                   BL_RSP_ERROR
#define BL_RESP_BUSY                    BL_RSP_BUSY
#define BL_RESP_INVALID_CMD             BL_RSP_INVALID_CMD
#define BL_RESP_INVALID_ADDR            BL_RSP_INVALID_ADDR
#define BL_RESP_INVALID_SIZE            BL_RSP_INVALID_SIZE
#define BL_RESP_FLASH_ERROR             BL_RSP_FLASH_ERROR
#define BL_RESP_CRC_ERROR               BL_RSP_CRC_ERROR

/* Legacy response codes for compatibility */
#define BL_RESP_OK                      BL_RSP_OK
#define BL_RESP_ERROR                   BL_RSP_ERROR
#define BL_RESP_BUSY                    BL_RSP_BUSY
#define BL_RESP_INVALID_CMD             BL_RSP_INVALID_CMD
#define BL_RESP_INVALID_ADDR            BL_RSP_INVALID_ADDR
#define BL_RESP_INVALID_SIZE            BL_RSP_INVALID_SIZE
#define BL_RESP_FLASH_ERROR             BL_RSP_FLASH_ERROR
#define BL_RESP_CRC_ERROR               BL_RSP_CRC_ERROR

/** Protocol Frame Format */
#define BL_FRAME_START_BYTE             (0xAAU)        /* Frame start marker */
#define BL_FRAME_END_BYTE               (0x55U)        /* Frame end marker */
#define BL_FRAME_MAX_DATA_SIZE          (256U)         /* Max data per frame */

/** Protocol Timing */
#define BL_SYNC_TIMEOUT_MS              (5000U)        /* Wait 5s for sync */
#define BL_COMMAND_TIMEOUT_MS           (30000U)       /* 30s for flash operations */

/*==================================================================================================
*                                    CHIP IDENTIFICATION
==================================================================================================*/

/** S32K312 Chip ID */
#define S32K312_CHIP_ID                 (0x4B533332U)  /* "KS32" */
#define S32K312_CHIP_REVISION           (0x01U)        /* Rev A */

/*==================================================================================================
*                                    CLOCK CONFIGURATION
==================================================================================================*/

/** Clock Sources */
#define S32K312_FIRC_FREQ_HZ            (48000000UL)   /* Fast IRC: 48 MHz */
#define S32K312_SIRC_FREQ_HZ            (8000000UL)    /* Slow IRC: 8 MHz */
#define S32K312_SOSC_FREQ_HZ            (8000000UL)    /* External crystal: 8 MHz */

/** PLL Configuration for 160 MHz */
#define S32K312_PLL_INPUT_FREQ          (8000000UL)    /* 8 MHz SOSC */
#define S32K312_PLL_PREDIV              (1U)           /* /1 */
#define S32K312_PLL_MULT                (40U)          /* x40 */
#define S32K312_PLL_POSTDIV             (2U)           /* /2 */
/* PLL = 8MHz / 1 * 40 / 2 = 160 MHz */

/*==================================================================================================
*                                    PERIPHERAL BASE ADDRESSES
==================================================================================================*/

/** S32K312 Peripheral Base Addresses */
#define S32K312_LPUART0_BASE            (0x40328000UL)
#define S32K312_LPUART1_BASE            (0x4032C000UL)
#define S32K312_LPUART2_BASE            (0x40330000UL)

#define S32K312_PORTA_BASE              (0x40049000UL)
#define S32K312_PORTB_BASE              (0x4004A000UL)
#define S32K312_PORTC_BASE              (0x4004B000UL)
#define S32K312_PORTD_BASE              (0x4004C000UL)
#define S32K312_PORTE_BASE              (0x4004D000UL)

#define S32K312_GPIOA_BASE              (0x400FF000UL)
#define S32K312_GPIOB_BASE              (0x400FF040UL)
#define S32K312_GPIOC_BASE              (0x400FF080UL)
#define S32K312_GPIOD_BASE              (0x400FF0C0UL)
#define S32K312_GPIOE_BASE              (0x400FF100UL)

#define S32K312_FTFC_BASE               (0x40020000UL) /* Flash controller */
#define S32K312_SCG_BASE                (0x40064000UL) /* System Clock Generator */
#define S32K312_PCC_BASE                (0x40065000UL) /* Peripheral Clock Control */

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize S32K312 hardware for bootloader
 * @details Configures clocks, GPIO, UART, and peripherals
 */
void S32K312_Bootloader_Init(void);

/**
 * @brief Configure system clocks (160 MHz from PLL)
 */
void S32K312_Clock_Init(void);

/**
 * @brief Check if forced bootloader mode is requested (boot pin)
 * @return TRUE if boot pin is active (forced bootloader mode)
 */
boolean S32K312_CheckBootPin(void);

/**
 * @brief Control bootloader status LED
 * @param[in] Red Red LED state (TRUE = ON)
 * @param[in] Green Green LED state (TRUE = ON)
 * @param[in] Blue Blue LED state (TRUE = ON)
 */
void S32K312_SetLED(boolean Red, boolean Green, boolean Blue);

/**
 * @brief Get unique chip ID
 * @return 32-bit chip identifier
 */
uint32 S32K312_GetChipID(void);

/**
 * @brief Jump to application if valid
 * @details Validates and jumps to application start address
 */
void Bootloader_JumpToApplication(void);

/**
 * @brief Main function declaration
 */
int main(void);

#endif /* S32K312_BOOTLOADER_CONFIG_H */
