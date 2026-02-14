/**
 * @file safety_critical_mirror.c
 * @brief Safety-Critical Rear View Dimmed Mirror System
 * @version 4.0
 * @date 2025
 * 
 * Gentex Corporation - Safety-Critical Mirror System Implementation
 * Compliant with ISO 26262 ASIL-D and ASPICE standards
 * System-level design for automotive rear view mirror with dimming control
 */

#include "safety_critical_mirror.h"
#include "safety_monitor.h"
#include "mirror_control.h"
#include "light_sensor.h"
#include "actuator_control.h"
#include "system_diagnostics.h"

/* Safety-Critical System State */
static mirror_system_state_t g_mirror_state = MIRROR_STATE_INIT;
static mirror_control_data_t g_control_data = {0};
static safety_monitoring_t g_safety_monitor = {0};

/* ASIL-D Safety Variables with memory protection */
static safety_critical_data_t g_safety_data __attribute__((section(".safety_ram"))) = {0};

/* System Requirements Traceability */
static system_requirements_t g_system_requirements = {
    .dimming_response_time_ms = 200,    /* REQ-001: Dimming response < 200ms */
    .safety_integrity_level = ASIL_D,   /* REQ-002: ASIL-D safety level */
    .ambient_light_range_lux = 100000,  /* REQ-003: 0-100k lux range */
    .operating_temp_range_c = 85,       /* REQ-004: -40°C to +85°C */
    .mtbf_hours = 100000               /* REQ-005: MTBF > 100k hours */
};

/**
 * @brief Initialize Safety-Critical Mirror System
 * @return MIRROR_OK on success, error code on failure
 */
mirror_result_t MirrorSystem_Initialize(void)
{
    mirror_result_t result = MIRROR_OK;
    
    /* Initialize safety monitor first (ASIL-D requirement) */
    result = SafetyMonitor_Initialize(&g_safety_monitor);
    if (result != MIRROR_OK)
    {
        /* Safety monitor failure is critical - enter safe state */
        MirrorSystem_EnterSafeState(SAFETY_FAILURE_MONITOR_INIT);
        return MIRROR_ERROR_SAFETY_INIT;
    }
    
    /* Initialize hardware abstraction layer with built-in self-test */
    result = HAL_InitializeWithSelfTest();
    if (result != MIRROR_OK)
    {
        return MIRROR_ERROR_HAL_INIT;
    }
    
    /* Initialize light sensor with redundancy */
    result = LightSensor_Initialize();
    if (result != MIRROR_OK)
    {
        return MIRROR_ERROR_LIGHT_SENSOR_INIT;
    }
    
    /* Initialize mirror control actuators */
    result = MirrorControl_Initialize();
    if (result != MIRROR_OK)
    {
        return MIRROR_ERROR_MIRROR_CONTROL_INIT;
    }
    
    /* Initialize system diagnostics */
    result = SystemDiag_Initialize();
    if (result != MIRROR_OK)
    {
        return MIRROR_ERROR_DIAGNOSTICS_INIT;
    }
    
    /* Perform system-level FMEA checks */
    result = MirrorSystem_PerformFMEAChecks();
    if (result != MIRROR_OK)
    {
        return MIRROR_ERROR_FMEA_FAILED;
    }
    
    /* Initialize safety-critical data structures */
    MirrorSystem_InitializeSafetyCriticalData();
    
    g_mirror_state = MIRROR_STATE_OPERATIONAL;
    
    MIRROR_DEBUG_PRINT("Safety-Critical Mirror System initialized successfully");
    
    return MIRROR_OK;
}

/**
 * @brief Main mirror system execution (called every 10ms)
 * Implements safety-critical real-time control loop
 */
void MirrorSystem_Main(void)
{
    static uint32_t cycle_counter = 0;
    static uint32_t last_cycle_time = 0;
    uint32_t current_time = HAL_GetTimeMs();
    
    /* Monitor execution timing (ASIL-D requirement) */
    uint32_t cycle_time = current_time - last_cycle_time;
    if (cycle_time > MAX_CYCLE_TIME_MS)
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_TIMING_VIOLATION, cycle_time);
    }
    last_cycle_time = current_time;
    
    /* Execute safety monitoring first */
    SafetyMonitor_Execute(&g_safety_monitor, &g_control_data);
    
    /* Check for safety-critical faults */
    if (SafetyMonitor_IsCriticalFaultActive(&g_safety_monitor))
    {
        MirrorSystem_HandleCriticalFault();
        return; /* Exit immediately for safety */
    }
    
    /* Execute main control functions */
    switch (g_mirror_state)
    {
        case MIRROR_STATE_OPERATIONAL:
            MirrorSystem_ExecuteOperationalMode();
            break;
            
        case MIRROR_STATE_SAFE:
            MirrorSystem_ExecuteSafeMode();
            break;
            
        case MIRROR_STATE_DIAGNOSTIC:
            MirrorSystem_ExecuteDiagnosticMode();
            break;
            
        case MIRROR_STATE_DEGRADED:
            MirrorSystem_ExecuteDegradedMode();
            break;
            
        case MIRROR_STATE_FAULT:
            MirrorSystem_ExecuteFaultMode();
            break;
            
        default:
            /* Unexpected state - enter safe mode */
            MirrorSystem_EnterSafeState(SAFETY_FAILURE_INVALID_STATE);
            break;
    }
    
    /* Execute system diagnostics (every 100ms) */
    if ((cycle_counter % 10) == 0)
    {
        SystemDiag_Execute();
    }
    
    /* Update watchdog */
    HAL_RefreshWatchdog();
    
    cycle_counter++;
}

/**
 * @brief Execute operational mode with full functionality
 * ASIL-D implementation with redundant safety checks
 */
static void MirrorSystem_ExecuteOperationalMode(void)
{
    light_sensor_data_t light_data;
    mirror_position_t target_position;
    dimming_level_t dimming_level;
    
    /* Read light sensor data with redundancy */
    mirror_result_t sensor_result = LightSensor_ReadDualSensors(&light_data);
    if (sensor_result != MIRROR_OK)
    {
        /* Handle sensor fault */
        MirrorSystem_HandleSensorFault(sensor_result);
        return;
    }
    
    /* Validate sensor data plausibility */
    if (!LightSensor_ValidatePlausibility(&light_data))
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_SENSOR_PLAUSIBILITY, 0);
        return;
    }
    
    /* Calculate mirror dimming level based on ambient light */
    dimming_level = MirrorControl_CalculateDimming(light_data.ambient_light_lux,
                                                   light_data.headlight_detected);
    
    /* Apply safety limits to dimming level */
    dimming_level = SafetyMonitor_ApplyDimmingLimits(dimming_level);
    
    /* Calculate target mirror position */
    target_position = MirrorControl_CalculatePosition(g_control_data.driver_settings,
                                                      g_control_data.vehicle_state);
    
    /* Execute control commands with safety validation */
    MirrorSystem_ExecuteControlCommands(dimming_level, target_position);
    
    /* Update system performance metrics */
    MirrorSystem_UpdatePerformanceMetrics();
    
    /* Check for transition conditions */
    if (SystemDiag_IsMaintenanceRequired())
    {
        g_mirror_state = MIRROR_STATE_DIAGNOSTIC;
    }
    else if (SafetyMonitor_IsDegradedModeRequired(&g_safety_monitor))
    {
        g_mirror_state = MIRROR_STATE_DEGRADED;
    }
}

/**
 * @brief Execute control commands with ASIL-D safety validation
 * @param dimming_level Target dimming level
 * @param target_position Target mirror position
 */
static void MirrorSystem_ExecuteControlCommands(dimming_level_t dimming_level, 
                                                mirror_position_t target_position)
{
    /* Dual-channel safety validation */
    boolean channel_a_valid = MirrorControl_ValidateCommand_ChannelA(dimming_level, target_position);
    boolean channel_b_valid = MirrorControl_ValidateCommand_ChannelB(dimming_level, target_position);
    
    if (!channel_a_valid || !channel_b_valid)
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_COMMAND_VALIDATION, 
                                  (channel_a_valid << 1) | channel_b_valid);
        return;
    }
    
    /* Execute dimming control */
    mirror_result_t dimming_result = MirrorControl_SetDimmingLevel(dimming_level);
    if (dimming_result != MIRROR_OK)
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_DIMMING_ACTUATOR, dimming_result);
    }
    
    /* Execute position control */
    mirror_result_t position_result = MirrorControl_SetPosition(target_position);
    if (position_result != MIRROR_OK)
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_POSITION_ACTUATOR, position_result);
    }
    
    /* Verify command execution (closed-loop verification) */
    MirrorControl_VerifyCommandExecution(dimming_level, target_position);
    
    /* Update safety-critical data with memory protection */
    g_safety_data.last_dimming_command = dimming_level;
    g_safety_data.last_position_command = target_position;
    g_safety_data.command_timestamp = HAL_GetTimeMs();
}

/**
 * @brief Perform System FMEA (Failure Mode and Effects Analysis)
 * @return MIRROR_OK if all FMEA checks pass
 */
static mirror_result_t MirrorSystem_PerformFMEAChecks(void)
{
    /* FMEA Item 1: Light sensor single point failure */
    if (!LightSensor_TestRedundancy())
    {
        MIRROR_DEBUG_PRINT("FMEA: Light sensor redundancy test failed");
        return MIRROR_ERROR_FMEA_SENSOR;
    }
    
    /* FMEA Item 2: Dimming actuator stuck failure */
    if (!MirrorControl_TestDimmingActuator())
    {
        MIRROR_DEBUG_PRINT("FMEA: Dimming actuator test failed");
        return MIRROR_ERROR_FMEA_ACTUATOR;
    }
    
    /* FMEA Item 3: Position actuator failure */
    if (!MirrorControl_TestPositionActuator())
    {
        MIRROR_DEBUG_PRINT("FMEA: Position actuator test failed");
        return MIRROR_ERROR_FMEA_POSITION;
    }
    
    /* FMEA Item 4: Safety monitor failure */
    if (!SafetyMonitor_SelfTest(&g_safety_monitor))
    {
        MIRROR_DEBUG_PRINT("FMEA: Safety monitor self-test failed");
        return MIRROR_ERROR_FMEA_SAFETY;
    }
    
    /* FMEA Item 5: Communication failure */
    if (!SystemDiag_TestCommunication())
    {
        MIRROR_DEBUG_PRINT("FMEA: Communication test failed");
        return MIRROR_ERROR_FMEA_COMMUNICATION;
    }
    
    /* FMEA Item 6: Power supply failure */
    if (!SystemDiag_TestPowerSupply())
    {
        MIRROR_DEBUG_PRINT("FMEA: Power supply test failed");
        return MIRROR_ERROR_FMEA_POWER;
    }
    
    MIRROR_DEBUG_PRINT("All FMEA checks passed successfully");
    return MIRROR_OK;
}

/**
 * @brief Handle critical safety fault (ASIL-D response)
 * Must execute within 50ms to meet safety requirements
 */
static void MirrorSystem_HandleCriticalFault(void)
{
    safety_fault_code_t fault_code = SafetyMonitor_GetActiveFault(&g_safety_monitor);
    
    /* Immediate safe state actions */
    switch (fault_code)
    {
        case SAFETY_FAULT_SENSOR_TOTAL_FAILURE:
            /* Set mirror to safe dimming level */
            MirrorControl_SetEmergencyDimming(SAFE_DIMMING_LEVEL);
            break;
            
        case SAFETY_FAULT_ACTUATOR_STUCK:
            /* Disable actuator and notify system */
            MirrorControl_DisableActuators();
            break;
            
        case SAFETY_FAULT_TIMING_VIOLATION:
            /* Reset system timing and enter degraded mode */
            HAL_ResetSystemTiming();
            g_mirror_state = MIRROR_STATE_DEGRADED;
            break;
            
        case SAFETY_FAULT_MEMORY_CORRUPTION:
            /* Enter safe state immediately */
            MirrorSystem_EnterSafeState(SAFETY_FAILURE_MEMORY);
            break;
            
        default:
            /* Unknown critical fault - enter safe state */
            MirrorSystem_EnterSafeState(SAFETY_FAILURE_UNKNOWN);
            break;
    }
    
    /* Log fault for diagnostic purposes */
    SystemDiag_LogCriticalFault(fault_code, HAL_GetTimeMs());
    
    /* Notify vehicle system of critical fault */
    CAN_SendCriticalFaultMessage(fault_code);
    
    MIRROR_DEBUG_PRINT("Critical fault handled: Code=%d", fault_code);
}

/**
 * @brief Enter safe state (ASIL-D requirement)
 * @param failure_reason Reason for entering safe state
 */
static void MirrorSystem_EnterSafeState(safety_failure_reason_t failure_reason)
{
    /* Set mirror to predefined safe configuration */
    MirrorControl_SetSafeConfiguration();
    
    /* Disable non-critical functions */
    SystemDiag_DisableNonCriticalFunctions();
    
    /* Update safety-critical variables */
    g_safety_data.safe_state_active = TRUE;
    g_safety_data.safe_state_reason = failure_reason;
    g_safety_data.safe_state_timestamp = HAL_GetTimeMs();
    
    /* Set system state */
    g_mirror_state = MIRROR_STATE_SAFE;
    
    /* Continuous safety monitoring in safe state */
    SafetyMonitor_EnableContinuousMode(&g_safety_monitor);
    
    MIRROR_DEBUG_PRINT("Entered safe state: Reason=%d", failure_reason);
}

/**
 * @brief Execute degraded mode operations
 * Reduced functionality while maintaining safety
 */
static void MirrorSystem_ExecuteDegradedMode(void)
{
    /* Use single light sensor if one has failed */
    light_sensor_data_t light_data;
    if (LightSensor_ReadSingleSensor(&light_data) == MIRROR_OK)
    {
        /* Limited dimming control with single sensor */
        dimming_level_t safe_dimming = MirrorControl_CalculateSafeDimming(light_data.ambient_light_lux);
        MirrorControl_SetDimmingLevel(safe_dimming);
    }
    
    /* Disable position adjustment in degraded mode */
    MirrorControl_LockPosition();
    
    /* Continuous system health monitoring */
    if (SystemDiag_IsSystemHealthRestored())
    {
        /* Attempt to return to operational mode */
        if (MirrorSystem_PerformRecoveryTest() == MIRROR_OK)
        {
            g_mirror_state = MIRROR_STATE_OPERATIONAL;
            MIRROR_DEBUG_PRINT("Recovered from degraded mode");
        }
    }
}

/**
 * @brief Initialize safety-critical data structures
 * Protected memory sections for ASIL-D compliance
 */
static void MirrorSystem_InitializeSafetyCriticalData(void)
{
    /* Initialize with safe default values */
    g_safety_data.safe_state_active = FALSE;
    g_safety_data.last_dimming_command = SAFE_DIMMING_LEVEL;
    g_safety_data.last_position_command = SAFE_MIRROR_POSITION;
    g_safety_data.command_timestamp = 0;
    g_safety_data.safe_state_reason = SAFETY_FAILURE_NONE;
    g_safety_data.safe_state_timestamp = 0;
    
    /* Enable memory protection for safety-critical data */
    HAL_EnableMemoryProtection(&g_safety_data, sizeof(g_safety_data));
    
    /* Initialize data integrity checking */
    SafetyMonitor_InitializeDataIntegrity(&g_safety_data);
}

/**
 * @brief Update system performance metrics
 * For continuous improvement and validation
 */
static void MirrorSystem_UpdatePerformanceMetrics(void)
{
    static performance_metrics_t metrics = {0};
    
    /* Update response time metrics */
    metrics.average_response_time_ms = MirrorControl_GetAverageResponseTime();
    
    /* Update reliability metrics */
    metrics.system_uptime_hours++;
    if (SafetyMonitor_GetFaultCount(&g_safety_monitor) == 0)
    {
        metrics.fault_free_operating_hours++;
    }
    
    /* Calculate availability */
    metrics.availability_percent = (float)metrics.fault_free_operating_hours / 
                                  metrics.system_uptime_hours * 100.0f;
    
    /* Validate against system requirements */
    if (metrics.average_response_time_ms > g_system_requirements.dimming_response_time_ms)
    {
        SystemDiag_ReportRequirementViolation(REQ_001_DIMMING_RESPONSE_TIME);
    }
    
    /* Store metrics for traceability */
    SystemDiag_UpdateMetrics(&metrics);
}

/**
 * @brief Get current mirror system state
 * @return Current system state
 */
mirror_system_state_t MirrorSystem_GetState(void)
{
    return g_mirror_state;
}

/**
 * @brief Get safety-critical system data
 * @param data Pointer to store safety data
 * @return MIRROR_OK on success
 */
mirror_result_t MirrorSystem_GetSafetyData(safety_critical_data_t* data)
{
    if (data == NULL)
    {
        return MIRROR_ERROR_INVALID_PARAMS;
    }
    
    /* Verify data integrity before copying */
    if (!SafetyMonitor_VerifyDataIntegrity(&g_safety_data))
    {
        return MIRROR_ERROR_DATA_INTEGRITY;
    }
    
    memcpy(data, &g_safety_data, sizeof(safety_critical_data_t));
    
    return MIRROR_OK;
}

/**
 * @brief Emergency shutdown for safety-critical situations
 */
void MirrorSystem_EmergencyShutdown(void)
{
    /* Immediate safe actions */
    MirrorControl_SetEmergencyDimming(EMERGENCY_DIMMING_LEVEL);
    MirrorControl_DisableActuators();
    
    /* Set critical fault flag */
    g_safety_data.safe_state_active = TRUE;
    g_safety_data.safe_state_reason = SAFETY_FAILURE_EMERGENCY;
    
    /* Enter safe state */
    g_mirror_state = MIRROR_STATE_SAFE;
    
    MIRROR_DEBUG_PRINT("Emergency shutdown executed");
}

/**
 * @brief System requirements validation
 * Ensures traceability to customer requirements
 * @return TRUE if all requirements are met
 */
boolean MirrorSystem_ValidateRequirements(void)
{
    boolean all_requirements_met = TRUE;
    
    /* REQ-001: Dimming response time < 200ms */
    if (MirrorControl_GetAverageResponseTime() > g_system_requirements.dimming_response_time_ms)
    {
        all_requirements_met = FALSE;
        SystemDiag_ReportRequirementViolation(REQ_001_DIMMING_RESPONSE_TIME);
    }
    
    /* REQ-002: ASIL-D safety integrity level */
    if (!SafetyMonitor_VerifyASILCompliance(&g_safety_monitor))
    {
        all_requirements_met = FALSE;
        SystemDiag_ReportRequirementViolation(REQ_002_SAFETY_INTEGRITY);
    }
    
    /* REQ-003: Ambient light range 0-100k lux */
    if (!LightSensor_VerifyRange(g_system_requirements.ambient_light_range_lux))
    {
        all_requirements_met = FALSE;
        SystemDiag_ReportRequirementViolation(REQ_003_LIGHT_RANGE);
    }
    
    /* REQ-004: Operating temperature range */
    if (!SystemDiag_VerifyTemperatureRange(g_system_requirements.operating_temp_range_c))
    {
        all_requirements_met = FALSE;
        SystemDiag_ReportRequirementViolation(REQ_004_TEMP_RANGE);
    }
    
    /* REQ-005: MTBF > 100k hours */
    if (SystemDiag_GetMTBF() < g_system_requirements.mtbf_hours)
    {
        all_requirements_met = FALSE;
        SystemDiag_ReportRequirementViolation(REQ_005_MTBF);
    }
    
    return all_requirements_met;
}