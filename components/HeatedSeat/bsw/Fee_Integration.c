/**
 * @file Fee_Integration.c
 * @brief Flash EEPROM Emulation (Fee) for Heated Seat Component
 * @details Emulates EEPROM in Flash memory for non-volatile data storage
 * 
 * Flash Organization:
 * - Sector 0: Active data blocks
 * - Sector 1: Backup/swap sector for wear leveling
 * 
 * Block Layout:
 * - Block 1: Left seat heating level (1 byte)
 * - Block 2: Right seat heating level (1 byte)
 * - Block 3: User preferences (4 bytes)
 */

#include "Fee.h"
#include "Fee_Integration.h"
#include "Fls.h"

/* Fee Configuration */
#define FEE_VIRTUAL_PAGE_SIZE           8U      /* 8 bytes per page */
#define FEE_NUMBER_OF_BLOCKS            3U      /* 3 NvM blocks */
#define FEE_BLOCK_OVERHEAD              8U      /* Header overhead per block */

/* Flash sector configuration */
#define FEE_SECTOR_SIZE                 0x20000U    /* 128KB per sector */
#define FEE_SECTOR_0_START_ADDR         0x08080000U /* Flash sector 10 */
#define FEE_SECTOR_1_START_ADDR         0x080A0000U /* Flash sector 11 */

/* Block configuration */
typedef struct {
    uint16 blockNumber;
    uint16 blockSize;
    boolean immediateData;
    uint8 numberOfWriteCycles;
} Fee_BlockConfig_t;

static const Fee_BlockConfig_t feeBlockConfig[FEE_NUMBER_OF_BLOCKS] = {
    { 1, 1, FALSE, 100 },  /* Left heating level */
    { 2, 1, FALSE, 100 },  /* Right heating level */
    { 3, 4, FALSE, 50  }   /* User preferences */
};

/* Fee State Machine */
typedef enum {
    FEE_STATE_UNINIT,
    FEE_STATE_IDLE,
    FEE_STATE_READING,
    FEE_STATE_WRITING,
    FEE_STATE_ERASING,
    FEE_STATE_INVALIDATING
} Fee_StateType;

static Fee_StateType feeState = FEE_STATE_UNINIT;
static MemIf_JobResultType feeJobResult = MEMIF_JOB_OK;
static MemIf_ModeType feeMode = MEMIF_MODE_SLOW;

/* Current job information */
static uint16 currentBlockNumber = 0U;
static uint16 currentBlockOffset = 0U;
static uint8 *currentDataPtr = NULL;
static uint16 currentLength = 0U;

/* Block validity tracking */
static boolean blockValid[FEE_NUMBER_OF_BLOCKS] = { FALSE, FALSE, FALSE };

/**
 * @brief Initialize Fee module
 * @param ConfigPtr Pointer to Fee configuration
 */
void Fee_Init(const Fee_ConfigType *ConfigPtr)
{
    (void)ConfigPtr;  /* Configuration is static */
    
    /* Initialize Flash driver */
    Fls_Init(&Fls_Config);
    
    /* Mark all blocks as invalid initially */
    for (uint8 i = 0; i < FEE_NUMBER_OF_BLOCKS; i++)
    {
        blockValid[i] = FALSE;
    }
    
    /* Set Fee to idle state */
    feeState = FEE_STATE_IDLE;
    feeJobResult = MEMIF_JOB_OK;
    feeMode = MEMIF_MODE_SLOW;
}

/**
 * @brief Set Fee operating mode
 * @param Mode Requested mode (SLOW/FAST)
 */
void Fee_SetMode(MemIf_ModeType Mode)
{
    feeMode = Mode;
    /* Adjust Flash access timing based on mode */
}

/**
 * @brief Read data from Fee block
 * @param BlockNumber Block number to read
 * @param BlockOffset Offset within block
 * @param DataBufferPtr Pointer to destination buffer
 * @param Length Number of bytes to read
 * @return E_OK: Read initiated, E_NOT_OK: Failed
 */
Std_ReturnType Fee_Read(uint16 BlockNumber, uint16 BlockOffset, 
                        uint8 *DataBufferPtr, uint16 Length)
{
    /* Validate parameters */
    if (BlockNumber == 0 || BlockNumber > FEE_NUMBER_OF_BLOCKS)
    {
        return E_NOT_OK;
    }
    
    if (feeState != FEE_STATE_IDLE)
    {
        return E_NOT_OK;
    }
    
    /* Store job parameters */
    currentBlockNumber = BlockNumber;
    currentBlockOffset = BlockOffset;
    currentDataPtr = DataBufferPtr;
    currentLength = Length;
    
    /* Calculate Flash address for block */
    uint32 flashAddr = FEE_SECTOR_0_START_ADDR + 
                       ((BlockNumber - 1) * (FEE_VIRTUAL_PAGE_SIZE + FEE_BLOCK_OVERHEAD)) +
                       FEE_BLOCK_OVERHEAD + BlockOffset;
    
    /* Initiate Flash read */
    Std_ReturnType ret = Fls_Read(flashAddr, DataBufferPtr, Length);
    
    if (ret == E_OK)
    {
        feeState = FEE_STATE_READING;
        feeJobResult = MEMIF_JOB_PENDING;
    }
    else
    {
        feeJobResult = MEMIF_JOB_FAILED;
    }
    
    return ret;
}

/**
 * @brief Write data to Fee block
 * @param BlockNumber Block number to write
 * @param DataBufferPtr Pointer to source buffer
 * @return E_OK: Write initiated, E_NOT_OK: Failed
 */
Std_ReturnType Fee_Write(uint16 BlockNumber, const uint8 *DataBufferPtr)
{
    /* Validate parameters */
    if (BlockNumber == 0 || BlockNumber > FEE_NUMBER_OF_BLOCKS)
    {
        return E_NOT_OK;
    }
    
    if (feeState != FEE_STATE_IDLE)
    {
        return E_NOT_OK;
    }
    
    /* Store job parameters */
    currentBlockNumber = BlockNumber;
    currentDataPtr = (uint8*)DataBufferPtr;
    currentLength = feeBlockConfig[BlockNumber - 1].blockSize;
    
    /* Calculate Flash address for block */
    uint32 flashAddr = FEE_SECTOR_0_START_ADDR + 
                       ((BlockNumber - 1) * (FEE_VIRTUAL_PAGE_SIZE + FEE_BLOCK_OVERHEAD)) +
                       FEE_BLOCK_OVERHEAD;
    
    /* Initiate Flash write */
    Std_ReturnType ret = Fls_Write(flashAddr, DataBufferPtr, currentLength);
    
    if (ret == E_OK)
    {
        feeState = FEE_STATE_WRITING;
        feeJobResult = MEMIF_JOB_PENDING;
    }
    else
    {
        feeJobResult = MEMIF_JOB_FAILED;
    }
    
    return ret;
}

/**
 * @brief Cancel ongoing Fee operation
 */
void Fee_Cancel(void)
{
    Fls_Cancel();
    feeState = FEE_STATE_IDLE;
    feeJobResult = MEMIF_JOB_CANCELLED;
}

/**
 * @brief Get Fee module status
 * @return Current status
 */
MemIf_StatusType Fee_GetStatus(void)
{
    switch (feeState)
    {
        case FEE_STATE_UNINIT:
            return MEMIF_UNINIT;
        case FEE_STATE_IDLE:
            return MEMIF_IDLE;
        default:
            return MEMIF_BUSY;
    }
}

/**
 * @brief Get Fee job result
 * @return Job result
 */
MemIf_JobResultType Fee_GetJobResult(void)
{
    return feeJobResult;
}

/**
 * @brief Invalidate Fee block
 * @param BlockNumber Block to invalidate
 * @return E_OK: Invalidation initiated, E_NOT_OK: Failed
 */
Std_ReturnType Fee_InvalidateBlock(uint16 BlockNumber)
{
    if (BlockNumber == 0 || BlockNumber > FEE_NUMBER_OF_BLOCKS)
    {
        return E_NOT_OK;
    }
    
    if (feeState != FEE_STATE_IDLE)
    {
        return E_NOT_OK;
    }
    
    /* Mark block as invalid */
    blockValid[BlockNumber - 1] = FALSE;
    
    feeState = FEE_STATE_INVALIDATING;
    feeJobResult = MEMIF_JOB_PENDING;
    
    return E_OK;
}

/**
 * @brief Erase immediate block
 * @param BlockNumber Block to erase
 * @return E_OK: Erase initiated, E_NOT_OK: Failed
 */
Std_ReturnType Fee_EraseImmediateBlock(uint16 BlockNumber)
{
    if (BlockNumber == 0 || BlockNumber > FEE_NUMBER_OF_BLOCKS)
    {
        return E_NOT_OK;
    }
    
    if (feeState != FEE_STATE_IDLE)
    {
        return E_NOT_OK;
    }
    
    /* Calculate Flash address for block */
    uint32 flashAddr = FEE_SECTOR_0_START_ADDR + 
                       ((BlockNumber - 1) * (FEE_VIRTUAL_PAGE_SIZE + FEE_BLOCK_OVERHEAD));
    
    /* Erase Flash sector containing the block */
    Std_ReturnType ret = Fls_Erase(flashAddr, FEE_VIRTUAL_PAGE_SIZE + FEE_BLOCK_OVERHEAD);
    
    if (ret == E_OK)
    {
        feeState = FEE_STATE_ERASING;
        feeJobResult = MEMIF_JOB_PENDING;
        blockValid[BlockNumber - 1] = FALSE;
    }
    else
    {
        feeJobResult = MEMIF_JOB_FAILED;
    }
    
    return ret;
}

/**
 * @brief Fee main function - process pending jobs
 * @details Called cyclically to process Flash operations
 */
void Fee_MainFunction(void)
{
    /* Process Flash driver */
    Fls_MainFunction();
    
    /* Check Flash job completion */
    MemIf_JobResultType flsJobResult = Fls_GetJobResult();
    
    switch (feeState)
    {
        case FEE_STATE_READING:
            if (flsJobResult == MEMIF_JOB_OK)
            {
                feeState = FEE_STATE_IDLE;
                feeJobResult = MEMIF_JOB_OK;
                blockValid[currentBlockNumber - 1] = TRUE;
            }
            else if (flsJobResult != MEMIF_JOB_PENDING)
            {
                feeState = FEE_STATE_IDLE;
                feeJobResult = MEMIF_JOB_FAILED;
            }
            break;
            
        case FEE_STATE_WRITING:
            if (flsJobResult == MEMIF_JOB_OK)
            {
                feeState = FEE_STATE_IDLE;
                feeJobResult = MEMIF_JOB_OK;
                blockValid[currentBlockNumber - 1] = TRUE;
            }
            else if (flsJobResult != MEMIF_JOB_PENDING)
            {
                feeState = FEE_STATE_IDLE;
                feeJobResult = MEMIF_JOB_FAILED;
            }
            break;
            
        case FEE_STATE_ERASING:
        case FEE_STATE_INVALIDATING:
            if (flsJobResult == MEMIF_JOB_OK)
            {
                feeState = FEE_STATE_IDLE;
                feeJobResult = MEMIF_JOB_OK;
            }
            else if (flsJobResult != MEMIF_JOB_PENDING)
            {
                feeState = FEE_STATE_IDLE;
                feeJobResult = MEMIF_JOB_FAILED;
            }
            break;
            
        default:
            break;
    }
}
