/**
 * @file vector_bootloader.c
 * @brief Vector Bootloader Core Implementation
 * @version 1.0
 * @date 2025
 * 
 * Automotive bootloader with multi-protocol support (CAN/Ethernet)
 * Compliant with ISO 26262 and AUTOSAR specifications
 */

#include "vector_bootloader.h"
#include "crypto_manager.h"
#include "communication_manager.h"
#include "flash_driver.h"

/* Global bootloader state */
static bootloader_state_t g_bootloader_state = BOOTLOADER_INIT;
static firmware_info_t g_firmware_info = {0};

/**
 * @brief Initialize Vector Bootloader
 * @return BL_OK on success, error code on failure
 */
bootloader_result_t VectorBL_Initialize(void)
{
    bootloader_result_t result = BL_OK;
    
    /* Initialize hardware abstraction layer */
    HAL_Init();
    
    /* Initialize communication interfaces */
    result = CommMgr_Initialize();
    if (result != BL_OK)
    {
        return BL_ERROR_COMM_INIT;
    }
    
    /* Initialize cryptographic modules */
    result = CryptoMgr_Initialize();
    if (result != BL_OK)
    {
        return BL_ERROR_CRYPTO_INIT;
    }
    
    /* Initialize flash driver */
    result = FlashDrv_Initialize();
    if (result != BL_OK)
    {
        return BL_ERROR_FLASH_INIT;
    }
    
    g_bootloader_state = BOOTLOADER_READY;
    
    return BL_OK;
}

/**
 * @brief Main bootloader execution loop
 */
void VectorBL_Main(void)
{
    bootloader_result_t result;
    uint32_t timeout_counter = 0;
    
    while (g_bootloader_state != BOOTLOADER_EXIT)
    {
        switch (g_bootloader_state)
        {
            case BOOTLOADER_READY:
                /* Check for firmware update request */
                if (CommMgr_CheckUpdateRequest())
                {
                    g_bootloader_state = BOOTLOADER_UPDATE_MODE;
                    timeout_counter = 0;
                }
                else if (timeout_counter++ > BOOTLOADER_TIMEOUT)
                {
                    /* Jump to application if no update request */
                    VectorBL_JumpToApplication();
                }
                break;
                
            case BOOTLOADER_UPDATE_MODE:
                result = VectorBL_HandleFirmwareUpdate();
                if (result == BL_OK)
                {
                    g_bootloader_state = BOOTLOADER_VERIFICATION;
                }
                else if (result == BL_ERROR_TIMEOUT)
                {
                    g_bootloader_state = BOOTLOADER_READY;
                }
                break;
                
            case BOOTLOADER_VERIFICATION:
                result = VectorBL_VerifyFirmware();
                if (result == BL_OK)
                {
                    VectorBL_JumpToApplication();
                }
                else
                {
                    /* Return to update mode on verification failure */
                    g_bootloader_state = BOOTLOADER_UPDATE_MODE;
                }
                break;
                
            default:
                g_bootloader_state = BOOTLOADER_READY;
                break;
        }
        
        /* Process watchdog */
        WATCHDOG_Refresh();
        
        /* Small delay to prevent CPU overload */
        HAL_Delay(10);
    }
}

/**
 * @brief Handle firmware update process
 * @return BL_OK on success, error code on failure
 */
static bootloader_result_t VectorBL_HandleFirmwareUpdate(void)
{
    bootloader_result_t result;
    firmware_block_t firmware_block;
    uint32_t total_blocks = 0;
    uint32_t current_block = 0;
    
    /* Start firmware download session */
    result = CommMgr_StartDownloadSession(&g_firmware_info);
    if (result != BL_OK)
    {
        return result;
    }
    
    /* Erase application area */
    result = FlashDrv_EraseApplication();
    if (result != BL_OK)
    {
        return BL_ERROR_FLASH_ERASE;
    }
    
    total_blocks = g_firmware_info.total_size / FIRMWARE_BLOCK_SIZE;
    
    /* Download firmware blocks */
    for (current_block = 0; current_block < total_blocks; current_block++)
    {
        result = CommMgr_ReceiveFirmwareBlock(&firmware_block);
        if (result != BL_OK)
        {
            return result;
        }
        
        /* Verify block integrity */
        if (!CryptoMgr_VerifyBlockChecksum(&firmware_block))
        {
            return BL_ERROR_CHECKSUM;
        }
        
        /* Program block to flash */
        result = FlashDrv_ProgramBlock(current_block * FIRMWARE_BLOCK_SIZE, 
                                       firmware_block.data, 
                                       firmware_block.size);
        if (result != BL_OK)
        {
            return BL_ERROR_FLASH_PROGRAM;
        }
        
        /* Send acknowledgment */
        CommMgr_SendAcknowledgment(current_block);
    }
    
    return BL_OK;
}

/**
 * @brief Verify downloaded firmware integrity and authenticity
 * @return BL_OK on success, error code on failure
 */
static bootloader_result_t VectorBL_VerifyFirmware(void)
{
    bootloader_result_t result;
    
    /* Verify firmware signature */
    result = CryptoMgr_VerifyFirmwareSignature(APPLICATION_START_ADDR, 
                                               g_firmware_info.total_size,
                                               g_firmware_info.signature);
    if (result != BL_OK)
    {
        return BL_ERROR_SIGNATURE_VERIFICATION;
    }
    
    /* Verify firmware checksum */
    if (!CryptoMgr_VerifyFirmwareChecksum(APPLICATION_START_ADDR, 
                                          g_firmware_info.total_size, 
                                          g_firmware_info.checksum))
    {
        return BL_ERROR_CHECKSUM;
    }
    
    /* Update firmware version in EEPROM */
    FlashDrv_UpdateFirmwareVersion(&g_firmware_info);
    
    return BL_OK;
}

/**
 * @brief Jump to application code
 */
static void VectorBL_JumpToApplication(void)
{
    void (*application_entry)(void) = (void (*)(void))(*((uint32_t*)(APPLICATION_START_ADDR + 4)));
    
    /* Verify application is valid */
    if (*((uint32_t*)APPLICATION_START_ADDR) != 0xFFFFFFFF)
    {
        /* Deinitialize bootloader */
        VectorBL_Deinitialize();
        
        /* Set stack pointer */
        __set_MSP(*((uint32_t*)APPLICATION_START_ADDR));
        
        /* Jump to application */
        application_entry();
    }
    else
    {
        /* No valid application, stay in bootloader */
        g_bootloader_state = BOOTLOADER_READY;
    }
}

/**
 * @brief Deinitialize bootloader resources
 */
static void VectorBL_Deinitialize(void)
{
    CommMgr_Deinitialize();
    CryptoMgr_Deinitialize();
    FlashDrv_Deinitialize();
}

/**
 * @brief Get current bootloader version
 * @return Bootloader version string
 */
const char* VectorBL_GetVersion(void)
{
    return BOOTLOADER_VERSION_STRING;
}