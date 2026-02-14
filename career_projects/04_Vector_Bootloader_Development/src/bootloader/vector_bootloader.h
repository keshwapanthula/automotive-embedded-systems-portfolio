/**
 * @file vector_bootloader.h
 * @brief Vector Bootloader Header File
 * @version 1.0
 * @date 2025
 */

#ifndef VECTOR_BOOTLOADER_H
#define VECTOR_BOOTLOADER_H

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* Version Information */
#define BOOTLOADER_VERSION_MAJOR    (1U)
#define BOOTLOADER_VERSION_MINOR    (0U)
#define BOOTLOADER_VERSION_PATCH    (0U)
#define BOOTLOADER_VERSION_STRING   "Vector_BL_v1.0.0"

/* Memory Configuration */
#define BOOTLOADER_START_ADDR       (0x08000000UL)
#define BOOTLOADER_SIZE             (0x8000UL)      /* 32KB */
#define APPLICATION_START_ADDR      (0x08008000UL)
#define APPLICATION_SIZE            (0x78000UL)     /* 480KB */
#define BOOTLOADER_TIMEOUT          (5000U)         /* 5 seconds */

/* Firmware Configuration */
#define FIRMWARE_BLOCK_SIZE         (1024U)         /* 1KB blocks */
#define MAX_FIRMWARE_SIZE           (APPLICATION_SIZE)
#define SIGNATURE_SIZE              (256U)          /* RSA 2048-bit */
#define CHECKSUM_SIZE               (32U)           /* SHA-256 */

/* Bootloader States */
typedef enum {
    BOOTLOADER_INIT = 0,
    BOOTLOADER_READY,
    BOOTLOADER_UPDATE_MODE,
    BOOTLOADER_VERIFICATION,
    BOOTLOADER_EXIT
} bootloader_state_t;

/* Bootloader Result Codes */
typedef enum {
    BL_OK = 0,
    BL_ERROR_GENERIC,
    BL_ERROR_COMM_INIT,
    BL_ERROR_CRYPTO_INIT,
    BL_ERROR_FLASH_INIT,
    BL_ERROR_FLASH_ERASE,
    BL_ERROR_FLASH_PROGRAM,
    BL_ERROR_CHECKSUM,
    BL_ERROR_SIGNATURE_VERIFICATION,
    BL_ERROR_TIMEOUT,
    BL_ERROR_INVALID_PARAMS,
    BL_ERROR_MEMORY_ALLOCATION
} bootloader_result_t;

/* Firmware Information Structure */
typedef struct {
    uint32_t total_size;
    uint32_t version;
    uint8_t signature[SIGNATURE_SIZE];
    uint8_t checksum[CHECKSUM_SIZE];
    char version_string[32];
} firmware_info_t;

/* Firmware Block Structure */
typedef struct {
    uint32_t block_index;
    uint32_t size;
    uint8_t data[FIRMWARE_BLOCK_SIZE];
    uint32_t crc32;
} firmware_block_t;

/* Bootloader Configuration */
typedef struct {
    bool can_enabled;
    bool ethernet_enabled;
    uint32_t can_baudrate;
    uint8_t can_node_id;
    uint32_t ethernet_timeout;
    bool security_enabled;
} bootloader_config_t;

/* Hardware Abstraction Layer */
void HAL_Init(void);
void HAL_Delay(uint32_t ms);
void WATCHDOG_Refresh(void);
void __set_MSP(uint32_t stack_pointer);

/* Function Prototypes */
bootloader_result_t VectorBL_Initialize(void);
void VectorBL_Main(void);
const char* VectorBL_GetVersion(void);

/* Static Function Prototypes */
static bootloader_result_t VectorBL_HandleFirmwareUpdate(void);
static bootloader_result_t VectorBL_VerifyFirmware(void);
static void VectorBL_JumpToApplication(void);
static void VectorBL_Deinitialize(void);

/* Configuration Macros */
#define ENABLE_CAN_COMMUNICATION    (1)
#define ENABLE_ETHERNET_COMMUNICATION (1)
#define ENABLE_SECURITY_FEATURES    (1)
#define ENABLE_LOGGING              (1)

/* Debug Configuration */
#ifdef DEBUG
    #define BL_DEBUG_PRINT(fmt, ...) printf("[BL_DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
    #define BL_DEBUG_PRINT(fmt, ...)
#endif

#endif /* VECTOR_BOOTLOADER_H */