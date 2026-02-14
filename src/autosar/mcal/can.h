/**
 * @file can.h  
 * @brief AUTOSAR CAN Driver Interface
 * @details MCAL CAN driver for automotive communication networks
 * @version 1.0
 * @author Embedded Systems Engineer
 * @date 2026
 * 
 * @note Demonstrates CAN communication for EV powertrain systems
 */

#ifndef CAN_H
#define CAN_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
*                                      DEFINES AND MACROS  
==================================================================================================*/
#define CAN_VENDOR_ID                   43U
#define CAN_MODULE_ID                   80U
#define CAN_INSTANCE_ID                 0U

/* CAN Service IDs */
#define CAN_INIT_ID                     0x00U
#define CAN_GET_VERSION_INFO_ID         0x07U
#define CAN_INIT_CONTROLLER_ID          0x02U
#define CAN_SET_CONTROLLER_MODE_ID      0x03U
#define CAN_DISABLE_CONTROLLER_INTERRUPTS_ID 0x04U
#define CAN_ENABLE_CONTROLLER_INTERRUPTS_ID  0x05U
#define CAN_WRITE_ID                    0x06U
#define CAN_GET_CONTROLLER_ERROR_STATE_ID    0x11U
#define CAN_GET_CONTROLLER_MODE_ID      0x12U

/* CAN Development Error Codes */
#define CAN_E_PARAM_POINTER             0x01U
#define CAN_E_PARAM_HANDLE              0x02U
#define CAN_E_PARAM_DLC                 0x03U
#define CAN_E_PARAM_CONTROLLER          0x04U
#define CAN_E_UNINIT                    0x05U
#define CAN_E_TRANSITION                0x06U
#define CAN_E_PARAM_BAUDRATE            0x07U
#define CAN_E_ICOM_CONFIG_INVALID       0x08U
#define CAN_E_INIT_FAILED               0x09U

/* EV-specific CAN message IDs */
#define CAN_MSG_BATTERY_STATUS          0x101U
#define CAN_MSG_MOTOR_CONTROL           0x102U  
#define CAN_MSG_INVERTER_STATUS         0x103U
#define CAN_MSG_VEHICLE_SPEED           0x104U
#define CAN_MSG_CHARGING_STATUS         0x105U
#define CAN_MSG_THERMAL_MANAGEMENT      0x106U

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum
{
    CAN_T_START = 0U,
    CAN_T_STOP = 1U,
    CAN_T_SLEEP = 2U,
    CAN_T_WAKEUP = 3U
} Can_StateTransitionType;

typedef enum  
{
    CAN_CS_UNINIT = 0U,
    CAN_CS_STOPPED = 1U,
    CAN_CS_STARTED = 2U,
    CAN_CS_SLEEP = 3U
} Can_ControllerStateType;

typedef enum
{
    CAN_ERRORSTATE_ACTIVE = 0U,
    CAN_ERRORSTATE_PASSIVE = 1U,
    CAN_ERRORSTATE_BUSOFF = 2U
} Can_ErrorStateType;

typedef enum
{
    CAN_OK = 0U,
    CAN_NOT_OK = 1U,
    CAN_BUSY = 2U
} Can_ReturnType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef uint8 Can_HwHandleType;
typedef uint16 Can_IdType; 
typedef uint8 Can_HwObjectType;

typedef struct
{
    Can_IdType CanId;
    uint8 CanDlc;
    uint8 CanSdu[8U];
} Can_PduType;

typedef struct
{
    Can_HwHandleType CanObjectId;
    Can_IdType CanIdValue;
    Can_IdType CanIdMask;
    Can_HwObjectType CanObjectType;
} Can_HwObjectConfigType;

typedef struct
{
    uint8 CanControllerId;
    Can_HwObjectConfigType* CanHwObjectConfig;
    uint32 CanControllerBaudRate;
    boolean CanControllerActivation;
} Can_ControllerConfigType;

typedef struct
{
    const Can_ControllerConfigType* CanController;
    uint8 CanMaxControllers;
} Can_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern const Can_ConfigType Can_Config;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initializes the CAN driver
 * @param[in] Config Pointer to driver configuration
 * @return None
 */
void Can_Init(const Can_ConfigType* Config);

/**
 * @brief Initializes the CAN controller
 * @param[in] Controller CAN controller ID
 * @param[in] Config Pointer to controller configuration  
 * @return None
 */
void Can_InitController(uint8 Controller, const Can_ControllerConfigType* Config);

/**
 * @brief Sets the controller mode
 * @param[in] Controller CAN controller ID
 * @param[in] Transition Requested state transition
 * @return Can_ReturnType Success/failure of operation
 */
Can_ReturnType Can_SetControllerMode(uint8 Controller, Can_StateTransitionType Transition);

/**
 * @brief Disables all interrupts for the given controller
 * @param[in] Controller CAN controller ID
 * @return None
 */
void Can_DisableControllerInterrupts(uint8 Controller);

/**
 * @brief Enables all interrupts for the given controller  
 * @param[in] Controller CAN controller ID
 * @return None
 */
void Can_EnableControllerInterrupts(uint8 Controller);

/**
 * @brief Transmits a CAN message
 * @param[in] Hth Hardware transmit handle
 * @param[in] PduInfo Pointer to PDU containing ID, DLC and data
 * @return Can_ReturnType Success/failure of transmission request
 */
Can_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType* PduInfo);

/**
 * @brief Returns the error state of the controller
 * @param[in] ControllerId CAN controller ID
 * @param[out] ErrorStatePtr Pointer to store error state
 * @return Std_ReturnType Success/failure of operation
 */
Std_ReturnType Can_GetControllerErrorState(uint8 ControllerId, Can_ErrorStateType* ErrorStatePtr);

/**
 * @brief Returns the mode of the controller
 * @param[in] Controller CAN controller ID
 * @param[out] ControllerModePtr Pointer to store controller mode
 * @return Std_ReturnType Success/failure of operation  
 */
Std_ReturnType Can_GetControllerMode(uint8 Controller, Can_ControllerStateType* ControllerModePtr);

/**
 * @brief Main function for polling mode operation
 * @return None
 */
void Can_MainFunction_Write(void);

/**
 * @brief Main function for polling mode operation  
 * @return None
 */
void Can_MainFunction_Read(void);

/**
 * @brief Main function for bus-off polling
 * @return None
 */
void Can_MainFunction_BusOff(void);

/**
 * @brief Main function for error polling
 * @return None
 */
void Can_MainFunction_Error(void);

/**
 * @brief Main function for mode transitions
 * @return None
 */
void Can_MainFunction_Mode(void);

#endif /* CAN_H */