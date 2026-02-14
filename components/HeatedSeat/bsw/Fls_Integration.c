/**
 * @file Fls_Integration.c
 * @brief Flash Driver (MCAL) Integration for Heated Seat Component
 * @details Low-level Flash memory driver for internal MCU Flash
 * 
 * Flash Configuration:
 * - Device: STM32F4 internal Flash (example)
 * - Sector size: 128KB
 * - Programming: Page mode (8 bytes)
 * - Erase: Sector erase
 */

#include "Fls.h"
#include "Fls_Integration.h"

/* Flash Hardware Registers (example for STM32F4) */
#define FLASH_BASE_ADDR             0x40023C00U
#define FLASH_KEYR                  (*(volatile uint32*)(FLASH_BASE_ADDR + 0x04))
#define FLASH_SR                    (*(volatile uint32*)(FLASH_BASE_ADDR + 0x0C))
#define FLASH_CR                    (*(volatile uint32*)(FLASH_BASE_ADDR + 0x10))

/* Flash Control Register Bits */
#define FLASH_CR_PG                 (1U << 0)   /* Programming */
#define FLASH_CR_SER                (1U << 1)   /* Sector Erase */
#define FLASH_CR_STRT               (1U << 16)  /* Start */
#define FLASH_CR_LOCK               (1U << 31)  /* Lock */

/* Flash Status Register Bits */
#define FLASH_SR_BSY                (1U << 16)  /* Busy */
#define FLASH_SR_EOP                (1U << 0)   /* End of Operation */

/* Flash Unlock Keys */
#define FLASH_KEY1                  0x45670123U
#define FLASH_KEY2                  0xCDEF89ABU

/* Flash State Machine */
typedef enum {
    FLS_STATE_UNINIT,
    FLS_STATE_IDLE,
    FLS_STATE_READ,
    FLS_STATE_WRITE,
    FLS_STATE_ERASE,
    FLS_STATE_COMPARE
} Fls_StateType;

static Fls_StateType flsState = FLS_STATE_UNINIT;
static MemIf_JobResultType flsJobResult = MEMIF_JOB_OK;

/* Current job parameters */
static uint32 currentSourceAddr = 0U;
static uint8 *currentTargetPtr = NULL;
static uint32 currentLength = 0U;
static uint32 currentBytesProcessed = 0U;

/* Flash configuration */
const Fls_ConfigType Fls_Config = {
    .maxReadFastMode = 256U,
    .maxReadNormalMode = 32U,
    .maxWriteFastMode = 32U,
    .maxWriteNormalMode = 8U
};

/**
 * @brief Unlock Flash for programming/erase
 */
static void Fls_Unlock(void)
{
    FLASH_KEYR = FLASH_KEY1;
    FLASH_KEYR = FLASH_KEY2;
}

/**
 * @brief Lock Flash after programming/erase
 */
static void Fls_Lock(void)
{
    FLASH_CR |= FLASH_CR_LOCK;
}

/**
 * @brief Initialize Flash driver
 * @param ConfigPtr Pointer to Flash configuration
 */
void Fls_Init(const Fls_ConfigType *ConfigPtr)
{
    (void)ConfigPtr;
    
    /* Ensure Flash is locked */
    Fls_Lock();
    
    /* Set state to idle */
    flsState = FLS_STATE_IDLE;
    flsJobResult = MEMIF_JOB_OK;
}

/**
 * @brief Read from Flash memory
 * @param SourceAddress Flash address to read from
 * @param TargetAddressPtr Pointer to destination buffer
 * @param Length Number of bytes to read
 * @return E_OK: Read initiated, E_NOT_OK: Failed
 */
Std_ReturnType Fls_Read(Fls_AddressType SourceAddress, uint8 *TargetAddressPtr, 
                        Fls_LengthType Length)
{
    if (flsState != FLS_STATE_IDLE)
    {
        return E_NOT_OK;
    }
    
    /* Store job parameters */
    currentSourceAddr = SourceAddress;
    currentTargetPtr = TargetAddressPtr;
    currentLength = Length;
    currentBytesProcessed = 0U;
    
    /* Set state to reading */
    flsState = FLS_STATE_READ;
    flsJobResult = MEMIF_JOB_PENDING;
    
    return E_OK;
}

/**
 * @brief Write to Flash memory
 * @param TargetAddress Flash address to write to
 * @param SourceAddressPtr Pointer to source data
 * @param Length Number of bytes to write
 * @return E_OK: Write initiated, E_NOT_OK: Failed
 */
Std_ReturnType Fls_Write(Fls_AddressType TargetAddress, const uint8 *SourceAddressPtr, 
                         Fls_LengthType Length)
{
    if (flsState != FLS_STATE_IDLE)
    {
        return E_NOT_OK;
    }
    
    /* Store job parameters */
    currentSourceAddr = TargetAddress;
    currentTargetPtr = (uint8*)SourceAddressPtr;
    currentLength = Length;
    currentBytesProcessed = 0U;
    
    /* Unlock Flash */
    Fls_Unlock();
    
    /* Set state to writing */
    flsState = FLS_STATE_WRITE;
    flsJobResult = MEMIF_JOB_PENDING;
    
    return E_OK;
}

/**
 * @brief Erase Flash sector
 * @param TargetAddress Flash address of sector to erase
 * @param Length Number of bytes to erase
 * @return E_OK: Erase initiated, E_NOT_OK: Failed
 */
Std_ReturnType Fls_Erase(Fls_AddressType TargetAddress, Fls_LengthType Length)
{
    if (flsState != FLS_STATE_IDLE)
    {
        return E_NOT_OK;
    }
    
    /* Store job parameters */
    currentSourceAddr = TargetAddress;
    currentLength = Length;
    currentBytesProcessed = 0U;
    
    /* Unlock Flash */
    Fls_Unlock();
    
    /* Set state to erasing */
    flsState = FLS_STATE_ERASE;
    flsJobResult = MEMIF_JOB_PENDING;
    
    return E_OK;
}

/**
 * @brief Cancel ongoing Flash operation
 */
void Fls_Cancel(void)
{
    /* Lock Flash */
    Fls_Lock();
    
    /* Reset state */
    flsState = FLS_STATE_IDLE;
    flsJobResult = MEMIF_JOB_CANCELLED;
}

/**
 * @brief Get Flash driver status
 * @return Current status
 */
MemIf_StatusType Fls_GetStatus(void)
{
    switch (flsState)
    {
        case FLS_STATE_UNINIT:
            return MEMIF_UNINIT;
        case FLS_STATE_IDLE:
            return MEMIF_IDLE;
        default:
            return MEMIF_BUSY;
    }
}

/**
 * @brief Get Flash job result
 * @return Job result
 */
MemIf_JobResultType Fls_GetJobResult(void)
{
    return flsJobResult;
}

/**
 * @brief Flash main function - process pending jobs
 * @details Called cyclically to process Flash operations
 */
void Fls_MainFunction(void)
{
    uint32 bytesToProcess;
    uint32 flashAddr;
    
    switch (flsState)
    {
        case FLS_STATE_READ:
            /* Process read operation (chunk-wise for large reads) */
            bytesToProcess = (currentLength - currentBytesProcessed > 32U) ? 
                             32U : (currentLength - currentBytesProcessed);
            
            /* Direct memory copy from Flash */
            flashAddr = currentSourceAddr + currentBytesProcessed;
            for (uint32 i = 0; i < bytesToProcess; i++)
            {
                currentTargetPtr[currentBytesProcessed + i] = 
                    *((volatile uint8*)(flashAddr + i));
            }
            
            currentBytesProcessed += bytesToProcess;
            
            if (currentBytesProcessed >= currentLength)
            {
                flsState = FLS_STATE_IDLE;
                flsJobResult = MEMIF_JOB_OK;
            }
            break;
            
        case FLS_STATE_WRITE:
            /* Check if Flash is busy */
            if (FLASH_SR & FLASH_SR_BSY)
            {
                /* Still busy, wait */
                break;
            }
            
            /* Process write operation (8 bytes at a time) */
            if (currentBytesProcessed < currentLength)
            {
                /* Enable programming */
                FLASH_CR |= FLASH_CR_PG;
                
                /* Write data (example: 32-bit word) */
                flashAddr = currentSourceAddr + currentBytesProcessed;
                *((volatile uint32*)flashAddr) = 
                    *((uint32*)(&currentTargetPtr[currentBytesProcessed]));
                
                currentBytesProcessed += 4U;
            }
            else
            {
                /* Write complete */
                FLASH_CR &= ~FLASH_CR_PG;
                Fls_Lock();
                flsState = FLS_STATE_IDLE;
                flsJobResult = MEMIF_JOB_OK;
            }
            break;
            
        case FLS_STATE_ERASE:
            /* Check if Flash is busy */
            if (FLASH_SR & FLASH_SR_BSY)
            {
                /* Still busy, wait */
                break;
            }
            
            if (currentBytesProcessed == 0U)
            {
                /* Start sector erase */
                FLASH_CR |= FLASH_CR_SER;
                FLASH_CR |= FLASH_CR_STRT;
                currentBytesProcessed = 1U;
            }
            else if (FLASH_SR & FLASH_SR_EOP)
            {
                /* Erase complete */
                FLASH_CR &= ~FLASH_CR_SER;
                Fls_Lock();
                flsState = FLS_STATE_IDLE;
                flsJobResult = MEMIF_JOB_OK;
            }
            break;
            
        default:
            break;
    }
}
