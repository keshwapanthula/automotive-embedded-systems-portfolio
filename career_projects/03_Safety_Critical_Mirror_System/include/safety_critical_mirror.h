/**
 * @file safety_critical_mirror.h
 * @brief Safety-Critical Rear View Dimmed Mirror System Header
 * @version 4.0
 * @date 2025
 * 
 * Gentex Corporation - Safety-Critical Mirror System
 * ISO 26262 ASIL-D compliant header definitions
 * ASPICE Level 3 compliant software architecture
 */

#ifndef SAFETY_CRITICAL_MIRROR_H
#define SAFETY_CRITICAL_MIRROR_H

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes 
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"          /* AUTOSAR standard types */
#include "Platform_Types.h"     /* Platform specific types */
#include "Compiler.h"           /* Compiler specific definitions */

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SAFETY_MIRROR_VENDOR_ID                43U
#define SAFETY_MIRROR_MODULE_ID               100U
#define SAFETY_MIRROR_AR_RELEASE_MAJOR_VERSION  4U
#define SAFETY_MIRROR_AR_RELEASE_MINOR_VERSION  3U
#define SAFETY_MIRROR_AR_RELEASE_REVISION_VERSION  1U
#define SAFETY_MIRROR_SW_MAJOR_VERSION          4U
#define SAFETY_MIRROR_SW_MINOR_VERSION          0U
#define SAFETY_MIRROR_SW_PATCH_VERSION          0U

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/* Safety Requirements Constants */
#define MAX_CYCLE_TIME_MS                     10U      /* Max execution cycle time */
#define SAFE_DIMMING_LEVEL                   128U      /* Safe dimming level (50%) */
#define EMERGENCY_DIMMING_LEVEL              255U      /* Emergency full dimming */
#define SAFE_MIRROR_POSITION                   0U      /* Safe neutral position */

/* System Performance Constants */
#define MAX_RESPONSE_TIME_MS                 200U      /* REQ-001: Max response time */
#define MIN_MTBF_HOURS                  100000UL       /* REQ-005: Min MTBF */
#define MAX_OPERATING_TEMP_C                  85       /* REQ-004: Max operating temp */
#define MIN_OPERATING_TEMP_C                 -40       /* REQ-004: Min operating temp */

/* Light Sensor Constants */
#define MAX_AMBIENT_LIGHT_LUX           100000UL       /* REQ-003: Max light level */
#define LIGHT_SENSOR_TOLERANCE_PERCENT        5U       /* Plausibility tolerance */

/* Safety Monitor Constants */
#define MAX_FAULT_COUNT                      10U       /* Max faults before safe state */
#define SAFETY_MONITOR_CYCLE_MS              10U       /* Safety monitor execution period */
#define WATCHDOG_TIMEOUT_MS                1000U       /* Watchdog timeout period */

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/* MISRA-C compliance macros */
#define MIRROR_UNUSED_PARAM(x)              ((void)(x))
#define MIRROR_DEBUG_PRINT(fmt, ...)       /* Debug printing macro */

/* Memory protection macros */
#define SAFETY_RAM_SECTION                  __attribute__((section(".safety_ram")))
#define CRITICAL_CODE_SECTION              __attribute__((section(".critical_code")))

/* Boolean definitions for MISRA-C compliance */
#ifndef boolean
typedef unsigned char boolean;
#endif

#ifndef TRUE
#define TRUE                                 1U
#endif

#ifndef FALSE
#define FALSE                                0U
#endif

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/**
 * @brief Mirror System States (ISO 26262 compliant state machine)
 */
typedef enum
{
    MIRROR_STATE_INIT = 0U,          /**< System initialization state */
    MIRROR_STATE_OPERATIONAL,        /**< Normal operational state */
    MIRROR_STATE_SAFE,              /**< Safety state - minimal functionality */
    MIRROR_STATE_DIAGNOSTIC,        /**< Diagnostic mode for maintenance */
    MIRROR_STATE_DEGRADED,          /**< Degraded mode - reduced functionality */
    MIRROR_STATE_FAULT,             /**< Fault state - system error */
    MIRROR_STATE_SHUTDOWN,          /**< Controlled shutdown state */
    MIRROR_STATE_MAX                /**< Maximum state value for validation */
} mirror_system_state_t;

/**
 * @brief Mirror Function Return Codes
 */
typedef enum
{
    MIRROR_OK = 0U,                          /**< Operation successful */
    MIRROR_ERROR_GENERIC,                    /**< Generic error */
    MIRROR_ERROR_INVALID_PARAMS,             /**< Invalid parameters */
    MIRROR_ERROR_HAL_INIT,                   /**< HAL initialization failed */
    MIRROR_ERROR_LIGHT_SENSOR_INIT,          /**< Light sensor init failed */
    MIRROR_ERROR_MIRROR_CONTROL_INIT,        /**< Control initialization failed */
    MIRROR_ERROR_DIAGNOSTICS_INIT,           /**< Diagnostics init failed */
    MIRROR_ERROR_SAFETY_INIT,                /**< Safety monitor init failed */
    MIRROR_ERROR_FMEA_FAILED,                /**< FMEA checks failed */
    MIRROR_ERROR_FMEA_SENSOR,                /**< FMEA sensor test failed */
    MIRROR_ERROR_FMEA_ACTUATOR,              /**< FMEA actuator test failed */
    MIRROR_ERROR_FMEA_POSITION,              /**< FMEA position test failed */
    MIRROR_ERROR_FMEA_SAFETY,                /**< FMEA safety test failed */
    MIRROR_ERROR_FMEA_COMMUNICATION,         /**< FMEA communication failed */
    MIRROR_ERROR_FMEA_POWER,                 /**< FMEA power test failed */
    MIRROR_ERROR_DATA_INTEGRITY,             /**< Data integrity check failed */
    MIRROR_ERROR_SENSOR_FAULT,               /**< Sensor hardware fault */
    MIRROR_ERROR_ACTUATOR_FAULT,             /**< Actuator hardware fault */
    MIRROR_ERROR_COMMUNICATION_FAULT,        /**< Communication fault */
    MIRROR_ERROR_POWER_FAULT,                /**< Power supply fault */
    MIRROR_ERROR_TIMING_VIOLATION,           /**< Real-time constraint violation */
    MIRROR_ERROR_SAFETY_VIOLATION,           /**< Safety requirement violation */
    MIRROR_ERROR_MAX                         /**< Maximum error code */
} mirror_result_t;

/**
 * @brief Safety Integrity Levels (ISO 26262)
 */
typedef enum
{
    ASIL_QM = 0U,                   /**< Quality Management (no ASIL) */
    ASIL_A,                         /**< ASIL-A (lowest automotive safety level) */
    ASIL_B,                         /**< ASIL-B */
    ASIL_C,                         /**< ASIL-C */
    ASIL_D,                         /**< ASIL-D (highest automotive safety level) */
    ASIL_MAX                        /**< Maximum ASIL value */
} safety_integrity_level_t;

/**
 * @brief Safety Fault Codes
 */
typedef enum
{
    SAFETY_FAULT_NONE = 0U,              /**< No active fault */
    SAFETY_FAULT_SENSOR_PLAUSIBILITY,    /**< Sensor reading not plausible */
    SAFETY_FAULT_SENSOR_TOTAL_FAILURE,   /**< Complete sensor failure */
    SAFETY_FAULT_ACTUATOR_STUCK,         /**< Actuator mechanically stuck */
    SAFETY_FAULT_DIMMING_ACTUATOR,       /**< Dimming actuator fault */
    SAFETY_FAULT_POSITION_ACTUATOR,      /**< Position actuator fault */
    SAFETY_FAULT_COMMAND_VALIDATION,     /**< Command validation failed */
    SAFETY_FAULT_TIMING_VIOLATION,       /**< Real-time timing violated */
    SAFETY_FAULT_MEMORY_CORRUPTION,      /**< Memory corruption detected */
    SAFETY_FAULT_COMMUNICATION_TIMEOUT,  /**< Communication timeout */
    SAFETY_FAULT_POWER_VOLTAGE,          /**< Power supply voltage fault */
    SAFETY_FAULT_TEMPERATURE_RANGE,      /**< Temperature out of range */
    SAFETY_FAULT_SELF_TEST_FAILURE,      /**< Built-in self-test failed */
    SAFETY_FAULT_WATCHDOG_RESET,         /**< Watchdog reset occurred */
    SAFETY_FAULT_MAX                     /**< Maximum fault code */
} safety_fault_code_t;

/**
 * @brief Safety Failure Reasons
 */
typedef enum
{
    SAFETY_FAILURE_NONE = 0U,           /**< No safety failure */
    SAFETY_FAILURE_MONITOR_INIT,        /**< Safety monitor init failed */
    SAFETY_FAILURE_INVALID_STATE,       /**< Invalid system state */
    SAFETY_FAILURE_MEMORY,              /**< Memory-related failure */
    SAFETY_FAILURE_UNKNOWN,             /**< Unknown failure reason */
    SAFETY_FAILURE_EMERGENCY,           /**< Emergency shutdown */
    SAFETY_FAILURE_MAX                  /**< Maximum failure reason */
} safety_failure_reason_t;

/**
 * @brief System Requirement IDs for traceability
 */
typedef enum
{
    REQ_001_DIMMING_RESPONSE_TIME = 1U,  /**< Dimming response time < 200ms */
    REQ_002_SAFETY_INTEGRITY,            /**< ASIL-D safety integrity */
    REQ_003_LIGHT_RANGE,                 /**< Ambient light range 0-100k lux */
    REQ_004_TEMP_RANGE,                  /**< Operating temp -40°C to +85°C */
    REQ_005_MTBF,                        /**< MTBF > 100k hours */
    REQ_MAX                              /**< Maximum requirement ID */
} system_requirement_id_t;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief Light Sensor Data Structure
 * Dual redundant sensor readings for safety
 */
typedef struct
{
    uint32 ambient_light_lux;           /**< Ambient light level in lux */
    boolean headlight_detected;         /**< Headlight glare detection */
    uint16 sensor_voltage_mv;           /**< Sensor voltage in mV */
    boolean sensor_valid;               /**< Sensor data validity flag */
    uint32 timestamp_ms;                /**< Reading timestamp */
} light_sensor_data_t;

/**
 * @brief Mirror Position Data
 * X/Y coordinates for mirror positioning
 */
typedef struct
{
    sint16 x_position;                  /**< Horizontal position (-100 to +100) */
    sint16 y_position;                  /**< Vertical position (-100 to +100) */
    uint8 position_tolerance;           /**< Position accuracy tolerance */
    boolean position_valid;             /**< Position data validity */
} mirror_position_t;

/**
 * @brief Dimming Level Type
 * 0 = No dimming, 255 = Maximum dimming
 */
typedef uint8 dimming_level_t;

/**
 * @brief Mirror Control Data
 * Central data structure for control algorithms
 */
typedef struct
{
    light_sensor_data_t light_sensor_primary;   /**< Primary light sensor */
    light_sensor_data_t light_sensor_secondary; /**< Secondary light sensor */
    mirror_position_t current_position;         /**< Current mirror position */
    mirror_position_t target_position;          /**< Target mirror position */
    dimming_level_t current_dimming;            /**< Current dimming level */
    dimming_level_t target_dimming;             /**< Target dimming level */
    boolean driver_settings[8];                /**< Driver preference settings */
    uint8 vehicle_state;                       /**< Vehicle state information */
    uint32 control_cycle_count;                /**< Control execution counter */
    uint32 last_command_time_ms;               /**< Last command timestamp */
} mirror_control_data_t;

/**
 * @brief Safety Monitoring Data Structure
 * ASIL-D compliant safety monitoring
 */
typedef struct
{
    safety_fault_code_t active_faults[MAX_FAULT_COUNT]; /**< Active fault list */
    uint8 fault_count;                                 /**< Number of active faults */
    uint32 fault_timestamps[MAX_FAULT_COUNT];          /**< Fault occurrence times */
    boolean critical_fault_active;                     /**< Critical fault status */
    boolean safety_state_required;                     /**< Safety state required flag */
    uint32 last_safety_check_ms;                       /**< Last safety check time */
    uint32 safety_violations_count;                    /**< Safety violations count */
    boolean continuous_monitoring_enabled;             /**< Continuous monitoring flag */
} safety_monitoring_t;

/**
 * @brief Safety-Critical Data (Protected Memory)
 * ASIL-D data with memory protection
 */
typedef struct
{
    boolean safe_state_active;              /**< Safe state status */
    safety_failure_reason_t safe_state_reason; /**< Reason for safe state */
    uint32 safe_state_timestamp;            /**< Safe state entry time */
    dimming_level_t last_dimming_command;   /**< Last dimming command */
    mirror_position_t last_position_command; /**< Last position command */
    uint32 command_timestamp;               /**< Last command timestamp */
    uint32 data_checksum;                   /**< Data integrity checksum */
    uint32 data_sequence_number;            /**< Sequence number for integrity */
} safety_critical_data_t;

/**
 * @brief System Requirements Structure
 * Traceability to customer requirements
 */
typedef struct
{
    uint16 dimming_response_time_ms;        /**< REQ-001: Max response time */
    safety_integrity_level_t safety_integrity_level; /**< REQ-002: ASIL level */
    uint32 ambient_light_range_lux;         /**< REQ-003: Light sensor range */
    sint8 operating_temp_range_c;           /**< REQ-004: Temperature range */
    uint32 mtbf_hours;                      /**< REQ-005: Mean time between failures */
} system_requirements_t;

/**
 * @brief Performance Metrics Structure
 * System performance monitoring and validation
 */
typedef struct
{
    uint16 average_response_time_ms;        /**< Average system response time */
    uint32 system_uptime_hours;            /**< Total system uptime */
    uint32 fault_free_operating_hours;     /**< Hours without faults */
    float32 availability_percent;          /**< System availability percentage */
    uint32 total_commands_executed;        /**< Total commands processed */
    uint32 successful_commands;            /**< Successfully executed commands */
    float32 command_success_rate;          /**< Command execution success rate */
} performance_metrics_t;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/* No global variables exposed in header - encapsulation principle */

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize Safety-Critical Mirror System
 * @details Initializes all system components with ASIL-D safety checks
 * @pre System power-on self-test completed
 * @post System ready for operational mode
 * @return MIRROR_OK: Initialization successful
 * @return Other: Initialization failed (see mirror_result_t)
 * @implements REQ-002
 */
FUNC(mirror_result_t, AUTOMATIC) MirrorSystem_Initialize(void);

/**
 * @brief Main mirror system execution cycle
 * @details Executes safety-critical control loop every 10ms
 * @pre MirrorSystem_Initialize() completed successfully
 * @post System state updated, safety monitoring performed
 * @implements REQ-001, REQ-002
 */
FUNC(void, AUTOMATIC) MirrorSystem_Main(void);

/**
 * @brief Get current mirror system state
 * @details Returns current system operational state
 * @return Current system state (see mirror_system_state_t)
 */
FUNC(mirror_system_state_t, AUTOMATIC) MirrorSystem_GetState(void);

/**
 * @brief Get safety-critical system data
 * @details Retrieves protected safety data with integrity checking
 * @param[out] data Pointer to store safety-critical data
 * @pre data pointer is valid
 * @post Safety data copied to output parameter
 * @return MIRROR_OK: Data retrieved successfully
 * @return MIRROR_ERROR_INVALID_PARAMS: Invalid pointer
 * @return MIRROR_ERROR_DATA_INTEGRITY: Data integrity check failed
 * @implements REQ-002
 */
FUNC(mirror_result_t, AUTOMATIC) MirrorSystem_GetSafetyData(
    P2VAR(safety_critical_data_t, AUTOMATIC, AUTOMATIC) data);

/**
 * @brief Emergency shutdown for safety-critical situations
 * @details Immediately puts system in safe state
 * @pre None (can be called anytime)
 * @post System in safe state, actuators disabled
 * @implements REQ-002
 */
FUNC(void, AUTOMATIC) MirrorSystem_EmergencyShutdown(void);

/**
 * @brief Validate system requirements compliance
 * @details Checks compliance with all system requirements
 * @return TRUE: All requirements met
 * @return FALSE: One or more requirements violated
 * @implements REQ-001 through REQ-005
 */
FUNC(boolean, AUTOMATIC) MirrorSystem_ValidateRequirements(void);

/*==================================================================================================
*                               INTERNAL FUNCTION PROTOTYPES (Static)
==================================================================================================*/

/**
 * @brief Execute operational mode with full functionality
 * @details ASIL-D implementation with redundant safety checks
 * @pre System in MIRROR_STATE_OPERATIONAL
 * @post Control commands executed with safety validation
 */
static FUNC(void, AUTOMATIC) MirrorSystem_ExecuteOperationalMode(void);

/**
 * @brief Execute control commands with ASIL-D safety validation
 * @param[in] dimming_level Target dimming level
 * @param[in] target_position Target mirror position
 * @pre Parameters validated by calling function
 * @post Commands executed with dual-channel validation
 */
static FUNC(void, AUTOMATIC) MirrorSystem_ExecuteControlCommands(
    VAR(dimming_level_t, AUTOMATIC) dimming_level, 
    VAR(mirror_position_t, AUTOMATIC) target_position);

/**
 * @brief Perform System FMEA (Failure Mode and Effects Analysis)
 * @details Tests all critical failure modes
 * @return MIRROR_OK: All FMEA checks passed
 * @return Other: FMEA check failed (see mirror_result_t)
 * @implements REQ-002 (Safety analysis)
 */
static FUNC(mirror_result_t, AUTOMATIC) MirrorSystem_PerformFMEAChecks(void);

/**
 * @brief Handle critical safety fault (ASIL-D response)
 * @details Must execute within 50ms to meet safety requirements
 * @pre Critical fault detected by safety monitor
 * @post System in safe state, fault logged
 * @implements REQ-002
 */
static FUNC(void, AUTOMATIC) MirrorSystem_HandleCriticalFault(void);

/**
 * @brief Enter safe state (ASIL-D requirement)
 * @param[in] failure_reason Reason for entering safe state
 * @pre None (emergency function)
 * @post System in MIRROR_STATE_SAFE
 * @implements REQ-002
 */
static FUNC(void, AUTOMATIC) MirrorSystem_EnterSafeState(
    VAR(safety_failure_reason_t, AUTOMATIC) failure_reason);

/**
 * @brief Execute degraded mode operations
 * @details Reduced functionality while maintaining safety
 * @pre System in MIRROR_STATE_DEGRADED
 * @post Limited functionality with safety monitoring
 */
static FUNC(void, AUTOMATIC) MirrorSystem_ExecuteDegradedMode(void);

/**
 * @brief Initialize safety-critical data structures
 * @details Protected memory sections for ASIL-D compliance
 * @pre Memory protection available
 * @post Safety data initialized and protected
 */
static FUNC(void, AUTOMATIC) MirrorSystem_InitializeSafetyCriticalData(void);

/**
 * @brief Update system performance metrics
 * @details For continuous improvement and validation
 * @pre System operational
 * @post Performance metrics updated
 */
static FUNC(void, AUTOMATIC) MirrorSystem_UpdatePerformanceMetrics(void);

/*==================================================================================================
*                                      EXTERNAL REFERENCES
==================================================================================================*/

/* Hardware Abstraction Layer */
extern FUNC(mirror_result_t, AUTOMATIC) HAL_InitializeWithSelfTest(void);
extern FUNC(uint32, AUTOMATIC) HAL_GetTimeMs(void);
extern FUNC(void, AUTOMATIC) HAL_RefreshWatchdog(void);
extern FUNC(void, AUTOMATIC) HAL_EnableMemoryProtection(
    P2CONST(void, AUTOMATIC, AUTOMATIC) data_ptr, 
    VAR(uint32, AUTOMATIC) size);

/* Safety Monitor Module */
extern FUNC(mirror_result_t, AUTOMATIC) SafetyMonitor_Initialize(
    P2VAR(safety_monitoring_t, AUTOMATIC, AUTOMATIC) monitor);
extern FUNC(void, AUTOMATIC) SafetyMonitor_Execute(
    P2VAR(safety_monitoring_t, AUTOMATIC, AUTOMATIC) monitor,
    P2CONST(mirror_control_data_t, AUTOMATIC, AUTOMATIC) control_data);

/* System Diagnostics Module */
extern FUNC(mirror_result_t, AUTOMATIC) SystemDiag_Initialize(void);
extern FUNC(void, AUTOMATIC) SystemDiag_Execute(void);

/* CAN Communication */
extern FUNC(void, AUTOMATIC) CAN_SendCriticalFaultMessage(
    VAR(safety_fault_code_t, AUTOMATIC) fault_code);

#endif /* SAFETY_CRITICAL_MIRROR_H */

/*==================================================================================================
*                                          END OF FILE
==================================================================================================*/