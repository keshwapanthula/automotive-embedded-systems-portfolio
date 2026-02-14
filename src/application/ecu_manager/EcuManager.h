/**
 * @file EcuManager.h
 * @brief High-Level ECU System Manager - Live Example Implementation
 * @details Production-ready ECU coordination and system management
 * @version 1.0.0
 * @date 2026-01-19
 * 
 * @note Coordinates all ECU subsystems (BMS, Safety, Communication, Diagnostics)
 * @note Safety classification: ASIL-C
 * @note Real-time system coordination and health monitoring
 */

#ifndef ECU_MANAGER_H
#define ECU_MANAGER_H

#include "Std_Types.h"
#include "BatteryManagement.h"
#include "SafetyMonitor.h"
#include "CanCommunication.h"
#include "DiagnosticManager.h"
#include "EcuM.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/** @brief ECU Manager module ID */
#define ECU_MANAGER_MODULE_ID           (200U)

/** @brief ECU Manager version */
#define ECU_MANAGER_VERSION_MAJOR       (1U)
#define ECU_MANAGER_VERSION_MINOR       (0U)
#define ECU_MANAGER_VERSION_PATCH       (0U)

/** @brief System health check interval (ms) */
#define ECU_HEALTH_CHECK_INTERVAL_MS    (100U)

/** @brief Maximum subsystem error count */
#define ECU_MAX_SUBSYSTEM_ERRORS        (5U)

/** @brief Performance monitoring interval */
#define ECU_PERFORMANCE_CHECK_INTERVAL  (1000U)

/** @brief System initialization timeout */
#define ECU_INIT_TIMEOUT_MS            (5000U)

/** @brief Watchdog timeout value */
#define ECU_WATCHDOG_TIMEOUT_MS        (200U)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/**
 * @brief ECU system operation modes
 */
typedef enum
{
    ECU_MODE_INIT = 0U,                     /**< System initialization */
    ECU_MODE_STARTUP = 1U,                  /**< System startup sequence */
    ECU_MODE_NORMAL_OPERATION = 2U,         /**< Normal operation mode */
    ECU_MODE_DEGRADED_OPERATION = 3U,       /**< Degraded/limp mode operation */
    ECU_MODE_DIAGNOSTIC = 4U,               /**< Diagnostic mode */
    ECU_MODE_MANUFACTURING = 5U,            /**< Manufacturing test mode */
    ECU_MODE_EMERGENCY_SAFE = 6U,           /**< Emergency safe mode */
    ECU_MODE_SHUTDOWN = 7U,                 /**< System shutdown */
    ECU_MODE_ERROR = 8U                     /**< System error state */
} EcuManager_OperationModeType;

/**
 * @brief System health status enumeration
 */
typedef enum
{
    ECU_HEALTH_UNKNOWN = 0U,                /**< Health status unknown */
    ECU_HEALTH_GOOD = 1U,                   /**< All systems healthy */
    ECU_HEALTH_WARNING = 2U,                /**< Minor issues detected */
    ECU_HEALTH_DEGRADED = 3U,               /**< Significant issues, degraded operation */
    ECU_HEALTH_CRITICAL = 4U,               /**< Critical issues, emergency mode */
    ECU_HEALTH_FAILURE = 5U                 /**< System failure, shutdown required */
} EcuManager_HealthStatusType;

/**
 * @brief Subsystem identifiers
 */
typedef enum
{
    ECU_SUBSYSTEM_BMS = 0U,                 /**< Battery Management System */
    ECU_SUBSYSTEM_SAFETY = 1U,              /**< Safety Monitor */
    ECU_SUBSYSTEM_COMMUNICATION = 2U,       /**< CAN Communication */
    ECU_SUBSYSTEM_DIAGNOSTICS = 3U,         /**< Diagnostic Manager */
    ECU_SUBSYSTEM_POWER_MANAGEMENT = 4U,    /**< Power Management */
    ECU_SUBSYSTEM_THERMAL_MANAGEMENT = 5U,  /**< Thermal Management */
    ECU_SUBSYSTEM_COUNT                     /**< Number of subsystems */
} EcuManager_SubsystemType;

/**
 * @brief System performance metrics
 */
typedef enum
{
    ECU_PERF_CPU_USAGE = 0U,                /**< CPU utilization percentage */
    ECU_PERF_MEMORY_USAGE = 1U,             /**< Memory utilization */
    ECU_PERF_CAN_LOAD = 2U,                 /**< CAN bus load */
    ECU_PERF_TASK_OVERRUNS = 3U,            /**< Task timing overruns */
    ECU_PERF_ERROR_COUNT = 4U,              /**< Total error count */
    ECU_PERF_METRICS_COUNT                  /**< Number of performance metrics */
} EcuManager_PerformanceMetricType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief Subsystem health information
 */
typedef struct
{
    EcuManager_SubsystemType SubsystemId;   /**< Subsystem identifier */
    EcuManager_HealthStatusType Health;     /**< Current health status */
    uint32 LastUpdateTime;                  /**< Last health update timestamp */
    uint16 ErrorCount;                      /**< Number of errors detected */
    uint16 WarningCount;                    /**< Number of warnings detected */
    boolean IsInitialized;                  /**< Initialization status */
    boolean IsOperational;                  /**< Operational status */
    const char* StatusMessage;              /**< Human-readable status */
} EcuManager_SubsystemInfoType;

/**
 * @brief System performance data
 */
typedef struct
{
    uint8 CpuUsagePercent;                  /**< CPU usage percentage */
    uint32 MemoryUsedBytes;                 /**< Memory usage in bytes */
    uint32 MemoryTotalBytes;                /**< Total memory available */
    uint8 CanBusLoadPercent;                /**< CAN bus load percentage */
    uint32 TaskOverrunCount;                /**< Task timing violations */
    uint32 TotalErrorCount;                 /**< Total system errors */
    uint32 SystemUptimeMs;                  /**< System uptime in milliseconds */
    float AverageLoopTime;                  /**< Average main loop execution time */
} EcuManager_PerformanceDataType;

/**
 * @brief Vehicle state information
 */
typedef struct
{
    boolean IgnitionOn;                     /**< Ignition switch state */
    boolean EngineRunning;                  /**< Engine running status */
    boolean VehicleMoving;                  /**< Vehicle in motion */
    float VehicleSpeed;                     /**< Vehicle speed (km/h) */
    uint8 GearPosition;                     /**< Current gear position */
    boolean BrakePedalPressed;              /**< Brake pedal status */
    boolean AcceleratorPressed;             /**< Accelerator pedal status */
} EcuManager_VehicleStateType;

/**
 * @brief ECU Manager system context
 */
typedef struct
{
    EcuManager_OperationModeType CurrentMode;           /**< Current operation mode */
    EcuManager_OperationModeType RequestedMode;         /**< Requested operation mode */
    EcuManager_HealthStatusType OverallHealth;          /**< Overall system health */
    EcuManager_SubsystemInfoType Subsystems[ECU_SUBSYSTEM_COUNT]; /**< Subsystem information */
    EcuManager_PerformanceDataType Performance;         /**< Performance metrics */
    EcuManager_VehicleStateType VehicleState;           /**< Vehicle state */
    uint32 SystemStartTime;                             /**< System start timestamp */
    uint32 LastHealthCheckTime;                         /**< Last health check timestamp */
    uint32 LastPerformanceCheckTime;                    /**< Last performance check timestamp */
    uint32 ModeTransitionCount;                         /**< Number of mode transitions */
    boolean EmergencyShutdownRequested;                 /**< Emergency shutdown flag */
    boolean SystemInitialized;                          /**< System initialization complete */
    uint32 WatchdogCounter;                             /**< Watchdog refresh counter */
} EcuManager_ContextType;

/**
 * @brief Error recovery action function pointer
 */
typedef Std_ReturnType (*EcuManager_ErrorRecoveryFuncType)(EcuManager_SubsystemType subsystem,
                                                           uint16 errorCode);

/**
 * @brief Mode transition callback function pointer
 */
typedef void (*EcuManager_ModeTransitionCallbackType)(EcuManager_OperationModeType fromMode,
                                                      EcuManager_OperationModeType toMode);

/**
 * @brief ECU Manager configuration structure
 */
typedef struct
{
    uint32 HealthCheckIntervalMs;                       /**< Health monitoring interval */
    uint32 PerformanceCheckIntervalMs;                  /**< Performance monitoring interval */
    uint8 MaxSubsystemErrors;                           /**< Maximum allowed subsystem errors */
    uint32 WatchdogTimeoutMs;                           /**< Watchdog timeout value */
    boolean EnablePerformanceMonitoring;                /**< Performance monitoring enable */
    boolean EnableEmergencyMode;                        /**< Emergency mode capability */
    EcuManager_ErrorRecoveryFuncType ErrorRecoveryFunc; /**< Error recovery function */
    EcuManager_ModeTransitionCallbackType ModeCallback; /**< Mode transition callback */
} EcuManager_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/** @brief ECU Manager configuration */
extern const EcuManager_ConfigType EcuManager_Config;

/** @brief ECU Manager system context */
extern EcuManager_ContextType EcuManager_Context;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize ECU Manager
 * @details Initialize the high-level ECU management system
 * @param[in] ConfigPtr Pointer to configuration structure
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre None
 * @post ECU Manager is initialized
 * @implements EcuManager_Init_Activity
 */
Std_ReturnType EcuManager_Init(const EcuManager_ConfigType* ConfigPtr);

/**
 * @brief Start ECU Manager operation
 * @details Start all subsystems and enter normal operation
 * @param void
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU Manager is initialized
 * @post System enters normal operation mode
 * @implements EcuManager_Start_Activity
 */
Std_ReturnType EcuManager_Start(void);

/**
 * @brief Request operation mode change
 * @details Request transition to a specific operation mode
 * @param[in] RequestedMode Target operation mode
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU Manager is running
 * @post Mode transition requested
 * @implements EcuManager_RequestMode_Activity
 */
Std_ReturnType EcuManager_RequestMode(EcuManager_OperationModeType RequestedMode);

/**
 * @brief Get current operation mode
 * @details Retrieve the current ECU operation mode
 * @param void
 * @return EcuManager_OperationModeType Current operation mode
 * @pre ECU Manager is initialized
 * @post None
 * @implements EcuManager_GetMode_Activity
 */
EcuManager_OperationModeType EcuManager_GetMode(void);

/**
 * @brief Get system health status
 * @details Retrieve overall system health information
 * @param void
 * @return EcuManager_HealthStatusType Current health status
 * @pre ECU Manager is initialized
 * @post None
 * @implements EcuManager_GetHealth_Activity
 */
EcuManager_HealthStatusType EcuManager_GetHealth(void);

/**
 * @brief Get subsystem information
 * @details Retrieve detailed information about a specific subsystem
 * @param[in] SubsystemId Subsystem identifier
 * @param[out] SubsystemInfo Pointer to subsystem information structure
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU Manager is initialized
 * @post Subsystem information retrieved
 * @implements EcuManager_GetSubsystemInfo_Activity
 */
Std_ReturnType EcuManager_GetSubsystemInfo(EcuManager_SubsystemType SubsystemId,
                                          EcuManager_SubsystemInfoType* SubsystemInfo);

/**
 * @brief Get performance metrics
 * @details Retrieve system performance data
 * @param[out] PerformanceData Pointer to performance data structure
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU Manager is initialized
 * @post Performance data retrieved
 * @implements EcuManager_GetPerformance_Activity
 */
Std_ReturnType EcuManager_GetPerformance(EcuManager_PerformanceDataType* PerformanceData);

/**
 * @brief Update vehicle state
 * @details Update the current vehicle state information
 * @param[in] VehicleState Pointer to vehicle state structure
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU Manager is initialized
 * @post Vehicle state updated
 * @implements EcuManager_UpdateVehicleState_Activity
 */
Std_ReturnType EcuManager_UpdateVehicleState(const EcuManager_VehicleStateType* VehicleState);

/**
 * @brief Request emergency shutdown
 * @details Request immediate emergency shutdown of the system
 * @param[in] Reason Shutdown reason code
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU Manager is running
 * @post Emergency shutdown sequence initiated
 * @implements EcuManager_EmergencyShutdown_Activity
 */
Std_ReturnType EcuManager_EmergencyShutdown(uint16 Reason);

/**
 * @brief Report subsystem error
 * @details Report an error from a subsystem to the ECU Manager
 * @param[in] SubsystemId Subsystem that reported the error
 * @param[in] ErrorCode Specific error code
 * @param[in] ErrorSeverity Error severity level
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU Manager is initialized
 * @post Error recorded and recovery initiated if needed
 * @implements EcuManager_ReportError_Activity
 */
Std_ReturnType EcuManager_ReportError(EcuManager_SubsystemType SubsystemId,
                                     uint16 ErrorCode,
                                     uint8 ErrorSeverity);

/**
 * @brief Trigger subsystem recovery
 * @details Initiate recovery procedure for a failed subsystem
 * @param[in] SubsystemId Subsystem to recover
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU Manager is running
 * @post Recovery procedure initiated
 * @implements EcuManager_RecoverSubsystem_Activity
 */
Std_ReturnType EcuManager_RecoverSubsystem(EcuManager_SubsystemType SubsystemId);

/**
 * @brief Main ECU Manager function
 * @details Cyclic function for system coordination and monitoring
 * @param void
 * @return void
 * @pre ECU Manager is initialized
 * @post System monitoring cycle completed
 * @implements EcuManager_MainFunction_Activity
 */
void EcuManager_MainFunction(void);

/**
 * @brief ECU Manager watchdog function
 * @details Function to refresh system watchdog
 * @param void
 * @return void
 * @pre ECU Manager is running
 * @post Watchdog refreshed
 * @implements EcuManager_WatchdogRefresh_Activity
 */
void EcuManager_RefreshWatchdog(void);

/**
 * @brief Get system uptime
 * @details Get the system uptime in milliseconds
 * @param void
 * @return uint32 System uptime in milliseconds
 * @pre ECU Manager is initialized
 * @post None
 * @implements EcuManager_GetUptime_Activity
 */
uint32 EcuManager_GetUptime(void);

/**
 * @brief Reset performance counters
 * @details Reset all performance monitoring counters
 * @param void
 * @return void
 * @pre ECU Manager is initialized
 * @post Performance counters reset
 * @implements EcuManager_ResetCounters_Activity
 */
void EcuManager_ResetPerformanceCounters(void);

/**
 * @brief Enter manufacturing test mode
 * @details Enter special manufacturing test mode for production testing
 * @param[in] TestMode Specific test mode to enter
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre ECU Manager is initialized
 * @post Manufacturing test mode entered
 * @implements EcuManager_ManufacturingTest_Activity
 */
Std_ReturnType EcuManager_EnterManufacturingMode(uint8 TestMode);

#endif /* ECU_MANAGER_H */