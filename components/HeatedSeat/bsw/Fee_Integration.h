/**
 * @file Fee_Integration.h
 * @brief Flash EEPROM Emulation Header for Heated Seat Component
 */

#ifndef FEE_INTEGRATION_H
#define FEE_INTEGRATION_H

#include "Std_Types.h"

/* Fee Configuration Type */
typedef struct {
    uint16 numberOfBlocks;
    uint32 virtualPageSize;
} Fee_ConfigType;

/* External Fee configuration */
extern const Fee_ConfigType Fee_Config;

/**
 * @brief Fee main function - process pending jobs
 */
void Fee_MainFunction(void);

#endif /* FEE_INTEGRATION_H */
