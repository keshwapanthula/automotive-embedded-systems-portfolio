/**
 * @file Rte.h
 * @brief AUTOSAR Runtime Environment Header
 * @version 4.3.1
 * @date 2025
 * 
 * AUTOSAR RTE interface definitions
 */

#ifndef RTE_H
#define RTE_H

#include "Std_Types.h"
#include "Rte_Type.h"

/* RTE API return codes */
#define RTE_E_OK                    0x00U
#define RTE_E_NOK                   0x01U
#define RTE_E_INVALID               0x02U
#define RTE_E_NO_DATA               0x03U
#define RTE_E_NEVER_RECEIVED        0x04U
#define RTE_E_UNCONNECTED           0x05U
#define RTE_E_IN_EXCLUSIVE_AREA     0x06U
#define RTE_E_TIMEOUT               0x07U

/* RTE modes */
#define RTE_MODE_ENGINE_OFF         0U
#define RTE_MODE_ENGINE_RUNNING     1U
#define RTE_MODE_ENGINE_FAULT       2U

/* Function prototypes */
STD_TYPES_API Std_ReturnType Rte_Call_EngineControl_SetTargetTorque(uint16 torque);
STD_TYPES_API Std_ReturnType Rte_Read_EngineSpeed_Value(P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) value);
STD_TYPES_API Std_ReturnType Rte_Write_ThrottlePosition_Value(uint8 position);
STD_TYPES_API Std_ReturnType Rte_Mode_EngineState_currentMode(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) mode);
STD_TYPES_API Std_ReturnType Rte_IrvWrite_App_EngineRunnable_engineData(Rte_DT_EngineDataType data);
STD_TYPES_API Rte_DT_EngineDataType Rte_IrvRead_App_EngineRunnable_engineData(void);

#endif /* RTE_H */