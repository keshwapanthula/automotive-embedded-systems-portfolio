/**
 * @file safety_monitor.h
 * @brief ASIL-D Safety Monitoring Module Header
 * @version 4.0
 * @date 2025
 * 
 * Gentex Corporation - Safety Monitor Interface
 */

#ifndef SAFETY_MONITOR_H
#define SAFETY_MONITOR_H

#include "Std_Types.h"
#include "safety_critical_mirror.h"

/* Safety Monitor States */
typedef enum {
    SAFETY_MONITOR_INIT = 0,
    SAFETY_MONITOR_OPERATIONAL,
    SAFETY_MONITOR_DEGRADED,
    SAFETY_MONITOR_SAFE_STATE,
    SAFETY_MONITOR_FAULT
} safety_monitor_state_t;

/* Safety Monitor Configuration */
typedef struct {
    uint8 max_fault_count;
    uint16 critical_fault_timeout_ms;
    uint16 plausibility_timeout_ms;
    uint16 watchdog_timeout_ms;
    uint16 data_integrity_check_period_ms;
} safety_monitor_config_t;

/* Constants */
#define MAX_DIMMING_ERROR               10U
#define MAX_POSITION_ERROR              5U
#define MAX_POSITION_RESPONSE_TIME_MS   500U
#define MAX_COMMAND_AGE_MS             1000U
#define MIN_SAFE_DIMMING_LEVEL         64U
#define MAX_SAFE_DIMMING_LEVEL         192U
#define MAX_SAFETY_VIOLATIONS          100U

/* Function prototypes */
mirror_result_t SafetyMonitor_Initialize(safety_monitoring_t* monitor);
void SafetyMonitor_Execute(safety_monitoring_t* monitor, const mirror_control_data_t* control_data);
void SafetyMonitor_ReportFault(safety_fault_code_t fault_code, uint32 fault_data);
boolean SafetyMonitor_SelfTest(safety_monitoring_t* monitor);
dimming_level_t SafetyMonitor_ApplyDimmingLimits(dimming_level_t dimming_level);
boolean SafetyMonitor_IsCriticalFaultActive(const safety_monitoring_t* monitor);
safety_fault_code_t SafetyMonitor_GetActiveFault(const safety_monitoring_t* monitor);
boolean SafetyMonitor_IsDegradedModeRequired(const safety_monitoring_t* monitor);
void SafetyMonitor_InitializeDataIntegrity(const void* data);
boolean SafetyMonitor_VerifyDataIntegrity(const void* data);
boolean SafetyMonitor_VerifyASILCompliance(const safety_monitoring_t* monitor);
void SafetyMonitor_EnableContinuousMode(safety_monitoring_t* monitor);
uint8 SafetyMonitor_GetFaultCount(const safety_monitoring_t* monitor);

/* Internal function prototypes */
safety_monitoring_t* SafetyMonitor_GetInstance(void);
mirror_result_t SafetyMonitor_InitializeDualChannel(void);
boolean SafetyMonitor_PerformRecoveryTest(void);
void SafetyMonitor_CheckSensorVoltage(safety_monitoring_t* monitor, const light_sensor_data_t* sensor);
void SafetyMonitor_CheckActuatorStuck(safety_monitoring_t* monitor, const mirror_control_data_t* control_data);
uint32 SafetyMonitor_CalculateChecksum(const void* data, uint32 size);
void SafetyMonitor_StoreDataChecksum(uint32 checksum);
uint32 SafetyMonitor_GetStoredChecksum(void);
void SafetyMonitor_InitializeSequenceNumber(void);
boolean SafetyMonitor_TestMemoryIntegrity(void);
boolean SafetyMonitor_TestFaultReporting(safety_monitoring_t* monitor);
boolean SafetyMonitor_TestTimingValidation(void);
boolean SafetyMonitor_TestDataIntegrity(void);
boolean SafetyMonitor_TestDualChannelMonitoring(void);

#endif /* SAFETY_MONITOR_H */