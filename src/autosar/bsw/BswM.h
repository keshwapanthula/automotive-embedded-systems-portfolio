/**
 * @file BswM.h
 * @brief Basic Software Mode Manager - AUTOSAR BSW Module
 * @details Coordinates mode changes across all BSW modules according to AUTOSAR specification
 * @version 1.0.0
 * @date 2026-01-19
 * 
 * @note Implements AUTOSAR BSW Mode Manager (BswM) specification
 * @note Safety classification: ASIL-C  
 * @note Compliant with AUTOSAR 4.2.1
 */

#ifndef BSWM_H
#define BSWM_H

#include "Std_Types.h"
#include "ComStack_Types.h"

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/** @brief BSW Mode Manager module ID */
#define BSWM_MODULE_ID                  (42U)

/** @brief BSW Mode Manager instance ID */
#define BSWM_INSTANCE_ID                (0U)

/** @brief API service ID for BswM_Init */
#define BSWM_INIT_SID                   (0x00U)

/** @brief API service ID for BswM_Deinit */
#define BSWM_DEINIT_SID                 (0x01U)

/** @brief API service ID for BswM_RequestMode */
#define BSWM_REQUEST_MODE_SID           (0x02U)

/** @brief API service ID for BswM_GetVersionInfo */
#define BSWM_GET_VERSION_INFO_SID       (0x03U)

/** @brief API service ID for BswM_MainFunction */
#define BSWM_MAIN_FUNCTION_SID          (0x04U)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/**
 * @brief BswM mode request source enumeration
 */
typedef enum
{
    BSWM_GENERIC_REQUEST = 0U,          /**< Generic mode request */
    BSWM_CAN_SM_INDICATION = 1U,        /**< CAN state manager indication */
    BSWM_LIN_SM_INDICATION = 2U,        /**< LIN state manager indication */
    BSWM_DCM_REQUEST = 3U,              /**< Diagnostic Communication Manager request */
    BSWM_ECUM_INDICATION = 4U,          /**< ECU State Manager indication */
    BSWM_NVM_JOB_MODE_INDICATION = 5U,  /**< NvM job mode indication */
    BSWM_WDGM_REQUEST = 6U              /**< Watchdog Manager request */
} BswM_ModeRequestSourceType;

/**
 * @brief BswM arbitration status enumeration
 */
typedef enum
{
    BSWM_NO_ARBITRATION = 0U,           /**< No arbitration needed */
    BSWM_ARBITRATION_PENDING = 1U,      /**< Arbitration in progress */
    BSWM_ARBITRATION_COMPLETE = 2U      /**< Arbitration completed */
} BswM_ArbitrationStatusType;

/**
 * @brief BswM execution status enumeration
 */
typedef enum
{
    BSWM_ACTION_IDLE = 0U,              /**< No action execution */
    BSWM_ACTION_PENDING = 1U,           /**< Action execution pending */
    BSWM_ACTION_EXECUTING = 2U,         /**< Action currently executing */
    BSWM_ACTION_COMPLETED = 3U          /**< Action execution completed */
} BswM_ExecutionStatusType;

/**
 * @brief Generic mode types for automotive applications
 */
typedef enum
{
    BSWM_MODE_STARTUP = 0U,             /**< System startup mode */
    BSWM_MODE_RUN = 1U,                 /**< Normal run mode */
    BSWM_MODE_SHUTDOWN = 2U,            /**< System shutdown mode */
    BSWM_MODE_SLEEP = 3U,               /**< Sleep mode */
    BSWM_MODE_WAKEUP = 4U,              /**< Wakeup mode */
    BSWM_MODE_DIAGNOSTIC = 5U,          /**< Diagnostic mode */
    BSWM_MODE_EMERGENCY = 6U,           /**< Emergency safe mode */
    BSWM_MODE_MANUFACTURING = 7U        /**< Manufacturing test mode */
} BswM_GenericModeType;

/**
 * @brief Communication mode types
 */
typedef enum
{
    BSWM_COMM_NO_COMMUNICATION = 0U,    /**< No communication */
    BSWM_COMM_SILENT_COMMUNICATION = 1U, /**< Silent communication */
    BSWM_COMM_FULL_COMMUNICATION = 2U   /**< Full communication */
} BswM_CommModeType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief Mode request identifier type
 */
typedef uint16 BswM_ModeRequestIdType;

/**
 * @brief Mode type (generic mode value)
 */
typedef uint8 BswM_ModeType;

/**
 * @brief Action identifier type
 */
typedef uint16 BswM_ActionIdType;

/**
 * @brief Rule identifier type
 */
typedef uint16 BswM_RuleIdType;

/**
 * @brief Action function pointer type
 */
typedef Std_ReturnType (*BswM_ActionFuncType)(void);

/**
 * @brief Mode condition evaluation function pointer type
 */
typedef boolean (*BswM_ConditionFuncType)(void);

/**
 * @brief Mode request structure
 */
typedef struct
{
    BswM_ModeRequestIdType RequestId;       /**< Request identifier */
    BswM_ModeRequestSourceType Source;      /**< Request source */
    BswM_ModeType RequestedMode;            /**< Requested mode */
    BswM_ModeType CurrentMode;              /**< Current mode */
    boolean ImmediateExecution;             /**< Immediate execution flag */
    uint8 Priority;                         /**< Request priority */
} BswM_ModeRequestType;

/**
 * @brief Action configuration structure
 */
typedef struct
{
    BswM_ActionIdType ActionId;             /**< Action identifier */
    BswM_ActionFuncType ActionFunc;         /**< Action function pointer */
    const char* ActionName;                 /**< Action name for debugging */
    boolean IsEnabled;                      /**< Action enabled flag */
    uint8 ExecutionPriority;                /**< Execution priority */
} BswM_ActionConfigType;

/**
 * @brief Rule configuration structure
 */
typedef struct
{
    BswM_RuleIdType RuleId;                 /**< Rule identifier */
    BswM_ConditionFuncType ConditionFunc;   /**< Condition evaluation function */
    BswM_ActionIdType TrueActionId;         /**< Action ID for true condition */
    BswM_ActionIdType FalseActionId;        /**< Action ID for false condition */
    const char* RuleName;                   /**< Rule name for debugging */
    boolean IsEnabled;                      /**< Rule enabled flag */
    uint8 EvaluationPriority;               /**< Rule evaluation priority */
} BswM_RuleConfigType;

/**
 * @brief BswM configuration structure
 */
typedef struct
{
    const BswM_ActionConfigType* ActionConfig;     /**< Action configurations */
    const BswM_RuleConfigType* RuleConfig;         /**< Rule configurations */
    uint16 NumActions;                              /**< Number of actions */
    uint16 NumRules;                                /**< Number of rules */
    uint16 NumModeRequestSources;                   /**< Number of mode request sources */
    boolean ImmediateExecutionEnabled;              /**< Immediate execution feature */
    uint8 MaxArbitrationCycles;                     /**< Maximum arbitration cycles */
} BswM_ConfigType;

/**
 * @brief BswM runtime context structure
 */
typedef struct
{
    BswM_ModeRequestType* ActiveRequests;           /**< Active mode requests */
    BswM_ArbitrationStatusType ArbitrationStatus;   /**< Current arbitration status */
    BswM_ExecutionStatusType ExecutionStatus;       /**< Current execution status */
    uint16 NumActiveRequests;                       /**< Number of active requests */
    uint16 ArbitrationCycle;                        /**< Current arbitration cycle */
    boolean InitializationComplete;                 /**< Initialization status */
    uint32 LastArbitrationTime;                     /**< Last arbitration timestamp */
} BswM_ContextType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/** @brief BswM configuration */
extern const BswM_ConfigType BswM_Config;

/** @brief Current BswM context */
extern BswM_ContextType BswM_Context;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize the Basic Software Mode Manager
 * @details This service initializes the BswM module
 * @param[in] ConfigPtr Pointer to configuration structure
 * @return void
 * @pre None
 * @post BswM is initialized
 * @implements BswM_Init_Activity
 */
void BswM_Init(const BswM_ConfigType* ConfigPtr);

/**
 * @brief Deinitialize the Basic Software Mode Manager
 * @details This service deinitializes the BswM module
 * @param void
 * @return void
 * @pre BswM is initialized
 * @post BswM is deinitialized
 * @implements BswM_Deinit_Activity
 */
void BswM_Deinit(void);

/**
 * @brief Request a mode change
 * @details Requests a specific mode change from a requesting entity
 * @param[in] source Source of the mode request
 * @param[in] requestId Mode request identifier
 * @param[in] mode Requested mode
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre BswM is initialized
 * @post Mode request is registered
 * @implements BswM_RequestMode_Activity
 */
Std_ReturnType BswM_RequestMode(BswM_ModeRequestSourceType source, 
                               BswM_ModeRequestIdType requestId,
                               BswM_ModeType mode);

/**
 * @brief Perform immediate mode arbitration
 * @details Performs immediate arbitration for high-priority mode requests
 * @param void
 * @return void
 * @pre BswM is initialized and mode request is pending
 * @post Immediate arbitration completed
 * @implements BswM_ImmediateArbitration_Activity
 */
void BswM_ImmediateArbitration(void);

/**
 * @brief Main function for deferred mode arbitration
 * @details Cyclic function that performs mode arbitration and action execution
 * @param void
 * @return void
 * @pre BswM is initialized
 * @post Mode arbitration cycle completed
 * @implements BswM_MainFunction_Activity
 */
void BswM_MainFunction(void);

/**
 * @brief Get current mode for a specific request source
 * @details Returns the current mode for the specified request source
 * @param[in] source Mode request source
 * @param[in] requestId Mode request identifier
 * @return BswM_ModeType Current mode
 * @pre BswM is initialized
 * @post None
 * @implements BswM_GetMode_Activity
 */
BswM_ModeType BswM_GetMode(BswM_ModeRequestSourceType source, 
                          BswM_ModeRequestIdType requestId);

/**
 * @brief Cancel a pending mode request
 * @details Cancels a previously submitted mode request
 * @param[in] source Source of the mode request
 * @param[in] requestId Mode request identifier
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Mode request exists
 * @post Mode request is cancelled
 * @implements BswM_CancelModeRequest_Activity
 */
Std_ReturnType BswM_CancelModeRequest(BswM_ModeRequestSourceType source,
                                     BswM_ModeRequestIdType requestId);

/* Mode indication functions for different BSW modules */

/**
 * @brief ECU State Manager mode indication
 * @details Called by EcuM to indicate ECU state changes
 * @param[in] CurrentState Current ECU state
 * @return void
 * @pre BswM is initialized
 * @post ECU mode is updated in BswM
 * @implements BswM_EcuM_CurrentState_Activity
 */
void BswM_EcuM_CurrentState(uint8 CurrentState);

/**
 * @brief CAN State Manager mode indication  
 * @details Called by CanSM to indicate CAN network state changes
 * @param[in] Network CAN network identifier
 * @param[in] CurrentState Current CAN network state
 * @return void
 * @pre BswM is initialized
 * @post CAN network mode is updated in BswM
 * @implements BswM_CanSM_CurrentState_Activity
 */
void BswM_CanSM_CurrentState(NetworkHandleType Network, uint8 CurrentState);

/**
 * @brief DCM communication mode indication
 * @details Called by DCM to indicate diagnostic communication mode changes
 * @param[in] Network Network identifier
 * @param[in] RequestedMode Requested communication mode
 * @return void
 * @pre BswM is initialized
 * @post DCM mode is updated in BswM
 * @implements BswM_Dcm_CommunicationMode_Indication_Activity
 */
void BswM_Dcm_CommunicationMode_Indication(NetworkHandleType Network,
                                          BswM_CommModeType RequestedMode);

/**
 * @brief Watchdog Manager mode indication
 * @details Called by WdgM to indicate watchdog mode changes
 * @param[in] Mode Watchdog mode
 * @return void
 * @pre BswM is initialized
 * @post Watchdog mode is updated in BswM
 * @implements BswM_WdgM_RequestPartitionReset_Activity
 */
void BswM_WdgM_RequestPartitionReset(uint8 Mode);

#endif /* BSWM_H */