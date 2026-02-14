/**
 * @file EcuM.c
 * @brief ECU State Manager Implementation - AUTOSAR Basic Software Module
 * @details Complete implementation of ECU State Manager with real-time state transitions
 * @version 1.0.0
 * @date 2026-01-19
 * 
 * @note Implements AUTOSAR ECU State Manager (EcuM) specification
 * @note Safety classification: ASIL-C
 * @note Compliant with AUTOSAR 4.2.1
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "EcuM.h"
#include "Det.h"
#include "Os.h"
#include "Mcu.h"
#include "CanIf.h"
#include "BatteryManagement.h"
#include "SafetyMonitor.h"
#include <string.h>

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/**
 * @brief ECU State Manager internal context structure
 */
typedef struct
{
    EcuM_StateType current_state;           /**< Current ECU state */
    EcuM_StateType requested_state;         /**< Requested target state */
    EcuM_WakeupSourceType active_wakeups;   /**< Active wakeup sources */
    EcuM_WakeupSourceType pending_wakeups;  /**< Pending wakeup sources */
    uint32 state_timer;                     /**< State transition timer */
    uint32 run_duration;                    /**< Time in RUN state */
    boolean shutdown_requested;             /**< Shutdown request flag */
    boolean initialized;                    /**< Initialization flag */
    uint8 sleep_mode;                       /**< Current sleep mode */
} EcuM_ContextType;

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/** @brief State transition timeout in milliseconds */
#define ECUM_STATE_TIMEOUT_MS           (5000UL)

/** @brief Minimum run duration before allowing sleep */
#define ECUM_MIN_RUN_DURATION_MS        (1000UL)

/** @brief Wakeup validation timeout */
#define ECUM_WAKEUP_VALIDATION_MS       (500UL)

/** @brief Maximum number of state transitions per cycle */
#define ECUM_MAX_TRANSITIONS_PER_CYCLE  (3U)

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/**
 * @brief Default ECU State Manager configuration
 */
const EcuM_ConfigType EcuM_Config = 
{
    .DefaultShutdownTarget = ECUM_STATE_SLEEP,
    .EcuMDefaultSleepMode = 0U,
    .EcuMRunMinimumDuration = ECUM_MIN_RUN_DURATION_MS,
    .EcuMTTIIEnabled = TRUE,
    .EcuMWakeupSourceMask = (ECUM_WKSOURCE_CAN | ECUM_WKSOURCE_POWER | ECUM_WKSOURCE_RESET)
};

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/** @brief ECU State Manager internal context */
static EcuM_ContextType EcuM_Context;

/** @brief Current ECU state (global for external access) */
EcuM_StateType EcuM_CurrentState;

/** @brief State transition counter for cycle protection */
static uint8 EcuM_TransitionCount;

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Validate ECU state transition
 * @param[in] from_state Source state
 * @param[in] to_state Target state
 * @return boolean TRUE if transition is valid
 */
static boolean EcuM_IsValidTransition(EcuM_StateType from_state, EcuM_StateType to_state)
{
    boolean result = FALSE;
    
    switch(from_state)
    {
        case ECUM_STATE_STARTUP_ONE:
            if(to_state == ECUM_STATE_STARTUP_TWO)
                result = TRUE;
            break;
            
        case ECUM_STATE_STARTUP_TWO:
            if((to_state == ECUM_STATE_RUN) || (to_state == ECUM_STATE_PREP_SHUTDOWN))
                result = TRUE;
            break;
            
        case ECUM_STATE_RUN:
            if((to_state == ECUM_STATE_APP_RUN) || (to_state == ECUM_STATE_PREP_SHUTDOWN))
                result = TRUE;
            break;
            
        case ECUM_STATE_APP_RUN:
            if((to_state == ECUM_STATE_APP_POST_RUN) || (to_state == ECUM_STATE_PREP_SHUTDOWN))
                result = TRUE;
            break;
            
        case ECUM_STATE_APP_POST_RUN:
            if((to_state == ECUM_STATE_RUN) || (to_state == ECUM_STATE_PREP_SHUTDOWN))
                result = TRUE;
            break;
            
        case ECUM_STATE_PREP_SHUTDOWN:
            if((to_state == ECUM_STATE_GO_SLEEP) || (to_state == ECUM_STATE_GO_OFF_ONE))
                result = TRUE;
            break;
            
        case ECUM_STATE_GO_SLEEP:
            if(to_state == ECUM_STATE_SLEEP)
                result = TRUE;
            break;
            
        case ECUM_STATE_SLEEP:
            if((to_state == ECUM_STATE_WAKEUP_ONE) || (to_state == ECUM_STATE_GO_OFF_ONE))
                result = TRUE;
            break;
            
        case ECUM_STATE_WAKEUP_ONE:
            if(to_state == ECUM_STATE_WAKEUP_TWO)
                result = TRUE;
            break;
            
        case ECUM_STATE_WAKEUP_TWO:
            if((to_state == ECUM_STATE_RUN) || (to_state == ECUM_STATE_GO_SLEEP))
                result = TRUE;
            break;
            
        case ECUM_STATE_GO_OFF_ONE:
            if(to_state == ECUM_STATE_GO_OFF_TWO)
                result = TRUE;
            break;
            
        case ECUM_STATE_GO_OFF_TWO:
            if(to_state == ECUM_STATE_OFF)
                result = TRUE;
            break;
            
        default:
            result = FALSE;
            break;
    }
    
    return result;
}

/**
 * @brief Execute state entry actions
 * @param[in] state State to enter
 * @return void
 */
static void EcuM_ExecuteStateEntry(EcuM_StateType state)
{
    switch(state)
    {
        case ECUM_STATE_STARTUP_ONE:
            /* Initialize basic hardware and MCU drivers */
            Mcu_Init(&Mcu_Config);
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_STARTUP_TWO:
            /* Initialize communication and application modules */
            CanIf_Init(&CanIf_Config);
            BMS_Init();
            SafetyMonitor_Init();
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_RUN:
            /* Enter normal operation mode */
            EcuM_Context.run_duration = 0U;
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_APP_RUN:
            /* Enable all application functions */
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_PREP_SHUTDOWN:
            /* Prepare for shutdown - save data, close files */
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_GO_SLEEP:
            /* Prepare for sleep mode */
            CanIf_SetControllerMode(0U, CANIF_CS_SLEEP);
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_SLEEP:
            /* Enter sleep mode */
            Mcu_SetMode(MCU_MODE_SLEEP);
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_WAKEUP_ONE:
            /* Basic wakeup - restore hardware */
            Mcu_SetMode(MCU_MODE_NORMAL);
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_WAKEUP_TWO:
            /* Restore communication */
            CanIf_SetControllerMode(0U, CANIF_CS_STARTED);
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_GO_OFF_ONE:
            /* Shutdown all modules */
            CanIf_DeInit();
            BMS_DeInit();
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_GO_OFF_TWO:
            /* Final shutdown - disable hardware */
            Mcu_DeInit();
            EcuM_Context.state_timer = 0U;
            break;
            
        case ECUM_STATE_OFF:
            /* Power off the ECU */
            Mcu_PerformReset();
            break;
            
        default:
            /* Unknown state - report error */
            Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_INIT_SID, DET_E_PARAM_CONFIG);
            break;
    }
}

/**
 * @brief Process state machine logic
 * @param void
 * @return void
 */
static void EcuM_ProcessStateMachine(void)
{
    EcuM_StateType next_state = EcuM_Context.current_state;
    boolean transition_needed = FALSE;
    
    /* Increment state timer */
    EcuM_Context.state_timer++;
    
    /* State-specific logic */
    switch(EcuM_Context.current_state)
    {
        case ECUM_STATE_STARTUP_ONE:
            /* Automatic transition after initialization */
            if(EcuM_Context.state_timer > 10U) /* 100ms at 10ms cycle */
            {
                next_state = ECUM_STATE_STARTUP_TWO;
                transition_needed = TRUE;
            }
            break;
            
        case ECUM_STATE_STARTUP_TWO:
            /* Transition to RUN when all modules are ready */
            if(EcuM_Context.state_timer > 50U) /* 500ms */
            {
                next_state = ECUM_STATE_RUN;
                transition_needed = TRUE;
            }
            break;
            
        case ECUM_STATE_RUN:
            /* Increment run duration */
            EcuM_Context.run_duration++;
            
            /* Check for shutdown request */
            if(EcuM_Context.shutdown_requested)
            {
                if(EcuM_Context.run_duration >= (EcuM_Config.EcuMRunMinimumDuration / 10U))
                {
                    next_state = ECUM_STATE_PREP_SHUTDOWN;
                    transition_needed = TRUE;
                }
            }
            else
            {
                /* Transition to APP_RUN for normal operation */
                if(EcuM_Context.state_timer > 10U) /* 100ms */
                {
                    next_state = ECUM_STATE_APP_RUN;
                    transition_needed = TRUE;
                }
            }
            break;
            
        case ECUM_STATE_APP_RUN:
            /* Normal application execution - check for shutdown */
            if(EcuM_Context.shutdown_requested)
            {
                next_state = ECUM_STATE_APP_POST_RUN;
                transition_needed = TRUE;
            }
            break;
            
        case ECUM_STATE_APP_POST_RUN:
            /* Post-run cleanup */
            if(EcuM_Context.state_timer > 20U) /* 200ms */
            {
                if(EcuM_Context.shutdown_requested)
                {
                    next_state = ECUM_STATE_PREP_SHUTDOWN;
                    transition_needed = TRUE;
                }
                else
                {
                    next_state = ECUM_STATE_RUN;
                    transition_needed = TRUE;
                }
            }
            break;
            
        case ECUM_STATE_PREP_SHUTDOWN:
            /* Preparation complete */
            if(EcuM_Context.state_timer > 30U) /* 300ms */
            {
                if(EcuM_Context.requested_state == ECUM_STATE_SLEEP)
                {
                    next_state = ECUM_STATE_GO_SLEEP;
                }
                else
                {
                    next_state = ECUM_STATE_GO_OFF_ONE;
                }
                transition_needed = TRUE;
            }
            break;
            
        case ECUM_STATE_GO_SLEEP:
            /* Sleep preparation complete */
            if(EcuM_Context.state_timer > 10U) /* 100ms */
            {
                next_state = ECUM_STATE_SLEEP;
                transition_needed = TRUE;
            }
            break;
            
        case ECUM_STATE_SLEEP:
            /* Check for wakeup events */
            if(EcuM_Context.active_wakeups != ECUM_WKSOURCE_NONE)
            {
                next_state = ECUM_STATE_WAKEUP_ONE;
                transition_needed = TRUE;
            }
            break;
            
        case ECUM_STATE_WAKEUP_ONE:
            /* Basic wakeup complete */
            if(EcuM_Context.state_timer > 20U) /* 200ms */
            {
                next_state = ECUM_STATE_WAKEUP_TWO;
                transition_needed = TRUE;
            }
            break;
            
        case ECUM_STATE_WAKEUP_TWO:
            /* Wakeup validation complete */
            if(EcuM_Context.state_timer > 30U) /* 300ms */
            {
                if(EcuM_Context.active_wakeups != ECUM_WKSOURCE_NONE)
                {
                    next_state = ECUM_STATE_RUN;
                    EcuM_Context.shutdown_requested = FALSE;
                }
                else
                {
                    next_state = ECUM_STATE_GO_SLEEP;
                }
                transition_needed = TRUE;
            }
            break;
            
        case ECUM_STATE_GO_OFF_ONE:
            /* Shutdown phase one complete */
            if(EcuM_Context.state_timer > 50U) /* 500ms */
            {
                next_state = ECUM_STATE_GO_OFF_TWO;
                transition_needed = TRUE;
            }
            break;
            
        case ECUM_STATE_GO_OFF_TWO:
            /* Shutdown phase two complete */
            if(EcuM_Context.state_timer > 20U) /* 200ms */
            {
                next_state = ECUM_STATE_OFF;
                transition_needed = TRUE;
            }
            break;
            
        default:
            /* Invalid state */
            Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_INIT_SID, DET_E_PARAM_CONFIG);
            break;
    }
    
    /* Execute transition if needed */
    if(transition_needed && (EcuM_TransitionCount < ECUM_MAX_TRANSITIONS_PER_CYCLE))
    {
        if(EcuM_IsValidTransition(EcuM_Context.current_state, next_state))
        {
            EcuM_Context.current_state = next_state;
            EcuM_CurrentState = next_state;
            EcuM_ExecuteStateEntry(next_state);
            EcuM_TransitionCount++;
        }
        else
        {
            Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_INIT_SID, DET_E_PARAM_CONFIG);
        }
    }
}

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Initialize the ECU State Manager
 */
void EcuM_Init(const EcuM_ConfigType* ConfigPtr)
{
    /* Parameter validation */
    if(ConfigPtr == NULL_PTR)
    {
        Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_INIT_SID, DET_E_PARAM_POINTER);
        return;
    }
    
    /* Initialize context */
    memset(&EcuM_Context, 0, sizeof(EcuM_ContextType));
    
    EcuM_Context.current_state = ECUM_STATE_STARTUP_ONE;
    EcuM_Context.requested_state = ConfigPtr->DefaultShutdownTarget;
    EcuM_Context.active_wakeups = ECUM_WKSOURCE_NONE;
    EcuM_Context.pending_wakeups = ECUM_WKSOURCE_NONE;
    EcuM_Context.shutdown_requested = FALSE;
    EcuM_Context.initialized = TRUE;
    EcuM_Context.sleep_mode = ConfigPtr->EcuMDefaultSleepMode;
    
    /* Update global state */
    EcuM_CurrentState = ECUM_STATE_STARTUP_ONE;
    EcuM_TransitionCount = 0U;
    
    /* Execute startup one entry actions */
    EcuM_ExecuteStateEntry(ECUM_STATE_STARTUP_ONE);
}

/**
 * @brief Start ECU State Manager phase two
 */
void EcuM_StartupTwo(void)
{
    if(EcuM_Context.initialized != TRUE)
    {
        Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_STARTUP_TWO_SID, DET_E_UNINIT);
        return;
    }
    
    if(EcuM_Context.current_state == ECUM_STATE_STARTUP_ONE)
    {
        EcuM_Context.current_state = ECUM_STATE_STARTUP_TWO;
        EcuM_CurrentState = ECUM_STATE_STARTUP_TWO;
        EcuM_ExecuteStateEntry(ECUM_STATE_STARTUP_TWO);
    }
}

/**
 * @brief Request ECU shutdown
 */
Std_ReturnType EcuM_RequestShutdown(EcuM_ShutdownTargetType target)
{
    if(EcuM_Context.initialized != TRUE)
    {
        Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SHUTDOWN_SID, DET_E_UNINIT);
        return E_NOT_OK;
    }
    
    /* Validate target state */
    if((target != ECUM_STATE_OFF) && (target != ECUM_STATE_RESET) && (target != ECUM_STATE_SLEEP))
    {
        Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SHUTDOWN_SID, DET_E_PARAM_CONFIG);
        return E_NOT_OK;
    }
    
    EcuM_Context.shutdown_requested = TRUE;
    EcuM_Context.requested_state = target;
    
    return E_OK;
}

/**
 * @brief Release shutdown request
 */
Std_ReturnType EcuM_ReleaseShutdown(void)
{
    if(EcuM_Context.initialized != TRUE)
    {
        Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_SHUTDOWN_SID, DET_E_UNINIT);
        return E_NOT_OK;
    }
    
    EcuM_Context.shutdown_requested = FALSE;
    
    return E_OK;
}

/**
 * @brief Get current ECU state
 */
EcuM_StateType EcuM_GetState(void)
{
    return EcuM_CurrentState;
}

/**
 * @brief Set wakeup event
 */
void EcuM_SetWakeupEvent(EcuM_WakeupSourceType sources)
{
    if(EcuM_Context.initialized != TRUE)
    {
        Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_INIT_SID, DET_E_UNINIT);
        return;
    }
    
    /* Validate wakeup sources against configuration */
    EcuM_WakeupSourceType valid_sources = sources & EcuM_Config.EcuMWakeupSourceMask;
    
    EcuM_Context.pending_wakeups |= valid_sources;
    EcuM_Context.active_wakeups |= valid_sources;
}

/**
 * @brief Validate wakeup event
 */
void EcuM_ValidateWakeupEvent(EcuM_WakeupSourceType sources)
{
    if(EcuM_Context.initialized != TRUE)
    {
        Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_INIT_SID, DET_E_UNINIT);
        return;
    }
    
    /* Clear pending wakeups that were validated */
    EcuM_Context.pending_wakeups &= ~sources;
    
    /* Keep active wakeups for state machine processing */
    if(sources != ECUM_WKSOURCE_NONE)
    {
        EcuM_Context.active_wakeups |= sources;
    }
}

/**
 * @brief Go to sleep sequence
 */
void EcuM_GoSleep(void)
{
    if(EcuM_Context.current_state == ECUM_STATE_GO_SLEEP)
    {
        EcuM_Context.current_state = ECUM_STATE_SLEEP;
        EcuM_CurrentState = ECUM_STATE_SLEEP;
        EcuM_ExecuteStateEntry(ECUM_STATE_SLEEP);
    }
}

/**
 * @brief Go to halt sequence
 */
void EcuM_GoHalt(void)
{
    /* Implementation for halt mode */
    Mcu_SetMode(MCU_MODE_HALT);
    
    /* Wait for wakeup interrupt */
    while(EcuM_Context.active_wakeups == ECUM_WKSOURCE_NONE)
    {
        /* Halt CPU until interrupt */
        __asm("wfi"); /* Wait for interrupt (ARM specific) */
    }
    
    /* Resume normal operation */
    Mcu_SetMode(MCU_MODE_NORMAL);
}

/**
 * @brief Go to poll sequence
 */
void EcuM_GoPoll(void)
{
    /* Implementation for polling mode */
    while(EcuM_Context.active_wakeups == ECUM_WKSOURCE_NONE)
    {
        /* Check wakeup sources in polling mode */
        if(CanIf_CheckWakeup(0U) == E_OK)
        {
            EcuM_SetWakeupEvent(ECUM_WKSOURCE_CAN);
            break;
        }
        
        /* Small delay to prevent high CPU load */
        for(uint32 i = 0U; i < 1000U; i++)
        {
            __asm("nop");
        }
    }
}

/**
 * @brief Main function of ECU State Manager
 */
void EcuM_MainFunction(void)
{
    if(EcuM_Context.initialized != TRUE)
    {
        return;
    }
    
    /* Reset transition counter for this cycle */
    EcuM_TransitionCount = 0U;
    
    /* Process the state machine */
    EcuM_ProcessStateMachine();
    
    /* Clear processed wakeup events */
    if((EcuM_Context.current_state == ECUM_STATE_RUN) || 
       (EcuM_Context.current_state == ECUM_STATE_APP_RUN))
    {
        EcuM_Context.active_wakeups = ECUM_WKSOURCE_NONE;
    }
}