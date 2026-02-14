/**
 * @file Os.h
 * @brief AUTOSAR OS (Operating System) - API definitions
 * @details Provides basic AUTOSAR OS services for S32K312 (Cortex-M7)
 * 
 * AUTOSAR OS Features Implemented:
 * - Task Management (Activate, Terminate, Schedule)
 * - Event Management (Set, Wait, Clear)
 * - Alarm Management (Set, Cancel, Get)
 * - Resource Management (Get, Release) for mutual exclusion
 * - Interrupt Management (Enable, Disable, Suspend, Resume)
 * - Hook Functions (Startup, Shutdown, Error)
 * 
 * Target: S32K312MINI-EVB (Cortex-M7 @ 160MHz)
 * 
 * @note This is a simplified AUTOSAR OS implementation for demonstration.
 *       Production use requires full AUTOSAR OS (OSEK/VDX) implementation.
 */

#ifndef OS_H
#define OS_H

#include "Std_Types.h"

/*==================================================================================================
*                                        MACROS AND DEFINES
==================================================================================================*/

/** AUTOSAR OS Version */
#define OS_VENDOR_ID                    (1U)
#define OS_MODULE_ID                    (1U)
#define OS_SW_MAJOR_VERSION             (4U)
#define OS_SW_MINOR_VERSION             (4U)
#define OS_SW_PATCH_VERSION             (0U)

/** OS Configuration */
#define OS_MAX_TASKS                    (16U)
#define OS_MAX_ALARMS                   (8U)
#define OS_MAX_RESOURCES                (8U)
#define OS_SYSTEM_TIMER_MS              (1U)    /* 1ms system tick */

/** Task Priorities (Higher number = Higher priority) */
#define OS_PRIORITY_IDLE                (0U)
#define OS_PRIORITY_LOW                 (1U)
#define OS_PRIORITY_MEDIUM              (2U)
#define OS_PRIORITY_HIGH                (3U)
#define OS_PRIORITY_CRITICAL            (4U)

/** Task States */
#define OS_TASK_STATE_SUSPENDED         (0U)
#define OS_TASK_STATE_READY             (1U)
#define OS_TASK_STATE_RUNNING           (2U)
#define OS_TASK_STATE_WAITING           (3U)

/** Event Masks (up to 32 events per task) */
#define OS_EVENT_NONE                   (0x00000000UL)
#define OS_EVENT_1                      (0x00000001UL)
#define OS_EVENT_2                      (0x00000002UL)
#define OS_EVENT_3                      (0x00000004UL)
#define OS_EVENT_4                      (0x00000008UL)
#define OS_EVENT_5                      (0x00000010UL)
#define OS_EVENT_TIMER                  (0x00000020UL)
#define OS_EVENT_CAN_RX                 (0x00000040UL)
#define OS_EVENT_CAN_TX                 (0x00000080UL)
#define OS_EVENT_EMERGENCY              (0x80000000UL)

/** Alarm Modes */
#define OS_ALARM_MODE_ONESHOT           (0U)
#define OS_ALARM_MODE_CYCLIC            (1U)

/** OS Return Codes */
#define E_OS_OK                         (0U)
#define E_OS_ACCESS                     (1U)
#define E_OS_CALLEVEL                   (2U)
#define E_OS_ID                         (3U)
#define E_OS_LIMIT                      (4U)
#define E_OS_NOFUNC                     (5U)
#define E_OS_RESOURCE                   (6U)
#define E_OS_STATE                      (7U)
#define E_OS_VALUE                      (8U)

/*==================================================================================================
*                                    TYPEDEFS AND STRUCTURES
==================================================================================================*/

/** OS Status Type */
typedef uint8 StatusType;

/** Task Identifier */
typedef uint8 TaskType;

/** Task State Type */
typedef uint8 TaskStateType;

/** Event Mask Type (32-bit event mask) */
typedef uint32 EventMaskType;

/** Alarm Identifier */
typedef uint8 AlarmType;

/** Resource Identifier */
typedef uint8 ResourceType;

/** Tick Type (for alarms and counters) */
typedef uint32 TickType;

/** Task Function Pointer */
typedef void (*TaskFunctionType)(void);

/** Alarm Callback Function Pointer */
typedef void (*AlarmCallbackType)(void);

/** Task Configuration Structure */
typedef struct {
    TaskFunctionType TaskFunction;      /**< Task entry point */
    uint8 Priority;                     /**< Task priority (0-255) */
    uint32 StackSize;                   /**< Stack size in bytes */
    boolean Autostart;                  /**< TRUE if task starts automatically */
    EventMaskType EventMask;            /**< Events that task can receive */
    const char* TaskName;               /**< Task name for debugging */
} Os_TaskConfigType;

/** Task Control Block (Runtime State) */
typedef struct {
    TaskStateType State;                /**< Current task state */
    uint8 Priority;                     /**< Current priority */
    EventMaskType EventsSet;            /**< Set events */
    EventMaskType EventsWaiting;        /**< Events waiting for */
    uint32 ActivationCount;             /**< Number of activations */
    uint32 StackPointer;                /**< Stack pointer (for context switch) */
    ResourceType ResourcesHeld;         /**< Resources currently held */
} Os_TaskControlBlockType;

/** Alarm Configuration Structure */
typedef struct {
    AlarmCallbackType Callback;         /**< Alarm callback function */
    TaskType TaskId;                    /**< Task to activate (if callback is NULL) */
    EventMaskType Event;                /**< Event to set (if task-based) */
    boolean Autostart;                  /**< TRUE if alarm starts automatically */
    TickType InitialTicks;              /**< Initial expiry time */
    TickType CycleTicks;                /**< Cycle time (0 for one-shot) */
} Os_AlarmConfigType;

/** Alarm Control Block (Runtime State) */
typedef struct {
    boolean Active;                     /**< TRUE if alarm is running */
    TickType ExpiryTick;                /**< Absolute tick when alarm expires */
    TickType CycleTicks;                /**< Cycle time (0 for one-shot) */
    AlarmCallbackType Callback;         /**< Alarm callback */
    TaskType TaskId;                    /**< Task to activate */
    EventMaskType Event;                /**< Event to set */
} Os_AlarmControlBlockType;

/** Resource Control Block */
typedef struct {
    boolean Locked;                     /**< TRUE if resource is locked */
    TaskType Owner;                     /**< Task currently holding resource */
    uint8 SavedPriority;                /**< Priority before resource acquisition */
} Os_ResourceControlBlockType;

/** OS Configuration Structure */
typedef struct {
    const Os_TaskConfigType* Tasks;     /**< Array of task configurations */
    uint8 TaskCount;                    /**< Number of configured tasks */
    const Os_AlarmConfigType* Alarms;   /**< Array of alarm configurations */
    uint8 AlarmCount;                   /**< Number of configured alarms */
    uint8 ResourceCount;                /**< Number of resources */
} Os_ConfigType;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize the Operating System
 * @param[in] Config Pointer to OS configuration
 */
void Os_Init(const Os_ConfigType* Config);

/**
 * @brief Start the Operating System (never returns)
 * @details Initializes hardware, starts scheduler, begins task execution
 */
void Os_Start(void) __attribute__((noreturn));

/**
 * @brief Shutdown the Operating System
 * @param[in] Error Error code (E_OS_OK for normal shutdown)
 */
void Os_Shutdown(StatusType Error);

/*==================================================================================================
*                                    TASK MANAGEMENT
==================================================================================================*/

/**
 * @brief Activate a task (make it ready to run)
 * @param[in] TaskId Task identifier
 * @return E_OS_OK on success, error code otherwise
 */
StatusType Os_ActivateTask(TaskType TaskId);

/**
 * @brief Terminate the calling task
 * @return E_OS_OK on success (never returns if successful)
 */
StatusType Os_TerminateTask(void);

/**
 * @brief Yield CPU to scheduler (task remains ready)
 * @return E_OS_OK on success
 */
StatusType Os_Schedule(void);

/**
 * @brief Get current task ID
 * @param[out] TaskId Pointer to store current task ID
 * @return E_OS_OK on success
 */
StatusType Os_GetTaskID(TaskType* TaskId);

/**
 * @brief Get task state
 * @param[in] TaskId Task identifier
 * @param[out] State Pointer to store task state
 * @return E_OS_OK on success
 */
StatusType Os_GetTaskState(TaskType TaskId, TaskStateType* State);

/*==================================================================================================
*                                    EVENT MANAGEMENT
==================================================================================================*/

/**
 * @brief Set events for a task
 * @param[in] TaskId Task identifier
 * @param[in] Mask Event mask to set
 * @return E_OS_OK on success
 */
StatusType Os_SetEvent(TaskType TaskId, EventMaskType Mask);

/**
 * @brief Clear events for calling task
 * @param[in] Mask Event mask to clear
 * @return E_OS_OK on success
 */
StatusType Os_ClearEvent(EventMaskType Mask);

/**
 * @brief Get events for calling task
 * @param[out] Mask Pointer to store event mask
 * @return E_OS_OK on success
 */
StatusType Os_GetEvent(EventMaskType* Mask);

/**
 * @brief Wait for events (blocks until event occurs)
 * @param[in] Mask Event mask to wait for
 * @return E_OS_OK on success
 */
StatusType Os_WaitEvent(EventMaskType Mask);

/*==================================================================================================
*                                    ALARM MANAGEMENT
==================================================================================================*/

/**
 * @brief Set an alarm to expire after specified ticks
 * @param[in] AlarmId Alarm identifier
 * @param[in] Increment Ticks until expiry
 * @param[in] Cycle Cycle time (0 for one-shot alarm)
 * @return E_OS_OK on success
 */
StatusType Os_SetRelAlarm(AlarmType AlarmId, TickType Increment, TickType Cycle);

/**
 * @brief Set an alarm to expire at absolute tick
 * @param[in] AlarmId Alarm identifier
 * @param[in] Start Absolute tick for expiry
 * @param[in] Cycle Cycle time (0 for one-shot alarm)
 * @return E_OS_OK on success
 */
StatusType Os_SetAbsAlarm(AlarmType AlarmId, TickType Start, TickType Cycle);

/**
 * @brief Cancel an alarm
 * @param[in] AlarmId Alarm identifier
 * @return E_OS_OK on success
 */
StatusType Os_CancelAlarm(AlarmType AlarmId);

/**
 * @brief Get alarm status
 * @param[in] AlarmId Alarm identifier
 * @param[out] Tick Pointer to store remaining ticks until expiry
 * @return E_OS_OK if active, E_OS_NOFUNC if not active
 */
StatusType Os_GetAlarm(AlarmType AlarmId, TickType* Tick);

/*==================================================================================================
*                                    RESOURCE MANAGEMENT
==================================================================================================*/

/**
 * @brief Acquire a resource (mutex)
 * @param[in] ResId Resource identifier
 * @return E_OS_OK on success
 * @note Uses Priority Ceiling Protocol to prevent priority inversion
 */
StatusType Os_GetResource(ResourceType ResId);

/**
 * @brief Release a resource (mutex)
 * @param[in] ResId Resource identifier
 * @return E_OS_OK on success
 */
StatusType Os_ReleaseResource(ResourceType ResId);

/*==================================================================================================
*                                    INTERRUPT MANAGEMENT
==================================================================================================*/

/**
 * @brief Suspend all interrupts (disable global interrupts)
 */
void Os_SuspendAllInterrupts(void);

/**
 * @brief Resume all interrupts (enable global interrupts)
 */
void Os_ResumeAllInterrupts(void);

/**
 * @brief Suspend OS interrupts (disable only OS-managed interrupts)
 */
void Os_SuspendOSInterrupts(void);

/**
 * @brief Resume OS interrupts (enable only OS-managed interrupts)
 */
void Os_ResumeOSInterrupts(void);

/**
 * @brief Disable all interrupts (critical section)
 */
void Os_DisableAllInterrupts(void);

/**
 * @brief Enable all interrupts
 */
void Os_EnableAllInterrupts(void);

/*==================================================================================================
*                                    TIME MANAGEMENT
==================================================================================================*/

/**
 * @brief Get current system tick count
 * @return Current tick count (increments every OS_SYSTEM_TIMER_MS)
 */
TickType Os_GetTickCount(void);

/**
 * @brief System tick handler (called from SysTick_Handler)
 * @note Must be called every OS_SYSTEM_TIMER_MS milliseconds
 */
void Os_SystemTickHandler(void);

/*==================================================================================================
*                                    HOOK FUNCTIONS
==================================================================================================*/

/**
 * @brief Startup hook (called before scheduler starts)
 * @note User-defined function, called once during Os_Start()
 */
extern void Os_StartupHook(void);

/**
 * @brief Shutdown hook (called during Os_Shutdown())
 * @param[in] Error Shutdown error code
 * @note User-defined function
 */
extern void Os_ShutdownHook(StatusType Error);

/**
 * @brief Error hook (called when OS error occurs)
 * @param[in] Error Error code
 * @note User-defined function
 */
extern void Os_ErrorHook(StatusType Error);

/**
 * @brief Pre-task hook (called before task activation)
 * @param[in] TaskId Task being activated
 * @note User-defined function (optional)
 */
extern void Os_PreTaskHook(TaskType TaskId);

/**
 * @brief Post-task hook (called after task terminates)
 * @param[in] TaskId Task that terminated
 * @note User-defined function (optional)
 */
extern void Os_PostTaskHook(TaskType TaskId);

/*==================================================================================================
*                                    SCHEDULER FUNCTIONS
==================================================================================================*/

/**
 * @brief Trigger scheduler (internal function)
 * @details Selects highest priority ready task and performs context switch
 */
void Os_Scheduler(void);

/**
 * @brief Idle task (runs when no other tasks are ready)
 * @details Low-power mode, background processing
 */
void Os_IdleTask(void);

#endif /* OS_H */
