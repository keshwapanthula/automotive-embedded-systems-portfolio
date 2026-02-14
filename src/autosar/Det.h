/**
 * @file Det.h
 * @brief Development Error Tracer Interface
 * @version 1.0  
 */

#ifndef DET_H
#define DET_H

#include "Std_Types.h"

/* DET Error Codes */
#define DET_E_PARAM_POINTER    0x01U
#define DET_E_PARAM_CONFIG     0x02U
#define DET_E_PARAM_DATA       0x03U

Std_ReturnType Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId);

#endif /* DET_H */