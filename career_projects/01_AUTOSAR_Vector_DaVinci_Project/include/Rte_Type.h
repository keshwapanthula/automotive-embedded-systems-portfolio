/**
 * @file Rte_Type.h
 * @brief AUTOSAR RTE Type Definitions
 * @version 4.3.1
 * @date 2025
 * 
 * RTE-specific type definitions for AUTOSAR applications
 */

#ifndef RTE_TYPE_H
#define RTE_TYPE_H

#include "Std_Types.h"

/* API macros */
#define STD_TYPES_API

/* RTE data types */
typedef uint8 Rte_DT_ModeType;
typedef uint16 Rte_DT_EngineSpeedType;
typedef uint8 Rte_DT_ThrottlePositionType;
typedef uint16 Rte_DT_TorqueType;

typedef struct {
    uint16 speed;
    uint8 temperature;
    uint8 load;
    boolean fault_status;
} Rte_DT_EngineDataType;

typedef struct {
    uint16 pressure;
    uint8 temperature;
    boolean sensor_valid;
} Rte_DT_SensorDataType;

/* Application data pointer types */
#define RTE_APPL_DATA

#endif /* RTE_TYPE_H */