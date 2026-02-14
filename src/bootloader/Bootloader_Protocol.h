/**
 * @file Bootloader_Protocol.h
 * @brief UART Bootloader Protocol Handler Interface
 * @details Defines interface for processing bootloader commands via UART
 */

#ifndef BOOTLOADER_PROTOCOL_H
#define BOOTLOADER_PROTOCOL_H

#include "Std_Types.h"
#include "S32K312_Bootloader_Config.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize bootloader protocol handler
 * @details Sets up protocol state machine and prepares for command reception
 */
void Bootloader_Protocol_Init(void);

/**
 * @brief Main protocol processing function
 * @details Receives and processes bootloader commands in a loop
 * @return E_OK if command processed successfully, E_NOT_OK otherwise
 */
Std_ReturnType Bootloader_Protocol_ProcessCommands(void);

/**
 * @brief Jump to application code
 * @details Performs vector table relocation and jumps to application
 */
void Bootloader_JumpToApplication(void);

#endif /* BOOTLOADER_PROTOCOL_H */
