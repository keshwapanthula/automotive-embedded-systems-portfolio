/**
 * @file MemIf_Integration.h
 * @brief Memory Abstraction Interface Header for Heated Seat Component
 */

#ifndef MEMIF_INTEGRATION_H
#define MEMIF_INTEGRATION_H

#include "Std_Types.h"

/**
 * @brief Initialize MemIf layer
 */
void MemIf_HeatedSeat_Init(void);

/**
 * @brief Main function - process memory operations
 */
void MemIf_MainFunction(void);

#endif /* MEMIF_INTEGRATION_H */
