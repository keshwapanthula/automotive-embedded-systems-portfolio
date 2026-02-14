/**
 * @file SafetyMonitor.h
 * @brief Safety Monitor Interface
 * @version 1.0
 */

#ifndef SAFETYMONITOR_H
#define SAFETYMONITOR_H

#include "Std_Types.h"

typedef struct
{
    uint8 SafetyState;
    uint8 ActiveFault;
    uint8 FaultCount;
    boolean SafeShutdownActive;
    boolean WatchdogActive;
    uint32 LastFaultTimestamp;
} SafetyStatusType;

void SafetyMonitor_Init(void);
void SafetyMonitor_MainFunction(void);
Std_ReturnType SafetyMonitor_GetStatus(SafetyStatusType* SafetyStatus);
Std_ReturnType SafetyMonitor_SelfTest(void);

#endif /* SAFETYMONITOR_H */