/**
 * @file EcuM.h
 * @brief ECU State Manager - AUTOSAR Basic Software Module
 * @details Manages ECU lifecycle states according to AUTOSAR specification
 * @version 1.0.0
 * @date 2026-01-19
 * 
 * @note Implements AUTOSAR ECU State Manager (EcuM) specification
 * @note Safety classification: ASIL-C
 * @note Compliant with AUTOSAR 4.2.1
 */

#ifndef ECUM_H
#define ECUM_H

#include "Std_Types.h"

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/** @brief ECU State Manager module ID */
#define ECUM_MODULE_ID                  (10U)

/** @brief ECU State Manager instance ID */
#define ECUM_INSTANCE_ID                (0U)

/** @brief API service ID for EcuM_Init */
#define ECUM_INIT_SID                   (0x01U)

/** @brief API service ID for EcuM_StartupTwo */
#define ECUM_STARTUP_TWO_SID            (0x1AU)

/** @brief API service ID for EcuM_Shutdown */
#define ECUM_SHUTDOWN_SID               (0x02U)

/** @brief API service ID for EcuM_GoDown */
#define ECUM_GO_DOWN_SID                (0x09U)

/** @brief API service ID for EcuM_GoHalt */
#define ECUM_GO_HALT_SID                (0x0AU)

/** @brief API service ID for EcuM_GoPoll */
#define ECUM_GO_POLL_SID                (0x0BU)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/**
 * @brief ECU State Manager states enumeration
 * @details Defines all possible ECU states according to AUTOSAR specification
 */
typedef enum
{
    ECUM_STATE_STARTUP_ONE = 0x10U,     /**< Startup phase one */
    ECUM_STATE_STARTUP_TWO = 0x11U,     /**< Startup phase two */
    ECUM_STATE_WAKEUP_ONE = 0x12U,      /**< Wakeup phase one */
    ECUM_STATE_WAKEUP_TWO = 0x13U,      /**< Wakeup phase two */
    ECUM_STATE_WAKEUP_WAKESLEEP = 0x14U,/**< Wakeup validation */
    ECUM_STATE_WAKEUP_TTII = 0x15U,     /**< Time To Init Integration */
    ECUM_STATE_WAKEUP_REACTION = 0x16U, /**< Wakeup reaction */
    ECUM_STATE_RUN = 0x30U,             /**< Normal run state */
    ECUM_STATE_APP_RUN = 0x32U,         /**< Application run state */
    ECUM_STATE_APP_POST_RUN = 0x33U,    /**< Application post run */
    ECUM_STATE_PREP_SHUTDOWN = 0x40U,   /**< Prepare shutdown */
    ECUM_STATE_GO_SLEEP = 0x49U,        /**< Go to sleep */
    ECUM_STATE_GO_OFF_ONE = 0x46U,      /**< Go off phase one */
    ECUM_STATE_GO_OFF_TWO = 0x47U,      /**< Go off phase two */
    ECUM_STATE_SLEEP = 0x50U,           /**< Sleep state */
    ECUM_STATE_OFF = 0x80U,             /**< Off state */
    ECUM_STATE_RESET = 0x90U            /**< Reset state */
} EcuM_StateType;

/**
 * @brief ECU shutdown target enumeration
 */
typedef enum
{
    ECUM_STATE_OFF = 0x80U,             /**< Target state: OFF */
    ECUM_STATE_RESET = 0x90U,           /**< Target state: RESET */
    ECUM_STATE_SLEEP = 0x50U            /**< Target state: SLEEP */
} EcuM_ShutdownTargetType;

/**
 * @brief Wakeup source type
 */
typedef uint32 EcuM_WakeupSourceType;

/** @brief No wakeup source */
#define ECUM_WKSOURCE_NONE              (0x00000000UL)

/** @brief CAN wakeup source */
#define ECUM_WKSOURCE_CAN               (0x00000001UL)

/** @brief Power management wakeup */
#define ECUM_WKSOURCE_POWER             (0x00000002UL)

/** @brief Reset wakeup */
#define ECUM_WKSOURCE_RESET             (0x00000004UL)

/** @brief Internal clock wakeup */
#define ECUM_WKSOURCE_INTERNAL_RESET    (0x00000008UL)

/** @brief Watchdog reset wakeup */
#define ECUM_WKSOURCE_WATCHDOG_RESET    (0x00000010UL)

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief ECU State Manager configuration structure
 */
typedef struct
{
    EcuM_StateType DefaultShutdownTarget;   /**< Default shutdown target */
    uint16 EcuMDefaultSleepMode;            /**< Default sleep mode */
    uint32 EcuMRunMinimumDuration;          /**< Minimum run duration in ms */
    boolean EcuMTTIIEnabled;                /**< TTII feature enabled */
    EcuM_WakeupSourceType EcuMWakeupSourceMask; /**< Configured wakeup sources */
} EcuM_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/** @brief Current ECU state */
extern EcuM_StateType EcuM_CurrentState;

/** @brief ECU Manager configuration */
extern const EcuM_ConfigType EcuM_Config;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize the ECU State Manager
 * @details This service initializes the ECU State Manager module
 * @param[in] ConfigPtr Pointer to configuration structure
 * @return void
 * @pre None
 * @post ECU State Manager is initialized
 * @note This function must be called before any other EcuM function
 * @implements EcuM_Init_Activity
 */
void EcuM_Init(const EcuM_ConfigType* ConfigPtr);

/**
 * @brief Start ECU State Manager phase two
 * @details Initializes all modules that are allowed to be initialized after OS start
 * @param void
 * @return void
 * @pre EcuM_Init has been called and OS is running
 * @post All configured modules are initialized
 * @implements EcuM_StartupTwo_Activity
 */
void EcuM_StartupTwo(void);

/**
 * @brief Request ECU shutdown
 * @details Requests the ECU to be shut down with specified target state
 * @param[in] target Target shutdown state
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU must be in RUN state
 * @post Shutdown sequence initiated
 * @implements EcuM_RequestShutdown_Activity
 */
Std_ReturnType EcuM_RequestShutdown(EcuM_ShutdownTargetType target);

/**
 * @brief Release shutdown request
 * @details Releases a previously requested shutdown
 * @param void
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Shutdown was previously requested
 * @post Shutdown request cancelled
 * @implements EcuM_ReleaseShutdown_Activity
 */
Std_ReturnType EcuM_ReleaseShutdown(void);

/**
 * @brief Get current ECU state
 * @details Returns the current state of the ECU
 * @param void
 * @return EcuM_StateType Current ECU state
 * @pre ECU State Manager is initialized
 * @post None
 * @implements EcuM_GetState_Activity
 */
EcuM_StateType EcuM_GetState(void);

/**
 * @brief Main function of ECU State Manager
 * @details Cyclic function that handles state transitions
 * @param void
 * @return void
 * @pre ECU State Manager is initialized
 * @post State machine progressed
 * @implements EcuM_MainFunction_Activity
 */
void EcuM_MainFunction(void);

/**
 * @brief Set wakeup event
 * @details Indicates a wakeup event to the ECU State Manager
 * @param[in] sources Wakeup sources that caused the wakeup
 * @return void
 * @pre ECU State Manager is initialized
 * @post Wakeup event processed
 * @implements EcuM_SetWakeupEvent_Activity
 */
void EcuM_SetWakeupEvent(EcuM_WakeupSourceType sources);

/**
 * @brief Validate wakeup event
 * @details Validates a previously reported wakeup event
 * @param[in] sources Wakeup sources to validate
 * @return void
 * @pre Wakeup event was reported
 * @post Wakeup validation completed
 * @implements EcuM_ValidateWakeupEvent_Activity
 */
void EcuM_ValidateWakeupEvent(EcuM_WakeupSourceType sources);

/**
 * @brief Go to sleep sequence
 * @details Initiates the sleep sequence
 * @param void
 * @return void
 * @pre ECU is ready for sleep
 * @post Sleep sequence initiated
 * @implements EcuM_GoSleep_Activity
 */
void EcuM_GoSleep(void);

/**
 * @brief Go to halt sequence
 * @details Initiates the halt sequence
 * @param void
 * @return void
 * @pre ECU is ready for halt
 * @post Halt sequence initiated
 * @implements EcuM_GoHalt_Activity
 */
void EcuM_GoHalt(void);

/**
 * @brief Go to poll sequence
 * @details Initiates the polling sequence
 * @param void
 * @return void
 * @pre ECU is ready for polling
 * @post Polling sequence initiated
 * @implements EcuM_GoPoll_Activity
 */
void EcuM_GoPoll(void);

#endif /* ECUM_H */