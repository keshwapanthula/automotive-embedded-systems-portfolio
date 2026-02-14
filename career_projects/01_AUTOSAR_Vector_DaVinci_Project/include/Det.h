/**
 * @file Det.h
 * @brief AUTOSAR Development Error Tracer
 * @version 4.3.1
 * @date 2025
 * 
 * AUTOSAR Development Error Tracer interface
 */
 
#ifndef DET_H
#define DET_H

#include "Std_Types.h"

/* Development Error Codes */
#define DET_E_API_ID                    0x01U
#define DET_E_PARAM                     0x02U
#define DET_E_PARAM_POINTER             0x03U
#define DET_E_INIT_FAILED              0x04U
#define DET_E_UNINIT                   0x05U

/* Function prototypes */
FUNC(Std_ReturnType, DET_CODE) Det_ReportError(
    VAR(uint16, AUTOMATIC) ModuleId,
    VAR(uint8, AUTOMATIC) InstanceId, 
    VAR(uint8, AUTOMATIC) ApiId,
    VAR(uint8, AUTOMATIC) ErrorId);

FUNC(Std_ReturnType, DET_CODE) Det_ReportRuntimeError(
    VAR(uint16, AUTOMATIC) ModuleId,
    VAR(uint8, AUTOMATIC) InstanceId,
    VAR(uint8, AUTOMATIC) ApiId, 
    VAR(uint8, AUTOMATIC) ErrorId);

FUNC(Std_ReturnType, DET_CODE) Det_ReportTransientError(
    VAR(uint16, AUTOMATIC) ModuleId,
    VAR(uint8, AUTOMATIC) InstanceId,
    VAR(uint8, AUTOMATIC) ApiId,
    VAR(uint8, AUTOMATIC) ErrorId);

/* Macros for DET reporting */
#define DET_CODE

#if (DET_ENABLED == STD_ON)
    #define Det_ReportError(ModuleId, InstanceId, ApiId, ErrorId) \
        ((void)Det_ReportError((ModuleId), (InstanceId), (ApiId), (ErrorId)))
#else
    #define Det_ReportError(ModuleId, InstanceId, ApiId, ErrorId) \
        ((void)0)
#endif

#endif /* DET_H */