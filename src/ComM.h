/**
 * @file ComM.h
 * @brief AUTOSAR Communication Manager - Production Implementation
 * @version 4.2.1
 * @date 2026-01-29
 * 
 * AUTOSAR Communication Manager (ComM)
 * - Manages communication state of ECU
 * - Coordinates with all communication stacks
 * - Handles user requests and mode transitions
 * - Bus-specific and generic mode management
 */

#ifndef COMM_H
#define COMM_H

#include "Std_Types.h"

/*==================================================================================================
*                                       AUTOSAR COMM TYPES
==================================================================================================*/

/* Communication mode types */
typedef enum {
    COMM_NO_COMMUNICATION = 0,
    COMM_SILENT_COMMUNICATION,
    COMM_FULL_COMMUNICATION
} ComM_ModeType;

/* Internal mode types */
typedef enum {
    COMM_NO_COM_NO_PENDING_REQUEST = 0,
    COMM_NO_COM_REQUEST_PENDING,
    COMM_FULL_COM_NETWORK_REQUESTED,
    COMM_FULL_COM_READY_SLEEP,
    COMM_SILENT_COM
} ComM_StateType;

/* Communication channels */
typedef uint8 ComM_ChannelType;
typedef uint8 ComM_UserType;

/* Return types */
typedef enum {
    COMM_E_OK = 0,
    COMM_E_NOT_OK,
    COMM_E_MODE_LIMITATION
} ComM_ReturnType;

/* Inhibition types */
typedef enum {
    COMM_INHIBITION_PREVENT_WAKEUP = 0,
    COMM_INHIBITION_LIMIT_TO_NO_COM
} ComM_InhibitionType;

/*==================================================================================================
*                                       CONFIGURATION TYPES
==================================================================================================*/

/* Channel configuration */
typedef struct {
    ComM_ChannelType channelId;
    ComM_ModeType defaultMode;
    uint32 lightTimeout;
    uint32 fullTimeout;
    boolean nmVariant;
    boolean busType; /* 0=CAN, 1=LIN, 2=FlexRay, 3=Ethernet */
} ComM_ChannelConfigType;

/* User configuration */
typedef struct {
    ComM_UserType userId;
    uint8 numChannels;
    const ComM_ChannelType* channels;
} ComM_UserConfigType;

/* Main configuration */
typedef struct {
    uint8 numChannels;
    uint8 numUsers;
    const ComM_ChannelConfigType* channels;
    const ComM_UserConfigType* users;
} ComM_ConfigType;

/*==================================================================================================
*                                       AUTOSAR COMM API
==================================================================================================*/

/**
 * @brief Initialize Communication Manager
 * @param ConfigPtr Pointer to configuration
 */
void ComM_Init(const ComM_ConfigType* ConfigPtr);

/**
 * @brief De-initialize Communication Manager
 */
void ComM_DeInit(void);

/**
 * @brief Get current communication mode
 * @param Channel Communication channel
 * @param Mode Pointer to store current mode
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_GetCurrentComMode(ComM_ChannelType Channel, ComM_ModeType* Mode);

/**
 * @brief Request communication mode
 * @param User User identifier
 * @param ComMode Requested communication mode
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_RequestComMode(ComM_UserType User, ComM_ModeType ComMode);

/**
 * @brief Get maximum allowed communication mode
 * @param User User identifier
 * @param ComMode Pointer to store maximum mode
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_GetMaxComMode(ComM_UserType User, ComM_ModeType* ComMode);

/**
 * @brief Get requested communication mode
 * @param User User identifier
 * @param ComMode Pointer to store requested mode
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_GetRequestedComMode(ComM_UserType User, ComM_ModeType* ComMode);

/**
 * @brief Prevent wake-up
 * @param Channel Communication channel
 * @param Status TRUE to prevent, FALSE to allow
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_PreventWakeUp(ComM_ChannelType Channel, boolean Status);

/**
 * @brief Limit channel to no communication
 * @param Channel Communication channel
 * @param Status TRUE to limit, FALSE to allow
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_LimitChannelToNoComMode(ComM_ChannelType Channel, boolean Status);

/**
 * @brief Limit ECU to no communication
 * @param Status TRUE to limit, FALSE to allow
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_LimitECUToNoComMode(boolean Status);

/**
 * @brief Read inhibition status
 * @param Channel Communication channel
 * @param Status Pointer to store inhibition status
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_ReadInhibitCounter(ComM_ChannelType Channel, uint16* CounterValue);

/**
 * @brief Reset inhibition counter
 * @param Channel Communication channel
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_ResetInhibitCounter(ComM_ChannelType Channel);

/**
 * @brief Set ECU group classification
 * @param Status ECU group classification
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_SetECUGroupClassification(uint8 Status);

/**
 * @brief Get current ComM state
 * @param Channel Communication channel
 * @param State Pointer to store current state
 * @return ComM_ReturnType
 */
ComM_ReturnType ComM_GetState(ComM_ChannelType Channel, ComM_StateType* State);

/**
 * @brief Main function for periodic processing
 */
void ComM_MainFunction(void);

/*==================================================================================================
*                                       CALLBACK FUNCTIONS
==================================================================================================*/

/**
 * @brief Network mode indication from bus state manager
 * @param Channel Communication channel
 * @param ComMode Current communication mode
 */
extern void BswM_ComM_CurrentMode(ComM_ChannelType Channel, ComM_ModeType ComMode);

/**
 * @brief Partial network mode indication
 * @param Channel Communication channel
 * @param ComMode Current communication mode
 */
extern void BswM_ComM_CurrentPNCMode(ComM_ChannelType Channel, ComM_ModeType ComMode);

/**
 * @brief Initiate request from bus state manager
 * @param Channel Communication channel
 * @param ComMode Requested communication mode
 */
extern void BswM_ComM_InitiateReset(void);

/*==================================================================================================
*                                       INTERFACE FUNCTIONS
==================================================================================================*/

/* CanSM interface */
extern void CanSM_RequestComMode(uint8 network, ComM_ModeType ComMode);
extern void ComM_CanSM_ModeIndication(uint8 network, ComM_ModeType ComMode);

/* LinSM interface */
extern void LinSM_RequestComMode(uint8 network, ComM_ModeType ComMode);
extern void ComM_LinSM_ModeIndication(uint8 network, ComM_ModeType ComMode);

/* FrSM interface */
extern void FrSM_RequestComMode(uint8 network, ComM_ModeType ComMode);
extern void ComM_FrSM_ModeIndication(uint8 network, ComM_ModeType ComMode);

/* EthSM interface */
extern void EthSM_RequestComMode(uint8 network, ComM_ModeType ComMode);
extern void ComM_EthSM_ModeIndication(uint8 network, ComM_ModeType ComMode);

/* Nm interface */
extern void Nm_NetworkRequest(uint8 NetworkHandle);
extern void Nm_NetworkRelease(uint8 NetworkHandle);
extern void Nm_PassiveStartUp(uint8 NetworkHandle);

/*==================================================================================================
*                                       AUTOMOTIVE SPECIFIC
==================================================================================================*/

/* Standard communication channels */
#define COMM_CHANNEL_CAN_POWERTRAIN    0U
#define COMM_CHANNEL_CAN_BODY          1U
#define COMM_CHANNEL_CAN_CHASSIS       2U
#define COMM_CHANNEL_LIN_LIGHTING      3U
#define COMM_CHANNEL_ETH_BACKBONE      4U

/* Standard users */
#define COMM_USER_DIAGNOSTIC           0U
#define COMM_USER_APPLICATION          1U
#define COMM_USER_NETWORK_MANAGEMENT   2U
#define COMM_USER_BOOTLOADER          3U

/* Timing parameters (in main function cycles) */
#define COMM_T_LIGHT_TIMEOUT           100U  /* 1 second at 10ms cycle */
#define COMM_T_FULL_TIMEOUT            300U  /* 3 seconds at 10ms cycle */
#define COMM_T_REPEAT_TIMEOUT          50U   /* 500ms at 10ms cycle */

/* Error codes */
#define COMM_E_UNINIT                  0x01U
#define COMM_E_WRONG_PARAMETERS        0x02U
#define COMM_E_ERROR_IN_PROV_SERVICE   0x03U

/* Module state */
typedef enum {
    COMM_UNINIT = 0,
    COMM_INIT
} ComM_InitStatusType;

#endif /* COMM_H */