/**
 * @file MemIf_Integration.c
 * @brief Memory Abstraction Interface (MemIf) for Heated Seat Component
 * @details Provides abstraction layer between NvM and Fee/Ea drivers
 * 
 * AUTOSAR Memory Stack:
 * NvM -> MemIf -> Fee/Ea -> Fls/Eep
 * 
 * Configuration:
 * - Device 0: Fee (Flash EEPROM Emulation)
 * - Device 1: Ea (EEPROM Abstraction) - if available
 */

#include "MemIf.h"
#include "MemIf_Integration.h"
#include "Fee.h"

/* Memory device configuration */
#define MEMIF_DEVICE_FEE                0U
#define MEMIF_NUMBER_OF_DEVICES         1U

/* MemIf job status tracking */
static MemIf_StatusType memIfStatus = MEMIF_UNINIT;
static MemIf_JobResultType memIfJobResult = MEMIF_JOB_OK;

/* Device selection (default to Fee) */
static uint8 currentDevice = MEMIF_DEVICE_FEE;

/**
 * @brief Initialize MemIf layer
 */
void MemIf_HeatedSeat_Init(void)
{
    /* Set MemIf to idle state */
    memIfStatus = MEMIF_IDLE;
    memIfJobResult = MEMIF_JOB_OK;
    currentDevice = MEMIF_DEVICE_FEE;
}

/**
 * @brief Set MemIf operating mode
 * @param Mode Requested operating mode (SLOW/FAST)
 */
void MemIf_SetMode(MemIf_ModeType Mode)
{
    /* Forward to underlying device (Fee) */
    switch (currentDevice)
    {
        case MEMIF_DEVICE_FEE:
            Fee_SetMode(Mode);
            break;
        default:
            /* Invalid device */
            break;
    }
}

/**
 * @brief Read data from memory device
 * @param DeviceIndex Memory device index (0=Fee)
 * @param BlockNumber Block number to read
 * @param BlockOffset Offset within block
 * @param DataBufferPtr Pointer to data buffer
 * @param Length Number of bytes to read
 * @return E_OK: Read initiated, E_NOT_OK: Failed
 */
Std_ReturnType MemIf_Read(uint8 DeviceIndex, uint16 BlockNumber, uint16 BlockOffset, 
                          uint8 *DataBufferPtr, uint16 Length)
{
    Std_ReturnType ret = E_NOT_OK;
    
    if (DeviceIndex == MEMIF_DEVICE_FEE)
    {
        currentDevice = MEMIF_DEVICE_FEE;
        ret = Fee_Read(BlockNumber, BlockOffset, DataBufferPtr, Length);
        
        if (ret == E_OK)
        {
            memIfStatus = MEMIF_BUSY;
            memIfJobResult = MEMIF_JOB_PENDING;
        }
    }
    
    return ret;
}

/**
 * @brief Write data to memory device
 * @param DeviceIndex Memory device index (0=Fee)
 * @param BlockNumber Block number to write
 * @param DataBufferPtr Pointer to data buffer
 * @return E_OK: Write initiated, E_NOT_OK: Failed
 */
Std_ReturnType MemIf_Write(uint8 DeviceIndex, uint16 BlockNumber, 
                           const uint8 *DataBufferPtr)
{
    Std_ReturnType ret = E_NOT_OK;
    
    if (DeviceIndex == MEMIF_DEVICE_FEE)
    {
        currentDevice = MEMIF_DEVICE_FEE;
        ret = Fee_Write(BlockNumber, DataBufferPtr);
        
        if (ret == E_OK)
        {
            memIfStatus = MEMIF_BUSY;
            memIfJobResult = MEMIF_JOB_PENDING;
        }
    }
    
    return ret;
}

/**
 * @brief Cancel ongoing memory operation
 * @param DeviceIndex Memory device index
 */
void MemIf_Cancel(uint8 DeviceIndex)
{
    if (DeviceIndex == MEMIF_DEVICE_FEE)
    {
        Fee_Cancel();
        memIfStatus = MEMIF_IDLE;
        memIfJobResult = MEMIF_JOB_CANCELLED;
    }
}

/**
 * @brief Get status of memory device
 * @param DeviceIndex Memory device index
 * @return Current status (UNINIT/IDLE/BUSY/BUSY_INTERNAL)
 */
MemIf_StatusType MemIf_GetStatus(uint8 DeviceIndex)
{
    if (DeviceIndex == MEMIF_DEVICE_FEE)
    {
        return Fee_GetStatus();
    }
    
    return MEMIF_UNINIT;
}

/**
 * @brief Get job result
 * @param DeviceIndex Memory device index
 * @return Job result (OK/PENDING/CANCELLED/FAILED/BLOCK_INCONSISTENT/BLOCK_INVALID)
 */
MemIf_JobResultType MemIf_GetJobResult(uint8 DeviceIndex)
{
    if (DeviceIndex == MEMIF_DEVICE_FEE)
    {
        return Fee_GetJobResult();
    }
    
    return MEMIF_JOB_FAILED;
}

/**
 * @brief Invalidate memory block
 * @param DeviceIndex Memory device index
 * @param BlockNumber Block number to invalidate
 * @return E_OK: Invalidation initiated, E_NOT_OK: Failed
 */
Std_ReturnType MemIf_InvalidateBlock(uint8 DeviceIndex, uint16 BlockNumber)
{
    if (DeviceIndex == MEMIF_DEVICE_FEE)
    {
        return Fee_InvalidateBlock(BlockNumber);
    }
    
    return E_NOT_OK;
}

/**
 * @brief Erase immediate data block
 * @param DeviceIndex Memory device index
 * @param BlockNumber Block number to erase
 * @return E_OK: Erase initiated, E_NOT_OK: Failed
 */
Std_ReturnType MemIf_EraseImmediateBlock(uint8 DeviceIndex, uint16 BlockNumber)
{
    if (DeviceIndex == MEMIF_DEVICE_FEE)
    {
        return Fee_EraseImmediateBlock(BlockNumber);
    }
    
    return E_NOT_OK;
}

/**
 * @brief Main function - process memory operations
 * @details Called cyclically from main loop or scheduler
 */
void MemIf_MainFunction(void)
{
    /* Process Fee driver */
    Fee_MainFunction();
    
    /* Update MemIf status based on Fee status */
    memIfStatus = Fee_GetStatus();
    memIfJobResult = Fee_GetJobResult();
}
