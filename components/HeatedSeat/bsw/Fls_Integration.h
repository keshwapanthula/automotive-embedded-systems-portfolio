/**
 * @file Fls_Integration.h
 * @brief Flash Driver Header for Heated Seat Component
 */

#ifndef FLS_INTEGRATION_H
#define FLS_INTEGRATION_H

#include "Std_Types.h"

/* Flash address and length types */
typedef uint32 Fls_AddressType;
typedef uint32 Fls_LengthType;

/* Flash Configuration Type */
typedef struct {
    uint32 maxReadFastMode;
    uint32 maxReadNormalMode;
    uint32 maxWriteFastMode;
    uint32 maxWriteNormalMode;
} Fls_ConfigType;

/* External Flash configuration */
extern const Fls_ConfigType Fls_Config;

/**
 * @brief Flash main function - process pending jobs
 */
void Fls_MainFunction(void);

#endif /* FLS_INTEGRATION_H */
