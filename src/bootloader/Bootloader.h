/**
 * @file Bootloader.h
 * @brief Automotive Bootloader for S32K312 - API definitions
 * @details Implements secure bootloader with firmware update capability
 * 
 * Features:
 * - Secure Boot with CRC32 and optional signature verification
 * - Flash Programming (512KB Flash on S32K312)
 * - Application Validation
 * - Firmware Update via CAN/UDS
 * - Bootloader-Application Communication
 * - Dual-Bank Support (Application A/B partitions)
 * - Rollback Protection
 * 
 * Memory Layout S32K312:
 * 0x00000000 - 0x00007FFF : Bootloader (32KB)
 * 0x00008000 - 0x0000FFFF : Bootloader Config/Data (32KB)
 * 0x00010000 - 0x0007FFFF : Application (448KB)
 * 
 * Target: S32K312MINI-EVB (Cortex-M7 @ 160MHz, 512KB Flash, 64KB RAM)
 * 
 * @note Production bootloaders should use HSE (Hardware Security Engine)
 *       on S32K3 for cryptographic operations.
 */

#ifndef BOOTLOADER_H
#define BOOTLOADER_H

#include "Std_Types.h"

/*==================================================================================================
*                                        MACROS AND DEFINES
==================================================================================================*/

/** Bootloader Version */
#define BL_VERSION_MAJOR                (1U)
#define BL_VERSION_MINOR                (0U)
#define BL_VERSION_PATCH                (0U)

/** Memory Map for S32K312 (512KB Flash) */
#define BL_FLASH_BASE_ADDR              (0x00000000UL)
#define BL_FLASH_SIZE                   (512U * 1024U)  /* 512KB */
#define BL_RAM_BASE_ADDR                (0x20000000UL)
#define BL_RAM_SIZE                     (64U * 1024U)   /* 64KB */

/** Bootloader Memory Layout */
#define BL_BOOTLOADER_START_ADDR        (0x00000000UL)
#define BL_BOOTLOADER_SIZE              (32U * 1024U)   /* 32KB */
#define BL_BOOTLOADER_END_ADDR          (BL_BOOTLOADER_START_ADDR + BL_BOOTLOADER_SIZE - 1)

#define BL_CONFIG_START_ADDR            (0x00008000UL)
#define BL_CONFIG_SIZE                  (32U * 1024U)   /* 32KB */
#define BL_CONFIG_END_ADDR              (BL_CONFIG_START_ADDR + BL_CONFIG_SIZE - 1)

#define BL_APPLICATION_START_ADDR       (0x00010000UL)  /* 64KB offset */
#define BL_APPLICATION_SIZE             (448U * 1024U)  /* 448KB */
#define BL_APPLICATION_END_ADDR         (BL_APPLICATION_START_ADDR + BL_APPLICATION_SIZE - 1)

/** Application Header Location (first 256 bytes of application) */
#define BL_APP_HEADER_ADDR              (BL_APPLICATION_START_ADDR)
#define BL_APP_HEADER_SIZE              (256U)

/** Flash Sector Size (typical for S32K3) */
#define BL_FLASH_SECTOR_SIZE            (8U * 1024U)    /* 8KB sectors */

/** Bootloader Magic Numbers */
#define BL_MAGIC_BOOTLOADER             (0x424F4F54UL)  /* "BOOT" */
#define BL_MAGIC_APPLICATION            (0x4150504CUL)  /* "APPL" */
#define BL_MAGIC_VALID_APP              (0xDEADBEEFUL)  /* Valid application marker */
#define BL_MAGIC_FIRMWARE_UPDATE        (0xCAFEBABEUL)  /* Request firmware update */

/** Bootloader Timeouts */
#define BL_STARTUP_TIMEOUT_MS           (100U)   /* Wait 100ms for update request */
#define BL_FLASH_TIMEOUT_MS             (5000U)  /* 5s timeout for flash operations */
#define BL_CAN_TIMEOUT_MS               (200U)   /* 200ms CAN timeout */

/** Flash Programming Status */
#define BL_FLASH_OK                     (0U)
#define BL_FLASH_ERROR_WRITE            (1U)
#define BL_FLASH_ERROR_ERASE            (2U)
#define BL_FLASH_ERROR_VERIFY           (3U)
#define BL_FLASH_ERROR_ADDR             (4U)
#define BL_FLASH_ERROR_LOCKED           (5U)
#define BL_FLASH_ERROR_TIMEOUT          (6U)

/** Bootloader Entry Reasons */
#define BL_ENTRY_NORMAL                 (0U)  /* Normal power-on */
#define BL_ENTRY_FORCED                 (1U)  /* Forced via GPIO/CAN */
#define BL_ENTRY_INVALID_APP            (2U)  /* Application validation failed */
#define BL_ENTRY_FIRMWARE_UPDATE        (3U)  /* Firmware update requested */
#define BL_ENTRY_WATCHDOG_RESET         (4U)  /* Watchdog reset occurred */

/*==================================================================================================
*                                    TYPEDEFS AND STRUCTURES
==================================================================================================*/

/** Bootloader Status */
typedef uint8 Bl_StatusType;

/** Application Header Structure (256 bytes) */
typedef struct {
    uint32 MagicNumber;                 /**< Must be BL_MAGIC_APPLICATION */
    uint32 ApplicationVersion;          /**< Version: 0xMMmmpppp (Major.minor.patch) */
    uint32 ApplicationSize;             /**< Application size in bytes */
    uint32 EntryPoint;                  /**< Application entry point address */
    uint32 StackPointer;                /**< Initial stack pointer */
    uint32 Crc32;                       /**< CRC32 of application code */
    uint8 Signature[64];                /**< RSA-2048 signature (optional) */
    uint32 BuildTimestamp;              /**< Unix timestamp of build */
    uint8 BuildInfo[64];                /**< Build info string */
    uint8 HardwareId[16];               /**< Target hardware ID */
    uint32 Reserved[8];                 /**< Reserved for future use */
} Bl_ApplicationHeaderType;

/** Bootloader Configuration (stored in flash) */
typedef struct {
    uint32 MagicNumber;                 /**< Must be BL_MAGIC_BOOTLOADER */
    uint8 FirmwareUpdateRequest;        /**< TRUE if update requested */
    uint8 ApplicationValid;             /**< TRUE if application is valid */
    uint8 BootAttempts;                 /**< Boot attempt counter */
    uint8 MaxBootAttempts;              /**< Max boot attempts before fallback */
    uint32 LastBootTimestamp;           /**< Last successful boot timestamp */
    uint32 FirmwareUpdateTimestamp;     /**< Last firmware update timestamp */
    uint8 RollbackProtection;           /**< TRUE to prevent downgrade */
    uint8 SecureBootEnabled;            /**< TRUE for signature verification */
    uint8 Reserved[236];                /**< Reserved for future use */
    uint32 ConfigCrc32;                 /**< CRC32 of configuration */
} Bl_ConfigType;

/** Flash Programming Parameters */
typedef struct {
    uint32 StartAddress;                /**< Start address for programming */
    uint32 Length;                      /**< Number of bytes to program */
    const uint8* DataPtr;               /**< Pointer to data buffer */
    boolean EraseBeforeWrite;           /**< TRUE to erase sectors first */
    boolean VerifyAfterWrite;           /**< TRUE to verify after programming */
} Bl_FlashProgramType;

/** Bootloader Info */
typedef struct {
    uint32 BootloaderVersion;           /**< Bootloader version */
    uint32 FlashStartAddr;              /**< Flash start address */
    uint32 FlashSize;                   /**< Total flash size */
    uint32 ApplicationStartAddr;        /**< Application start address */
    uint32 ApplicationSize;             /**< Application size */
    uint8 EntryReason;                  /**< Reason for bootloader entry */
    boolean SecureBootEnabled;          /**< Secure boot status */
    boolean ApplicationValid;           /**< Application validation status */
} Bl_InfoType;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                    INITIALIZATION & CONTROL
==================================================================================================*/

/**
 * @brief Initialize Bootloader
 * @details Performs bootloader initialization, hardware setup, and config loading
 */
void Bl_Init(void);

/**
 * @brief Main Bootloader Entry Point
 * @details Decides whether to jump to application or enter update mode
 * @return Never returns if jumping to application
 */
void Bl_Main(void) __attribute__((noreturn));

/**
 * @brief Get bootloader information
 * @param[out] Info Pointer to store bootloader info
 * @return E_OK on success
 */
Std_ReturnType Bl_GetInfo(Bl_InfoType* Info);

/**
 * @brief Get bootloader entry reason
 * @return Entry reason code
 */
uint8 Bl_GetEntryReason(void);

/*==================================================================================================
*                                    APPLICATION MANAGEMENT
==================================================================================================*/

/**
 * @brief Validate application in flash
 * @details Checks magic number, CRC32, and optionally signature
 * @return E_OK if application is valid, E_NOT_OK otherwise
 */
Std_ReturnType Bl_ValidateApplication(void);

/**
 * @brief Read application header
 * @param[out] Header Pointer to store application header
 * @return E_OK on success
 */
Std_ReturnType Bl_ReadApplicationHeader(Bl_ApplicationHeaderType* Header);

/**
 * @brief Jump to application
 * @details Jumps to application entry point (never returns if successful)
 */
void Bl_JumpToApplication(void) __attribute__((noreturn));

/**
 * @brief Invalidate application (mark as invalid)
 * @details Used after failed boot attempts
 * @return E_OK on success
 */
Std_ReturnType Bl_InvalidateApplication(void);

/**
 * @brief Calculate CRC32 of application
 * @param[out] Crc32 Pointer to store calculated CRC32
 * @return E_OK on success
 */
Std_ReturnType Bl_CalculateApplicationCrc(uint32* Crc32);

/*==================================================================================================
*                                    FLASH PROGRAMMING
==================================================================================================*/

/**
 * @brief Erase flash sector
 * @param[in] Address Sector start address (must be sector-aligned)
 * @return BL_FLASH_OK on success, error code otherwise
 */
Bl_StatusType Bl_EraseFlashSector(uint32 Address);

/**
 * @brief Erase application flash region
 * @return BL_FLASH_OK on success
 */
Bl_StatusType Bl_EraseApplication(void);

/**
 * @brief Program flash memory
 * @param[in] Params Flash programming parameters
 * @return BL_FLASH_OK on success, error code otherwise
 */
Bl_StatusType Bl_ProgramFlash(const Bl_FlashProgramType* Params);

/**
 * @brief Write data to flash
 * @param[in] Address Flash address to write
 * @param[in] Data Pointer to data buffer
 * @param[in] Length Number of bytes to write
 * @return BL_FLASH_OK on success
 */
Bl_StatusType Bl_WriteFlash(uint32 Address, const uint8* Data, uint32 Length);

/**
 * @brief Verify flash contents
 * @param[in] Address Flash address to verify
 * @param[in] Data Pointer to expected data
 * @param[in] Length Number of bytes to verify
 * @return BL_FLASH_OK if data matches, error code otherwise
 */
Bl_StatusType Bl_VerifyFlash(uint32 Address, const uint8* Data, uint32 Length);

/**
 * @brief Lock flash sectors (write protection)
 * @param[in] StartAddress Start address
 * @param[in] Length Number of bytes to protect
 * @return BL_FLASH_OK on success
 */
Bl_StatusType Bl_LockFlash(uint32 StartAddress, uint32 Length);

/*==================================================================================================
*                                    CONFIGURATION MANAGEMENT
==================================================================================================*/

/**
 * @brief Load bootloader configuration from flash
 * @param[out] Config Pointer to store configuration
 * @return E_OK on success
 */
Std_ReturnType Bl_LoadConfig(Bl_ConfigType* Config);

/**
 * @brief Save bootloader configuration to flash
 * @param[in] Config Pointer to configuration
 * @return E_OK on success
 */
Std_ReturnType Bl_SaveConfig(const Bl_ConfigType* Config);

/**
 * @brief Request firmware update (sets flag in config)
 * @return E_OK on success
 */
Std_ReturnType Bl_RequestFirmwareUpdate(void);

/**
 * @brief Clear firmware update request
 * @return E_OK on success
 */
Std_ReturnType Bl_ClearFirmwareUpdateRequest(void);

/**
 * @brief Check if firmware update is requested
 * @return TRUE if update requested, FALSE otherwise
 */
boolean Bl_IsFirmwareUpdateRequested(void);

/*==================================================================================================
*                                    SECURITY FUNCTIONS
==================================================================================================*/

/**
 * @brief Calculate CRC32 of data block
 * @param[in] Data Pointer to data
 * @param[in] Length Number of bytes
 * @return CRC32 value
 */
uint32 Bl_CalculateCrc32(const uint8* Data, uint32 Length);

/**
 * @brief Verify RSA-2048 signature (optional, requires HSE)
 * @param[in] Data Pointer to data
 * @param[in] Length Number of bytes
 * @param[in] Signature Pointer to signature (64 bytes)
 * @return E_OK if signature is valid
 * @note Requires S32K3 Hardware Security Engine (HSE)
 */
Std_ReturnType Bl_VerifySignature(const uint8* Data, uint32 Length, const uint8* Signature);

/**
 * @brief Generate secure random number (for seed-key)
 * @param[out] Random Pointer to store random value
 * @return E_OK on success
 * @note Uses HSE TRNG if available
 */
Std_ReturnType Bl_GenerateRandom(uint32* Random);

/*==================================================================================================
*                                    COMMUNICATION (UDS)
==================================================================================================*/

/**
 * @brief Initialize communication module (CAN/UDS)
 */
void Bl_CommInit(void);

/**
 * @brief Process communication (call periodically)
 * @details Handles UDS diagnostic requests for firmware update
 */
void Bl_CommMain(void);

/**
 * @brief Send response to tester
 * @param[in] Data Response data
 * @param[in] Length Response length
 * @return E_OK on success
 */
Std_ReturnType Bl_SendResponse(const uint8* Data, uint16 Length);

/**
 * @brief UDS 0x10 - Diagnostic Session Control
 * @param[in] Session Session type (0x02 = Programming Session)
 * @return E_OK on success
 */
Std_ReturnType Bl_UDS_DiagnosticSessionControl(uint8 Session);

/**
 * @brief UDS 0x27 - Security Access (Seed-Key)
 * @param[in] Level Security level
 * @param[in] Key Pointer to key (NULL for seed request)
 * @param[out] Seed Pointer to store seed
 * @return E_OK on success
 */
Std_ReturnType Bl_UDS_SecurityAccess(uint8 Level, const uint8* Key, uint32* Seed);

/**
 * @brief UDS 0x34 - Request Download
 * @param[in] Address Download address
 * @param[in] Size Download size
 * @return E_OK on success
 */
Std_ReturnType Bl_UDS_RequestDownload(uint32 Address, uint32 Size);

/**
 * @brief UDS 0x36 - Transfer Data
 * @param[in] BlockSequence Block sequence number
 * @param[in] Data Pointer to data block
 * @param[in] Length Data length
 * @return E_OK on success
 */
Std_ReturnType Bl_UDS_TransferData(uint8 BlockSequence, const uint8* Data, uint16 Length);

/**
 * @brief UDS 0x37 - Request Transfer Exit
 * @return E_OK on success
 */
Std_ReturnType Bl_UDS_RequestTransferExit(void);

/**
 * @brief UDS 0x11 - ECU Reset
 * @param[in] ResetType Reset type (0x01 = Hard Reset)
 */
void Bl_UDS_EcuReset(uint8 ResetType) __attribute__((noreturn));

/*==================================================================================================
*                                    UTILITY FUNCTIONS
==================================================================================================*/

/**
 * @brief Delay in milliseconds
 * @param[in] Milliseconds Delay time
 */
void Bl_Delay(uint32 Milliseconds);

/**
 * @brief Reset MCU
 */
void Bl_SystemReset(void) __attribute__((noreturn));

/**
 * @brief Get system timestamp (milliseconds since boot)
 * @return Timestamp in milliseconds
 */
uint32 Bl_GetTimestamp(void);

#endif /* BOOTLOADER_H */
