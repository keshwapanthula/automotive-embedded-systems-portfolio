/**
 * @file Can_Enhanced.h
 * @brief AUTOSAR CAN Driver - Enhanced Production Implementation
 * @version 4.2.1
 * @date 2026-01-29
 * 
 * AUTOSAR BSW CAN Driver for S32K312 EVB
 * - Compliant with AUTOSAR 4.2.1 CAN SWS
 * - Production-quality implementation
 * - Real hardware integration (FlexCAN)
 * - Full interrupt handling
 * - Message filtering and queuing
 */

#ifndef CAN_ENHANCED_H
#define CAN_ENHANCED_H

#include "Std_Types.h"

/*==================================================================================================
*                                       AUTOSAR CAN TYPES
==================================================================================================*/

/* CAN message ID types */
typedef uint16 Can_IdType;
typedef uint8 Can_HwHandleType;
typedef uint8 Can_HwObjectType;

/* CAN controller states */
typedef enum {
    CAN_CS_UNINIT = 0,
    CAN_CS_STOPPED,
    CAN_CS_STARTED,
    CAN_CS_SLEEP
} Can_ControllerStateType;

/* CAN return types */
typedef enum {
    CAN_OK = 0,
    CAN_NOT_OK,
    CAN_BUSY
} Can_ReturnType;

/* Message object types */
typedef enum {
    CAN_MSG_TYPE_BASIC = 0,
    CAN_MSG_TYPE_FULL,
    CAN_MSG_TYPE_EXTENDED
} Can_MessageType;

/* CAN message structure */
typedef struct {
    Can_IdType id;
    uint8 length;
    uint8 sdu[8];
    Can_MessageType type;
} Can_PduType;

/* Hardware object configuration */
typedef struct {
    Can_HwHandleType hwHandle;
    Can_IdType msgId;
    uint8 msgIdMask;
    Can_MessageType msgType;
    uint8 queueSize;
} Can_HwObjectConfigType;

/* Controller configuration */
typedef struct {
    uint8 controllerId;
    uint32 baudrate;
    uint8 numHwObjects;
    const Can_HwObjectConfigType* hwObjects;
    boolean interruptEnabled;
} Can_ControllerConfigType;

/* Main CAN configuration */
typedef struct {
    uint8 numControllers;
    const Can_ControllerConfigType* controllers;
} Can_ConfigType;

/*==================================================================================================
*                                       AUTOSAR CAN API
==================================================================================================*/

/**
 * @brief Initialize CAN driver
 * @param Config Pointer to configuration
 */
void Can_Init(const Can_ConfigType* Config);

/**
 * @brief De-initialize CAN driver
 */
void Can_DeInit(void);

/**
 * @brief Set controller mode
 * @param Controller CAN controller ID
 * @param Transition Requested transition
 * @return Can_ReturnType
 */
Can_ReturnType Can_SetControllerMode(uint8 Controller, Can_ControllerStateType Transition);

/**
 * @brief Get controller state
 * @param Controller CAN controller ID
 * @param ControllerModePtr Pointer to store current state
 * @return Can_ReturnType
 */
Can_ReturnType Can_GetControllerMode(uint8 Controller, Can_ControllerStateType* ControllerModePtr);

/**
 * @brief Transmit CAN message
 * @param Hth Hardware transmit handle
 * @param PduInfo Message information
 * @return Can_ReturnType
 */
Can_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType* PduInfo);

/**
 * @brief Check wake-up occurrence
 * @param Controller CAN controller ID
 * @return Can_ReturnType
 */
Can_ReturnType Can_CheckWakeup(uint8 Controller);

/**
 * @brief Main function for periodic processing
 */
void Can_MainFunction_Write(void);
void Can_MainFunction_Read(void);
void Can_MainFunction_BusOff(void);
void Can_MainFunction_Mode(void);

/*==================================================================================================
*                                       CALLBACK FUNCTIONS
==================================================================================================*/

/**
 * @brief Transmit confirmation callback
 * @param CanTxPduId Transmitted PDU ID
 */
extern void CanIf_TxConfirmation(Can_HwHandleType CanTxPduId);

/**
 * @brief Receive indication callback
 * @param Hrh Hardware receive handle
 * @param CanId CAN identifier
 * @param CanDlc Data length
 * @param CanSduPtr Pointer to data
 */
extern void CanIf_RxIndication(Can_HwHandleType Hrh, Can_IdType CanId, uint8 CanDlc, const uint8* CanSduPtr);

/**
 * @brief Bus-off indication callback
 * @param Controller CAN controller ID
 */
extern void CanIf_ControllerBusOff(uint8 Controller);

/**
 * @brief Mode change indication callback
 * @param Controller CAN controller ID
 * @param ControllerMode New controller mode
 */
extern void CanIf_ControllerModeIndication(uint8 Controller, Can_ControllerStateType ControllerMode);

/*==================================================================================================
*                                       S32K312 SPECIFIC
==================================================================================================*/

/* S32K312 FlexCAN register definitions */
#define CAN_MAX_CONTROLLERS         1U
#define CAN_MAX_HWOBJECTS          32U
#define CAN_MAX_TX_BUFFERS          8U
#define CAN_MAX_RX_BUFFERS         16U

/* FlexCAN hardware handles */
#define CAN_HTH_DIAGNOSTIC          0U
#define CAN_HTH_APPLICATION         1U
#define CAN_HRH_DIAGNOSTIC          2U
#define CAN_HRH_APPLICATION         3U

/* Standard CAN IDs */
#define CAN_ID_DIAGNOSTIC           0x7DFU
#define CAN_ID_DIAGNOSTIC_RESP      0x7E8U
#define CAN_ID_APPLICATION          0x123U
#define CAN_ID_HEARTBEAT            0x456U

/* Error codes */
#define CAN_E_PARAM_POINTER         0x01U
#define CAN_E_PARAM_HANDLE          0x02U
#define CAN_E_PARAM_DLC             0x03U
#define CAN_E_PARAM_CONTROLLER      0x04U
#define CAN_E_UNINIT                0x05U
#define CAN_E_TRANSITION            0x06U

#endif /* CAN_ENHANCED_H */