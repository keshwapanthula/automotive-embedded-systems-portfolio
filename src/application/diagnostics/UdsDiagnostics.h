/**
 * @file UdsDiagnostics.h
 * @brief UDS Diagnostics Interface
 * @version 1.0  
 */

#ifndef UDSDIAGNOSTICS_H
#define UDSDIAGNOSTICS_H

#include "Std_Types.h"

void UdsDiagnostics_Init(void);
uint8 UdsDiagnostics_ProcessRequest(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength);
void UdsDiagnostics_MainFunction(void);

#endif /* UDSDIAGNOSTICS_H */