/**
 * @file Can.h
 * @brief AUTOSAR CAN Driver Header
 * @version 4.3.1
 * @date 2025
 * 
 * AUTOSAR CAN driver interface definitions
 */

#ifndef CAN_H
#define CAN_H

#include "Std_Types.h"

/* API macros */
#ifndef STD_TYPES_API  
#define STD_TYPES_API
#endif

/* CAN Hardware Object Types */
typedef enum {
    CAN_HOH_TYPE_RECEIVE = 0U,
    CAN_HOH_TYPE_TRANSMIT = 1U
} Can_HwHandleType;

typedef uint8 Can_ControllerStateType;
typedef uint16 Can_HwObjectType;
typedef uint32 Can_IdType;

/* CAN PDU type */
typedef struct {
    Can_IdType id;
    uint8 length;
    uint8 sdu[8];
} Can_PduType;

/* CAN Hardware Object Configuration */
typedef struct {
    Can_HwObjectType CanObjectId;
    Can_HwHandleType CanObjectType;
    Can_IdType CanIdValue;
    uint8 CanIdMask;
    uint8 CanObjectCount;
} Can_HwObjectConfigType;

/* Function prototypes */
STD_TYPES_API void Can_Init(const void* Config);
STD_TYPES_API Std_ReturnType Can_SetControllerMode(uint8 Controller, Can_ControllerStateType Transition);
STD_TYPES_API Std_ReturnType Can_Write(Can_HwObjectType Hth, const Can_PduType* PduInfo);

#endif /* CAN_H */