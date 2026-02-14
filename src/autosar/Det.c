/**
 * @file Det.c
 * @brief Development Error Tracer Implementation (Stub)
 * @version 1.0
 */

#include "Det.h"
#include <stdio.h>

/**
 * @brief Report development error
 * @param ModuleId Module ID
 * @param InstanceId Instance ID
 * @param ApiId API ID
 * @param ErrorId Error ID
 * @return E_OK always
 */
Std_ReturnType Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT == STD_ON)
    printf("[DET Error] Module=%u, Instance=%u, API=%u, Error=%u\n", 
           ModuleId, InstanceId, ApiId, ErrorId);
#else
    (void)ModuleId;
    (void)InstanceId;
    (void)ApiId;
    (void)ErrorId;
#endif
    return E_OK;
}
