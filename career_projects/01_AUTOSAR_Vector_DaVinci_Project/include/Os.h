/**
 * @file Os.h
 * @brief AUTOSAR Operating System Header
 * @version 4.3.1
 * @date 2025
 * 
 * AUTOSAR OS interface definitions
 */

#ifndef OS_H
#define OS_H

#include "Std_Types.h"

/* OS API return codes */
#define E_OS_OK                     0x00U
#define E_OS_ACCESS                 0x01U
#define E_OS_CALLEVEL               0x02U
#define E_OS_ID                     0x03U
#define E_OS_LIMIT                  0x04U
#define E_OS_NOFUNC                 0x05U
#define E_OS_RESOURCE               0x06U
#define E_OS_STATE                  0x07U
#define E_OS_VALUE                  0x08U

/* Function prototypes */
void StartOS(void);
void ShutdownOS(void);
void SuspendAllInterrupts(void);
void ResumeAllInterrupts(void);
void DisableAllInterrupts(void);
void EnableAllInterrupts(void);

#endif /* OS_H */