/**
 * @file Bootloader_Protocol.c
 * @brief UART Bootloader Protocol Handler Implementation
 * @details Implements command reception, parsing, and execution
 */

#include "Bootloader_Protocol.h"
#include "S32K312_Uart.h"
#include "S32K312_Bootloader_Config.h"
#include <stddef.h>

/*==================================================================================================
*                                    INTERNAL MACROS
==================================================================================================*/

#define PROTOCOL_TIMEOUT_MS     (5000U)   /* 5 second timeout for commands */
#define PROTOCOL_MAX_RETRIES    (3U)      /* Maximum retries for failed operations */

/*==================================================================================================
*                                    INTERNAL TYPES
==================================================================================================*/

/** Protocol Frame Structure */
typedef struct {
    uint8 StartByte;
    uint8 Command;
    uint8 Length;
    uint8 Data[256];
    uint8 Checksum;
    uint8 EndByte;
} ProtocolFrame_Type;

/** Bootloader State */
typedef enum {
    BL_STATE_INIT = 0,
    BL_STATE_IDLE,
    BL_STATE_RECEIVING,
    BL_STATE_PROCESSING,
    BL_STATE_RESPONDING
} BootloaderState_Type;

/*==================================================================================================
*                                    INTERNAL VARIABLES
==================================================================================================*/

static BootloaderState_Type BootloaderState = BL_STATE_INIT;
static ProtocolFrame_Type RxFrame;
static ProtocolFrame_Type TxFrame;

/*==================================================================================================
*                                    FLASH PROGRAMMING
==================================================================================================*/

/** FTFC Register Map (Flash Memory Controller) */
typedef struct {
    volatile uint8  FSTAT;      /* Flash Status Register */
    volatile uint8  FCNFG;      /* Flash Configuration Register */
    volatile uint8  FSEC;       /* Flash Security Register */
    volatile uint8  FOPT;       /* Flash Option Register */
    volatile uint8  FCCOB3;     /* Flash Common Command Object */
    volatile uint8  FCCOB2;
    volatile uint8  FCCOB1;
    volatile uint8  FCCOB0;
    volatile uint8  FCCOB7;
    volatile uint8  FCCOB6;
    volatile uint8  FCCOB5;
    volatile uint8  FCCOB4;
    volatile uint8  FCCOBB;
    volatile uint8  FCCOBA;
    volatile uint8  FCCOB9;
    volatile uint8  FCCOB8;
    volatile uint8  FPROT3;     /* Flash Protection Register */
    volatile uint8  FPROT2;
    volatile uint8  FPROT1;
    volatile uint8  FPROT0;
    volatile uint16 Reserved1;
    volatile uint8  FEPROT;     /* EEPROM Protection Register */
    volatile uint8  FDPROT;     /* Data Flash Protection Register */
} FTFC_Type;

#define FTFC ((FTFC_Type*)S32K312_FTFC_BASE)

/* FSTAT Register Bits */
#define FTFC_FSTAT_CCIF_MASK    (0x80U)  /* Command Complete Interrupt Flag */
#define FTFC_FSTAT_RDCOLERR_MASK (0x40U) /* Read Collision Error Flag */
#define FTFC_FSTAT_ACCERR_MASK  (0x20U)  /* Access Error Flag */
#define FTFC_FSTAT_FPVIOL_MASK  (0x10U)  /* Flash Protection Violation Flag */
#define FTFC_FSTAT_MGSTAT0_MASK (0x01U)  /* Memory Controller Command Completion Status */

/* Flash Commands */
#define FTFC_CMD_ERASE_SECTOR   (0x09U)  /* Erase Flash Sector */
#define FTFC_CMD_PROGRAM_PHRASE (0x07U)  /* Program Flash Phrase (8 bytes) */
#define FTFC_CMD_VERIFY_SECTION (0x02U)  /* Verify Flash Section */

/*==================================================================================================
*                                    INTERNAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Calculate simple checksum
 */
static uint8 CalculateChecksum(const uint8* Data, uint16 Length)
{
    uint32 sum = 0;
    uint16 i;
    
    for(i = 0; i < Length; i++) {
        sum += Data[i];
    }
    
    return (uint8)(sum & 0xFFU);
}

/**
 * @brief Wait for flash command completion
 */
static Std_ReturnType Flash_WaitForComplete(void)
{
    uint32 timeout = 0;
    
    while((FTFC->FSTAT & FTFC_FSTAT_CCIF_MASK) == 0) {
        timeout++;
        if(timeout > 1000000UL) {
            return E_NOT_OK;
        }
    }
    
    /* Check for errors */
    if(FTFC->FSTAT & (FTFC_FSTAT_ACCERR_MASK | FTFC_FSTAT_FPVIOL_MASK | FTFC_FSTAT_RDCOLERR_MASK)) {
        /* Clear error flags */
        FTFC->FSTAT = FTFC_FSTAT_ACCERR_MASK | FTFC_FSTAT_FPVIOL_MASK | FTFC_FSTAT_RDCOLERR_MASK;
        return E_NOT_OK;
    }
    
    return E_OK;
}

/**
 * @brief Erase flash sector
 * @param Address Sector start address (must be sector-aligned)
 * @return E_OK if successful
 */
static Std_ReturnType Flash_EraseSector(uint32 Address)
{
    /* Check if previous command completed */
    if(Flash_WaitForComplete() != E_OK) {
        return E_NOT_OK;
    }
    
    /* Clear error flags */
    FTFC->FSTAT = FTFC_FSTAT_ACCERR_MASK | FTFC_FSTAT_FPVIOL_MASK | FTFC_FSTAT_RDCOLERR_MASK;
    
    /* Set up erase command */
    FTFC->FCCOB0 = FTFC_CMD_ERASE_SECTOR;
    FTFC->FCCOB1 = (uint8)((Address >> 16) & 0xFFU);
    FTFC->FCCOB2 = (uint8)((Address >> 8) & 0xFFU);
    FTFC->FCCOB3 = (uint8)(Address & 0xFFU);
    
    /* Launch command */
    FTFC->FSTAT = FTFC_FSTAT_CCIF_MASK;
    
    /* Wait for completion */
    return Flash_WaitForComplete();
}

/**
 * @brief Program 8-byte phrase to flash
 * @param Address Phrase address (must be 8-byte aligned)
 * @param Data Pointer to 8 bytes of data
 * @return E_OK if successful
 */
static Std_ReturnType Flash_ProgramPhrase(uint32 Address, const uint8* Data)
{
    /* Check if previous command completed */
    if(Flash_WaitForComplete() != E_OK) {
        return E_NOT_OK;
    }
    
    /* Clear error flags */
    FTFC->FSTAT = FTFC_FSTAT_ACCERR_MASK | FTFC_FSTAT_FPVIOL_MASK | FTFC_FSTAT_RDCOLERR_MASK;
    
    /* Set up program command */
    FTFC->FCCOB0 = FTFC_CMD_PROGRAM_PHRASE;
    FTFC->FCCOB1 = (uint8)((Address >> 16) & 0xFFU);
    FTFC->FCCOB2 = (uint8)((Address >> 8) & 0xFFU);
    FTFC->FCCOB3 = (uint8)(Address & 0xFFU);
    
    /* Load data (8 bytes) */
    FTFC->FCCOB4 = Data[3];
    FTFC->FCCOB5 = Data[2];
    FTFC->FCCOB6 = Data[1];
    FTFC->FCCOB7 = Data[0];
    FTFC->FCCOB8 = Data[7];
    FTFC->FCCOB9 = Data[6];
    FTFC->FCCOBA = Data[5];
    FTFC->FCCOBB = Data[4];
    
    /* Launch command */
    FTFC->FSTAT = FTFC_FSTAT_CCIF_MASK;
    
    /* Wait for completion */
    return Flash_WaitForComplete();
}

/*==================================================================================================
*                                    PROTOCOL FUNCTIONS
==================================================================================================*/

/**
 * @brief Receive and parse protocol frame
 */
static Std_ReturnType ReceiveFrame(ProtocolFrame_Type* Frame, uint32 TimeoutMs)
{
    uint8 byte;
    uint16 i;
    uint8 calculatedChecksum;
    
    /* Wait for START byte */
    if(S32K312_Uart_ReceiveByte(&byte, TimeoutMs) != E_OK) {
        return E_NOT_OK;
    }
    
    if(byte != BL_FRAME_START_BYTE) {
        return E_NOT_OK;
    }
    
    Frame->StartByte = byte;
    
    /* Receive command */
    if(S32K312_Uart_ReceiveByte(&Frame->Command, TimeoutMs) != E_OK) {
        return E_NOT_OK;
    }
    
    /* Receive length */
    if(S32K312_Uart_ReceiveByte(&Frame->Length, TimeoutMs) != E_OK) {
        return E_NOT_OK;
    }
    
    /* Receive data */
    for(i = 0; i < Frame->Length; i++) {
        if(S32K312_Uart_ReceiveByte(&Frame->Data[i], TimeoutMs) != E_OK) {
            return E_NOT_OK;
        }
    }
    
    /* Receive checksum */
    if(S32K312_Uart_ReceiveByte(&Frame->Checksum, TimeoutMs) != E_OK) {
        return E_NOT_OK;
    }
    
    /* Receive END byte */
    if(S32K312_Uart_ReceiveByte(&byte, TimeoutMs) != E_OK) {
        return E_NOT_OK;
    }
    
    if(byte != BL_FRAME_END_BYTE) {
        return E_NOT_OK;
    }
    
    Frame->EndByte = byte;
    
    /* Verify checksum (command + length + data) */
    calculatedChecksum = Frame->Command + Frame->Length;
    calculatedChecksum += CalculateChecksum(Frame->Data, Frame->Length);
    
    if(calculatedChecksum != Frame->Checksum) {
        return E_NOT_OK;  /* Checksum mismatch */
    }
    
    return E_OK;
}

/**
 * @brief Send protocol response frame
 */
static Std_ReturnType SendResponse(uint8 Command, uint8 Response, const uint8* Data, uint8 DataLength)
{
    uint8 checksum;
    
    /* Send START byte */
    if(S32K312_Uart_SendByte(BL_FRAME_START_BYTE) != E_OK) {
        return E_NOT_OK;
    }
    
    /* Send command */
    if(S32K312_Uart_SendByte(Command) != E_OK) {
        return E_NOT_OK;
    }
    
    /* Send response code */
    if(S32K312_Uart_SendByte(Response) != E_OK) {
        return E_NOT_OK;
    }
    
    /* Send data length */
    if(S32K312_Uart_SendByte(DataLength) != E_OK) {
        return E_NOT_OK;
    }
    
    /* Send data */
    if(DataLength > 0) {
        if(S32K312_Uart_SendBuffer(Data, DataLength) != E_OK) {
            return E_NOT_OK;
        }
    }
    
    /* Calculate and send checksum */
    checksum = Command + Response + DataLength;
    if(DataLength > 0) {
        checksum += CalculateChecksum(Data, DataLength);
    }
    
    if(S32K312_Uart_SendByte(checksum) != E_OK) {
        return E_NOT_OK;
    }
    
    /* Send END byte */
    if(S32K312_Uart_SendByte(BL_FRAME_END_BYTE) != E_OK) {
        return E_NOT_OK;
    }
    
    return E_OK;
}

/**
 * @brief Process bootloader commands
 */
static Std_ReturnType ProcessCommand(ProtocolFrame_Type* Frame)
{
    uint32 address, length, chipId;
    uint32 i, numPhrases;
    uint8 response[8];
    Std_ReturnType result = E_OK;
    
    switch(Frame->Command) {
        case BL_CMD_SYNC:
            /* Synchronization - respond with OK */
            SendResponse(BL_CMD_SYNC, BL_RSP_OK, NULL, 0);
            S32K312_SetLED(TRUE, FALSE, FALSE);  /* Red LED during bootloader */
            break;
            
        case BL_CMD_GET_VERSION:
            /* Send bootloader version */
            response[0] = (uint8)((BL_PROTOCOL_VERSION >> 8) & 0xFFU);
            response[1] = (uint8)(BL_PROTOCOL_VERSION & 0xFFU);
            SendResponse(BL_CMD_GET_VERSION, BL_RSP_OK, response, 2);
            break;
            
        case BL_CMD_GET_ID:
            /* Send chip ID */
            chipId = S32K312_GetChipID();
            response[0] = (uint8)((chipId >> 24) & 0xFFU);
            response[1] = (uint8)((chipId >> 16) & 0xFFU);
            response[2] = (uint8)((chipId >> 8) & 0xFFU);
            response[3] = (uint8)(chipId & 0xFFU);
            SendResponse(BL_CMD_GET_ID, BL_RSP_OK, response, 4);
            break;
            
        case BL_CMD_READ_MEMORY:
            /* Read memory: Data[0-3]=Address, Data[4-5]=Length */
            if(Frame->Length < 6) {
                SendResponse(BL_CMD_READ_MEMORY, BL_RSP_INVALID_SIZE, NULL, 0);
                break;
            }
            
            address = ((uint32)Frame->Data[0] << 24) | ((uint32)Frame->Data[1] << 16) |
                     ((uint32)Frame->Data[2] << 8) | Frame->Data[3];
            length = ((uint32)Frame->Data[4] << 8) | Frame->Data[5];
            
            /* Limit read length to 128 bytes */
            if(length > 128) {
                length = 128;
            }
            
            /* Read from memory */
            SendResponse(BL_CMD_READ_MEMORY, BL_RSP_OK, (const uint8*)address, (uint8)length);
            break;
            
        case BL_CMD_WRITE_MEMORY:
            /* Write memory: Data[0-3]=Address, Data[4...]=Data to write */
            if(Frame->Length < 5) {
                SendResponse(BL_CMD_WRITE_MEMORY, BL_RSP_INVALID_SIZE, NULL, 0);
                break;
            }
            
            address = ((uint32)Frame->Data[0] << 24) | ((uint32)Frame->Data[1] << 16) |
                     ((uint32)Frame->Data[2] << 8) | Frame->Data[3];
            length = Frame->Length - 4;
            
            /* Validate address range */
            if((address < S32K312_APP_START_ADDR) || 
               (address >= (S32K312_APP_START_ADDR + S32K312_APP_SIZE))) {
                SendResponse(BL_CMD_WRITE_MEMORY, BL_RSP_INVALID_ADDR, NULL, 0);
                break;
            }
            
            /* Program flash in 8-byte phrases */
            numPhrases = (length + 7) / 8;  /* Round up */
            
            for(i = 0; i < numPhrases; i++) {
                uint8 phraseData[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
                uint32 phraseAddr = address + (i * 8);
                uint8 remainingBytes = (uint8)((length > 8) ? 8 : length);
                
                /* Copy data to phrase buffer */
                for(uint8 j = 0; j < remainingBytes; j++) {
                    phraseData[j] = Frame->Data[4 + (i * 8) + j];
                }
                
                /* Program phrase */
                if(Flash_ProgramPhrase(phraseAddr, phraseData) != E_OK) {
                    SendResponse(BL_CMD_WRITE_MEMORY, BL_RSP_FLASH_ERROR, NULL, 0);
                    result = E_NOT_OK;
                    break;
                }
                
                length -= remainingBytes;
            }
            
            if(result == E_OK) {
                SendResponse(BL_CMD_WRITE_MEMORY, BL_RSP_OK, NULL, 0);
            }
            break;
            
        case BL_CMD_ERASE_SECTOR:
            /* Erase flash sector: Data[0-3]=Sector Address */
            if(Frame->Length < 4) {
                SendResponse(BL_CMD_ERASE_SECTOR, BL_RSP_INVALID_SIZE, NULL, 0);
                break;
            }
            
            address = ((uint32)Frame->Data[0] << 24) | ((uint32)Frame->Data[1] << 16) |
                     ((uint32)Frame->Data[2] << 8) | Frame->Data[3];
            
            /* Validate address */
            if((address < S32K312_APP_START_ADDR) || 
               (address >= (S32K312_APP_START_ADDR + S32K312_APP_SIZE))) {
                SendResponse(BL_CMD_ERASE_SECTOR, BL_RSP_INVALID_ADDR, NULL, 0);
                break;
            }
            
            /* Erase sector */
            if(Flash_EraseSector(address) == E_OK) {
                SendResponse(BL_CMD_ERASE_SECTOR, BL_RSP_OK, NULL, 0);
            } else {
                SendResponse(BL_CMD_ERASE_SECTOR, BL_RSP_FLASH_ERROR, NULL, 0);
            }
            break;
            
        case BL_CMD_ERASE_APP:
            /* Erase entire application region */
            S32K312_SetLED(TRUE, FALSE, TRUE);  /* Purple during erase */
            
            /* Erase all sectors in application region */
            for(address = S32K312_APP_START_ADDR; 
                address < (S32K312_APP_START_ADDR + S32K312_APP_SIZE); 
                address += S32K312_SECTOR_SIZE) {
                
                if(Flash_EraseSector(address) != E_OK) {
                    SendResponse(BL_CMD_ERASE_APP, BL_RSP_FLASH_ERROR, NULL, 0);
                    S32K312_SetLED(TRUE, FALSE, FALSE);  /* Back to red */
                    result = E_NOT_OK;
                    break;
                }
            }
            
            if(result == E_OK) {
                SendResponse(BL_CMD_ERASE_APP, BL_RSP_OK, NULL, 0);
                S32K312_SetLED(TRUE, FALSE, FALSE);  /* Back to red */
            }
            break;
            
        case BL_CMD_JUMP_TO_APP:
            /* Jump to application */
            SendResponse(BL_CMD_JUMP_TO_APP, BL_RSP_OK, NULL, 0);
            
            /* Small delay to ensure response is sent */
            for(volatile uint32 delay = 0; delay < 100000; delay++);
            
            /* Jump to application */
            Bootloader_JumpToApplication();
            break;
            
        case BL_CMD_GET_STATUS:
            /* Get bootloader status */
            response[0] = (uint8)BootloaderState;
            SendResponse(BL_CMD_GET_STATUS, BL_RSP_OK, response, 1);
            break;
            
        case BL_CMD_RESET:
            /* System reset */
            SendResponse(BL_CMD_RESET, BL_RSP_OK, NULL, 0);
            
            /* Small delay */
            for(volatile uint32 delay = 0; delay < 100000; delay++);
            
            /* Trigger software reset via AIRCR */
            *((volatile uint32*)0xE000ED0CUL) = 0x05FA0004UL;
            break;
            
        default:
            /* Unknown command */
            SendResponse(Frame->Command, BL_RSP_INVALID_CMD, NULL, 0);
            break;
    }
    
    return result;
}

/*==================================================================================================
*                                    PUBLIC FUNCTIONS
==================================================================================================*/

void Bootloader_Protocol_Init(void)
{
    BootloaderState = BL_STATE_IDLE;
}

Std_ReturnType Bootloader_Protocol_ProcessCommands(void)
{
    Std_ReturnType result;
    
    while(1) {
        /* Set LED to indicate waiting for command */
        S32K312_SetLED(TRUE, FALSE, FALSE);  /* Red = bootloader mode */
        
        /* Wait for command frame */
        result = ReceiveFrame(&RxFrame, PROTOCOL_TIMEOUT_MS);
        
        if(result == E_OK) {
            /* Process command */
            BootloaderState = BL_STATE_PROCESSING;
            result = ProcessCommand(&RxFrame);
            BootloaderState = BL_STATE_IDLE;
        }
        
        /* Check if we should exit bootloader mode */
        /* (This would be called by JUMP_TO_APP command) */
    }
    
    return E_OK;
}

void Bootloader_JumpToApplication(void)
{
    uint32 appStackPtr;
    uint32 appResetHandler;
    void (*AppResetHandler)(void);
    
    /* Check if application is valid (stack pointer should be in RAM range) */
    appStackPtr = *((volatile uint32*)S32K312_APP_START_ADDR);
    
    if((appStackPtr >= 0x20000000UL) && (appStackPtr <= 0x2000FFFFUL)) {
        /* Get application reset handler */
        appResetHandler = *((volatile uint32*)(S32K312_APP_START_ADDR + 4));
        
        /* Deinitialize UART */
        S32K312_Uart_DeInit();
        
        /* Set LED to green (application mode) */
        S32K312_SetLED(FALSE, TRUE, FALSE);
        
        /* Relocate vector table to application */
        *((volatile uint32*)0xE000ED08UL) = S32K312_APP_START_ADDR;
        
        /* Set main stack pointer */
        __asm volatile("MSR msp, %0" : : "r" (appStackPtr));
        
        /* Jump to application */
        AppResetHandler = (void(*)(void))appResetHandler;
        AppResetHandler();
    }
    
    /* If we get here, application is invalid */
    /* Stay in bootloader mode */
    S32K312_SetLED(TRUE, TRUE, FALSE);  /* Yellow = invalid app */
}
