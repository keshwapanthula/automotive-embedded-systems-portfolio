/**
 * @file system_diagnostics.h
 * @brief ASPICE-Compliant System Diagnostics Header
 * @version 4.0
 * @date 2025
 * 
 * Gentex Corporation - System Diagnostics Interface
 */

#ifndef SYSTEM_DIAGNOSTICS_H
#define SYSTEM_DIAGNOSTICS_H

#include "Std_Types.h"
#include "safety_critical_mirror.h"

/* Diagnostic States */
typedef enum {
    DIAG_STATE_INIT = 0,
    DIAG_STATE_OPERATIONAL,
    DIAG_STATE_MAINTENANCE,
    DIAG_STATE_FAULT_ANALYSIS,
    DIAG_STATE_DEGRADED
} diagnostic_state_t;

/* Health Status */
typedef enum {
    HEALTH_UNKNOWN = 0,
    HEALTH_OK,
    HEALTH_WARNING,
    HEALTH_DEGRADED,
    HEALTH_FAULT,
    HEALTH_CRITICAL
} health_status_t;

/* Communication Status */
typedef enum {
    COMM_STATUS_UNKNOWN = 0,
    COMM_STATUS_OK,
    COMM_STATUS_WARNING,
    COMM_STATUS_FAULT
} comm_status_t;

/* Power Status */
typedef enum {
    POWER_STATUS_UNKNOWN = 0,
    POWER_STATUS_OK,
    POWER_STATUS_WARNING,
    POWER_STATUS_FAULT
} power_status_t;

/* Temperature Status */
typedef enum {
    TEMP_STATUS_UNKNOWN = 0,
    TEMP_STATUS_OK,
    TEMP_STATUS_WARNING,
    TEMP_STATUS_FAULT
} temp_status_t;

/* Requirement Status */
typedef enum {
    REQ_STATUS_NOT_TESTED = 0,
    REQ_STATUS_MET,
    REQ_STATUS_VIOLATED
} requirement_status_enum_t;

/* Diagnostic Events */
typedef enum {
    DIAG_EVENT_TIMING_VIOLATION = 0,
    DIAG_EVENT_CAN_BUS_FAULT,
    DIAG_EVENT_LIN_BUS_FAULT,
    DIAG_EVENT_DIAG_COMM_FAULT,
    DIAG_EVENT_MAIN_POWER_FAULT,
    DIAG_EVENT_AUX_5V_FAULT,
    DIAG_EVENT_AUX_3V3_FAULT,
    DIAG_EVENT_TEMP_RANGE_FAULT,
    DIAG_EVENT_TEMP_WARNING,
    DIAG_EVENT_REQ_VIOLATION,
    DIAG_EVENT_CRITICAL_FAULT,
    DIAG_EVENT_EMERGENCY,
    DIAG_EVENT_HEALTH_RESTORED,
    DIAG_EVENT_HEALTH_ASSESSMENT,
    DIAG_EVENT_REQ_VALIDATION_COMPLETE,
    DIAG_EVENT_STATE_ERROR,
    DIAG_EVENT_FUNCTIONS_DISABLED
} diagnostic_event_t;

/* System Health Structure */
typedef struct {
    health_status_t overall_health_status;
    comm_status_t can_bus_status;
    comm_status_t lin_bus_status;
    comm_status_t diagnostic_comm_status;
    power_status_t main_power_status;
    power_status_t aux_5v_status;
    power_status_t aux_3v3_status;
    temp_status_t temperature_status;
    uint16 main_voltage_mv;
    uint16 aux_5v_voltage_mv;
    uint16 aux_3v3_voltage_mv;
    sint16 internal_temp_c;
    sint16 ambient_temp_c;
    boolean thermal_derating_active;
    boolean maintenance_due;
    boolean emergency_active;
    uint32 startup_time_ms;
    uint32 last_health_check_ms;
    uint32 last_comm_test_ms;
    uint32 last_power_test_ms;
    uint32 health_restored_time_ms;
    uint32 last_metrics_update_ms;
    uint32 timing_violations;
    
    struct {
        boolean light_sensor_ok;
        boolean sensor_redundancy_ok;
    } sensor_health;
    
    struct {
        boolean dimming_actuator_ok;
        boolean position_actuator_ok;
    } actuator_health;
} system_health_t;

/* System Statistics Structure */
typedef struct {
    uint32 startup_time_ms;
    uint32 total_operating_time_ms;
    uint32 total_fault_count;
    uint32 critical_fault_count;
    uint32 emergency_event_count;
    uint32 calculated_mtbf_hours;
    uint32 last_mtbf_calculation_ms;
    uint32 last_critical_fault_time_ms;
    uint32 last_emergency_time_ms;
    uint32 operational_cycles;
    uint32 last_operational_check_ms;
} system_statistics_t;

/* Diagnostic Configuration */
typedef struct {
    uint16 diagnostic_cycle_ms;
    uint16 health_check_period_ms;
    uint32 maintenance_check_period_ms;
    uint32 mtbf_calculation_period_ms;
    uint32 requirement_validation_period_ms;
} system_diag_config_t;

/* Diagnostic Data Structure */
typedef struct {
    boolean event_logging_enabled;
    boolean performance_monitoring_enabled;
    boolean maintenance_monitoring_enabled;
    boolean critical_monitoring_only;
} diagnostic_data_t;

/* Requirement Status Structure */
typedef struct {
    system_requirement_id_t requirement_id;
    requirement_status_enum_t status;
    uint32 last_validation_time;
    uint32 validation_count;
    uint32 violation_count;
    uint32 last_violation_time;
} requirement_status_t;

/* Constants */
#define MAINTENANCE_INTERVAL_HOURS        8000U
#define MAX_FAULTS_BEFORE_MAINTENANCE     50U
#define MIN_SUCCESS_RATE_FOR_MAINTENANCE  95.0f

/* Critical Fault/Emergency Record Structures */
typedef struct {
    safety_fault_code_t fault_code;
    uint32 timestamp;
    mirror_system_state_t system_state;
    uint32 operating_hours;
    uint32 sequence_number;
} critical_fault_record_t;

typedef struct {
    safety_fault_code_t fault_code;
    uint32 timestamp;
    mirror_system_state_t system_state;
    uint32 emergency_sequence_number;
} emergency_event_record_t;

/* Function prototypes */
mirror_result_t SystemDiag_Initialize(void);
void SystemDiag_Execute(void);
boolean SystemDiag_TestCommunication(void);
boolean SystemDiag_TestPowerSupply(void);
boolean SystemDiag_VerifyTemperatureRange(sint8 max_temp_range_c);
boolean SystemDiag_IsMaintenanceRequired(void);
boolean SystemDiag_IsSystemHealthRestored(void);
void SystemDiag_LogCriticalFault(safety_fault_code_t fault_code, uint32 timestamp);
void SystemDiag_ReportRequirementViolation(system_requirement_id_t requirement_id);
void SystemDiag_UpdateMetrics(const performance_metrics_t* metrics);
uint32 SystemDiag_GetMTBF(void);
void SystemDiag_DisableNonCriticalFunctions(void);
void SystemDiag_LogEmergencyEvent(safety_fault_code_t fault_code, uint32 timestamp);
void SystemDiag_LogDiagnosticEvent(diagnostic_event_t event, uint32 data);
mirror_result_t SystemDiag_InitializeEventLog(void);
boolean SystemDiag_IsCriticalRequirement(system_requirement_id_t requirement_id);
boolean SystemDiag_CheckComponentWear(void);
void SystemDiag_EnableThermalDerating(sint16 temperature_c);
void SystemDiag_DisableThermalDerating(void);
boolean SystemDiag_TestCANBus(void);
boolean SystemDiag_TestLINBus(void);
boolean SystemDiag_TestDiagnosticComm(void);
boolean SystemDiag_TestTemperatureMonitoring(void);
void SystemDiag_AssessSensorHealth(void);
void SystemDiag_AssessActuatorHealth(void);
boolean SystemDiag_ValidateSafetyIntegrity(void);
boolean SystemDiag_ValidateLightSensorRange(void);
void SystemDiag_CalculatePerformanceTrends(void);
void SystemDiag_CheckPerformanceDegradation(void);
void SystemDiag_StoreMetricsHistory(const performance_metrics_t* metrics);

/* HAL function prototypes */
uint16 HAL_ReadMainSupplyVoltage(void);
uint16 HAL_ReadAux5VSupply(void);
uint16 HAL_ReadAux3V3Supply(void);
sint16 HAL_ReadInternalTemperature(void);
sint16 HAL_ReadAmbientTemperature(void);
void HAL_DisableNonCriticalFunctions(void);
void HAL_SetEmergencyDimming(dimming_level_t level);
void HAL_StoreCriticalFaultRecord(const critical_fault_record_t* record);
void HAL_StoreEmergencyRecord(const emergency_event_record_t* record);
void HAL_ResetSystemTiming(void);

#endif /* SYSTEM_DIAGNOSTICS_H */