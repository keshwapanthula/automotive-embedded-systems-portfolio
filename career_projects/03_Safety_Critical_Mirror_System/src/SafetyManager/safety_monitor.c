/**
 * @file safety_monitor.c
 * @brief ASIL-D Safety Monitoring Module
 * @version 4.0
 * @date 2025
 * 
 * Gentex Corporation - Safety Monitor Implementation
 * ISO 26262 ASIL-D compliant safety monitoring
 * Implements dual-channel monitoring and fault detection
 */

#include "safety_monitor.h"
#include "safety_critical_mirror.h"
#include "system_diagnostics.h"

/* Safety Monitor Configuration */
static safety_monitor_config_t g_safety_config = {
    .max_fault_count = MAX_FAULT_COUNT,
    .critical_fault_timeout_ms = 50,
    .plausibility_timeout_ms = 100,
    .watchdog_timeout_ms = WATCHDOG_TIMEOUT_MS,
    .data_integrity_check_period_ms = 10
};

/* Safety Monitor Internal State */
static safety_monitor_state_t g_monitor_state = SAFETY_MONITOR_INIT;
static uint32 g_monitor_cycle_count = 0;
static uint32 g_last_integrity_check_ms = 0;

/**
 * @brief Initialize Safety Monitor with ASIL-D compliance
 * @param monitor Pointer to safety monitoring structure
 * @return MIRROR_OK on success, error code on failure
 */
mirror_result_t SafetyMonitor_Initialize(safety_monitoring_t* monitor)
{
    if (monitor == NULL)
    {
        return MIRROR_ERROR_INVALID_PARAMS;
    }
    
    /* Initialize safety monitoring structure */
    memset(monitor, 0, sizeof(safety_monitoring_t));
    
    /* Initialize fault arrays */
    for (uint8 i = 0; i < MAX_FAULT_COUNT; i++)
    {
        monitor->active_faults[i] = SAFETY_FAULT_NONE;
        monitor->fault_timestamps[i] = 0;
    }
    
    /* Initialize safety state */
    monitor->fault_count = 0;
    monitor->critical_fault_active = FALSE;
    monitor->safety_state_required = FALSE;
    monitor->last_safety_check_ms = HAL_GetTimeMs();
    monitor->safety_violations_count = 0;
    monitor->continuous_monitoring_enabled = FALSE;
    
    /* Perform self-test */
    if (!SafetyMonitor_SelfTest(monitor))
    {
        return MIRROR_ERROR_SAFETY_INIT;
    }
    
    /* Initialize dual-channel monitoring */
    if (SafetyMonitor_InitializeDualChannel() != MIRROR_OK)
    {
        return MIRROR_ERROR_SAFETY_INIT;
    }
    
    /* Initialize data integrity checking */
    SafetyMonitor_InitializeDataIntegrity(monitor);
    
    /* Set state to operational */
    g_monitor_state = SAFETY_MONITOR_OPERATIONAL;
    
    MIRROR_DEBUG_PRINT("Safety Monitor initialized successfully");
    
    return MIRROR_OK;
}

/**
 * @brief Execute safety monitoring checks (called every 10ms)
 * @param monitor Pointer to safety monitoring structure
 * @param control_data Pointer to mirror control data
 */
void SafetyMonitor_Execute(safety_monitoring_t* monitor, const mirror_control_data_t* control_data)
{
    if ((monitor == NULL) || (control_data == NULL))
    {
        /* Critical error - invalid parameters */
        SafetyMonitor_HandleCriticalError(SAFETY_FAULT_MEMORY_CORRUPTION);
        return;
    }
    
    uint32 current_time = HAL_GetTimeMs();
    
    /* Check execution timing (ASIL-D requirement) */
    uint32 time_since_last_check = current_time - monitor->last_safety_check_ms;
    if (time_since_last_check > (SAFETY_MONITOR_CYCLE_MS * 2))
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_TIMING_VIOLATION, time_since_last_check);
    }
    
    /* Update last check time */
    monitor->last_safety_check_ms = current_time;
    
    /* Execute safety checks based on current state */
    switch (g_monitor_state)
    {
        case SAFETY_MONITOR_OPERATIONAL:
            SafetyMonitor_ExecuteOperationalChecks(monitor, control_data);
            break;
            
        case SAFETY_MONITOR_DEGRADED:
            SafetyMonitor_ExecuteDegradedChecks(monitor, control_data);
            break;
            
        case SAFETY_MONITOR_SAFE_STATE:
            SafetyMonitor_ExecuteSafeStateChecks(monitor, control_data);
            break;
            
        default:
            /* Invalid state - enter safe state */
            SafetyMonitor_HandleCriticalError(SAFETY_FAULT_MEMORY_CORRUPTION);
            break;
    }
    
    /* Execute data integrity checks periodically */
    if ((current_time - g_last_integrity_check_ms) >= g_safety_config.data_integrity_check_period_ms)
    {
        SafetyMonitor_ExecuteDataIntegrityChecks(monitor, control_data);
        g_last_integrity_check_ms = current_time;
    }
    
    /* Update cycle counter */
    g_monitor_cycle_count++;
}

/**
 * @brief Execute operational safety checks
 * @param monitor Pointer to safety monitoring structure
 * @param control_data Pointer to mirror control data
 */
static void SafetyMonitor_ExecuteOperationalChecks(safety_monitoring_t* monitor, 
                                                   const mirror_control_data_t* control_data)
{
    /* Check sensor plausibility */
    SafetyMonitor_CheckSensorPlausibility(monitor, control_data);
    
    /* Check actuator response */
    SafetyMonitor_CheckActuatorResponse(monitor, control_data);
    
    /* Check system timing */
    SafetyMonitor_CheckSystemTiming(monitor, control_data);
    
    /* Check power supply */
    SafetyMonitor_CheckPowerSupply(monitor);
    
    /* Check temperature range */
    SafetyMonitor_CheckTemperatureRange(monitor);
    
    /* Check communication health */
    SafetyMonitor_CheckCommunicationHealth(monitor);
    
    /* Evaluate fault criticality */
    SafetyMonitor_EvaluateFaultCriticality(monitor);
    
    /* Check for state transition requirements */
    if (monitor->fault_count >= (MAX_FAULT_COUNT / 2))
    {
        g_monitor_state = SAFETY_MONITOR_DEGRADED;
        monitor->safety_state_required = TRUE;
        MIRROR_DEBUG_PRINT("Safety Monitor: Entering degraded mode");
    }
}

/**
 * @brief Check sensor data plausibility (dual-channel)
 * @param monitor Pointer to safety monitoring structure
 * @param control_data Pointer to mirror control data
 */
static void SafetyMonitor_CheckSensorPlausibility(safety_monitoring_t* monitor, 
                                                 const mirror_control_data_t* control_data)
{
    /* Compare primary and secondary light sensors */
    uint32 primary_light = control_data->light_sensor_primary.ambient_light_lux;
    uint32 secondary_light = control_data->light_sensor_secondary.ambient_light_lux;
    
    /* Calculate difference percentage */
    uint32 difference = (primary_light > secondary_light) ? 
                       (primary_light - secondary_light) : 
                       (secondary_light - primary_light);
    
    uint32 average = (primary_light + secondary_light) / 2;
    uint32 difference_percent = (average > 0) ? (difference * 100) / average : 0;
    
    /* Check plausibility tolerance */
    if (difference_percent > LIGHT_SENSOR_TOLERANCE_PERCENT)
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_SENSOR_PLAUSIBILITY, difference_percent);
    }
    
    /* Check sensor range limits */
    if ((primary_light > MAX_AMBIENT_LIGHT_LUX) || (secondary_light > MAX_AMBIENT_LIGHT_LUX))
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_SENSOR_TOTAL_FAILURE, 
                                  (primary_light > MAX_AMBIENT_LIGHT_LUX) ? primary_light : secondary_light);
    }
    
    /* Check sensor validity flags */
    if (!control_data->light_sensor_primary.sensor_valid || 
        !control_data->light_sensor_secondary.sensor_valid)
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_SENSOR_TOTAL_FAILURE, 0);
    }
    
    /* Check sensor voltage levels */
    SafetyMonitor_CheckSensorVoltage(monitor, &control_data->light_sensor_primary);
    SafetyMonitor_CheckSensorVoltage(monitor, &control_data->light_sensor_secondary);
}

/**
 * @brief Check actuator response and position feedback
 * @param monitor Pointer to safety monitoring structure
 * @param control_data Pointer to mirror control data
 */
static void SafetyMonitor_CheckActuatorResponse(safety_monitoring_t* monitor, 
                                               const mirror_control_data_t* control_data)
{
    /* Check dimming actuator response */
    if (abs(control_data->target_dimming - control_data->current_dimming) > MAX_DIMMING_ERROR)
    {
        uint32 time_since_command = HAL_GetTimeMs() - control_data->last_command_time_ms;
        if (time_since_command > g_system_requirements.dimming_response_time_ms)
        {
            SafetyMonitor_ReportFault(SAFETY_FAULT_DIMMING_ACTUATOR, 
                                      control_data->target_dimming - control_data->current_dimming);
        }
    }
    
    /* Check position actuator response */
    sint16 x_error = abs(control_data->target_position.x_position - 
                        control_data->current_position.x_position);
    sint16 y_error = abs(control_data->target_position.y_position - 
                        control_data->current_position.y_position);
    
    if ((x_error > MAX_POSITION_ERROR) || (y_error > MAX_POSITION_ERROR))
    {
        uint32 time_since_command = HAL_GetTimeMs() - control_data->last_command_time_ms;
        if (time_since_command > MAX_POSITION_RESPONSE_TIME_MS)
        {
            SafetyMonitor_ReportFault(SAFETY_FAULT_POSITION_ACTUATOR, 
                                      (x_error << 16) | y_error);
        }
    }
    
    /* Check for actuator stuck condition */
    SafetyMonitor_CheckActuatorStuck(monitor, control_data);
}

/**
 * @brief Check system timing constraints
 * @param monitor Pointer to safety monitoring structure
 * @param control_data Pointer to mirror control data
 */
static void SafetyMonitor_CheckSystemTiming(safety_monitoring_t* monitor, 
                                           const mirror_control_data_t* control_data)
{
    static uint32 last_control_cycle = 0;
    uint32 current_cycle = control_data->control_cycle_count;
    
    /* Check for missed cycles */
    if ((current_cycle - last_control_cycle) > 1)
    {
        uint32 missed_cycles = current_cycle - last_control_cycle - 1;
        SafetyMonitor_ReportFault(SAFETY_FAULT_TIMING_VIOLATION, missed_cycles);
    }
    
    last_control_cycle = current_cycle;
    
    /* Check command timestamp validity */
    uint32 current_time = HAL_GetTimeMs();
    if ((current_time - control_data->last_command_time_ms) > MAX_COMMAND_AGE_MS)
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_TIMING_VIOLATION, 
                                  current_time - control_data->last_command_time_ms);
    }
}

/**
 * @brief Report safety fault to monitoring system
 * @param fault_code Type of safety fault
 * @param fault_data Additional fault data
 */
void SafetyMonitor_ReportFault(safety_fault_code_t fault_code, uint32 fault_data)
{
    safety_monitoring_t* monitor = SafetyMonitor_GetInstance();
    
    if (monitor == NULL)
    {
        /* Critical error - safety monitor not initialized */
        SafetyMonitor_HandleCriticalError(SAFETY_FAULT_MEMORY_CORRUPTION);
        return;
    }
    
    /* Check if fault already exists */
    boolean fault_exists = FALSE;
    for (uint8 i = 0; i < monitor->fault_count; i++)
    {
        if (monitor->active_faults[i] == fault_code)
        {
            fault_exists = TRUE;
            /* Update timestamp for recurring fault */
            monitor->fault_timestamps[i] = HAL_GetTimeMs();
            break;
        }
    }
    
    /* Add new fault if not existing and space available */
    if (!fault_exists && (monitor->fault_count < MAX_FAULT_COUNT))
    {
        monitor->active_faults[monitor->fault_count] = fault_code;
        monitor->fault_timestamps[monitor->fault_count] = HAL_GetTimeMs();
        monitor->fault_count++;
        
        MIRROR_DEBUG_PRINT("Safety fault reported: Code=%d, Data=0x%08X", fault_code, fault_data);
    }
    
    /* Check if this is a critical fault */
    if (SafetyMonitor_IsCriticalFault(fault_code))
    {
        monitor->critical_fault_active = TRUE;
        monitor->safety_state_required = TRUE;
        
        /* Log critical fault immediately */
        SystemDiag_LogCriticalFault(fault_code, HAL_GetTimeMs());
        
        MIRROR_DEBUG_PRINT("CRITICAL FAULT: Code=%d", fault_code);
    }
    
    /* Update safety violations count */
    monitor->safety_violations_count++;
    
    /* Trigger immediate safety evaluation */
    SafetyMonitor_EvaluateFaultCriticality(monitor);
}

/**
 * @brief Check if a fault code represents a critical fault
 * @param fault_code Fault code to check
 * @return TRUE if critical, FALSE otherwise
 */
static boolean SafetyMonitor_IsCriticalFault(safety_fault_code_t fault_code)
{
    boolean is_critical = FALSE;
    
    switch (fault_code)
    {
        case SAFETY_FAULT_SENSOR_TOTAL_FAILURE:
        case SAFETY_FAULT_ACTUATOR_STUCK:
        case SAFETY_FAULT_MEMORY_CORRUPTION:
        case SAFETY_FAULT_TIMING_VIOLATION:
        case SAFETY_FAULT_WATCHDOG_RESET:
        case SAFETY_FAULT_SELF_TEST_FAILURE:
            is_critical = TRUE;
            break;
            
        default:
            is_critical = FALSE;
            break;
    }
    
    return is_critical;
}

/**
 * @brief Evaluate fault criticality and determine required actions
 * @param monitor Pointer to safety monitoring structure
 */
static void SafetyMonitor_EvaluateFaultCriticality(safety_monitoring_t* monitor)
{
    uint8 critical_fault_count = 0;
    uint8 non_critical_fault_count = 0;
    
    /* Count critical vs non-critical faults */
    for (uint8 i = 0; i < monitor->fault_count; i++)
    {
        if (SafetyMonitor_IsCriticalFault(monitor->active_faults[i]))
        {
            critical_fault_count++;
        }
        else
        {
            non_critical_fault_count++;
        }
    }
    
    /* Determine required safety actions */
    if (critical_fault_count > 0)
    {
        /* Any critical fault requires immediate safe state */
        monitor->critical_fault_active = TRUE;
        monitor->safety_state_required = TRUE;
        g_monitor_state = SAFETY_MONITOR_SAFE_STATE;
    }
    else if (non_critical_fault_count >= (MAX_FAULT_COUNT / 2))
    {
        /* Multiple non-critical faults require degraded mode */
        monitor->safety_state_required = TRUE;
        if (g_monitor_state == SAFETY_MONITOR_OPERATIONAL)
        {
            g_monitor_state = SAFETY_MONITOR_DEGRADED;
        }
    }
    else if (monitor->fault_count == 0)
    {
        /* No faults - can operate normally */
        monitor->critical_fault_active = FALSE;
        monitor->safety_state_required = FALSE;
        if (g_monitor_state != SAFETY_MONITOR_OPERATIONAL)
        {
            /* Attempt recovery to operational mode */
            if (SafetyMonitor_PerformRecoveryTest())
            {
                g_monitor_state = SAFETY_MONITOR_OPERATIONAL;
                MIRROR_DEBUG_PRINT("Safety Monitor: Recovered to operational mode");
            }
        }
    }
}

/**
 * @brief Perform safety monitor self-test
 * @param monitor Pointer to safety monitoring structure
 * @return TRUE if self-test passed, FALSE otherwise
 */
boolean SafetyMonitor_SelfTest(safety_monitoring_t* monitor)
{
    if (monitor == NULL)
    {
        return FALSE;
    }
    
    /* Test 1: Memory integrity test */
    if (!SafetyMonitor_TestMemoryIntegrity())
    {
        MIRROR_DEBUG_PRINT("Safety Monitor Self-Test: Memory test failed");
        return FALSE;
    }
    
    /* Test 2: Fault reporting mechanism */
    if (!SafetyMonitor_TestFaultReporting(monitor))
    {
        MIRROR_DEBUG_PRINT("Safety Monitor Self-Test: Fault reporting test failed");
        return FALSE;
    }
    
    /* Test 3: Timing validation */
    if (!SafetyMonitor_TestTimingValidation())
    {
        MIRROR_DEBUG_PRINT("Safety Monitor Self-Test: Timing test failed");
        return FALSE;
    }
    
    /* Test 4: Data integrity checking */
    if (!SafetyMonitor_TestDataIntegrity())
    {
        MIRROR_DEBUG_PRINT("Safety Monitor Self-Test: Data integrity test failed");
        return FALSE;
    }
    
    /* Test 5: Dual-channel monitoring */
    if (!SafetyMonitor_TestDualChannelMonitoring())
    {
        MIRROR_DEBUG_PRINT("Safety Monitor Self-Test: Dual-channel test failed");
        return FALSE;
    }
    
    MIRROR_DEBUG_PRINT("Safety Monitor Self-Test: All tests passed");
    return TRUE;
}

/**
 * @brief Apply safety limits to dimming level
 * @param dimming_level Input dimming level
 * @return Safe dimming level within limits
 */
dimming_level_t SafetyMonitor_ApplyDimmingLimits(dimming_level_t dimming_level)
{
    dimming_level_t safe_dimming = dimming_level;
    
    /* Apply minimum dimming limit for safety */
    if (safe_dimming < MIN_SAFE_DIMMING_LEVEL)
    {
        safe_dimming = MIN_SAFE_DIMMING_LEVEL;
    }
    
    /* Apply maximum dimming limit */
    if (safe_dimming > MAX_SAFE_DIMMING_LEVEL)
    {
        safe_dimming = MAX_SAFE_DIMMING_LEVEL;
    }
    
    /* Check for emergency conditions */
    safety_monitoring_t* monitor = SafetyMonitor_GetInstance();
    if ((monitor != NULL) && monitor->critical_fault_active)
    {
        /* Use safe dimming level during critical faults */
        safe_dimming = SAFE_DIMMING_LEVEL;
    }
    
    return safe_dimming;
}

/**
 * @brief Check if critical fault is currently active
 * @param monitor Pointer to safety monitoring structure
 * @return TRUE if critical fault active, FALSE otherwise
 */
boolean SafetyMonitor_IsCriticalFaultActive(const safety_monitoring_t* monitor)
{
    if (monitor == NULL)
    {
        return TRUE; /* Assume critical fault if monitor invalid */
    }
    
    return monitor->critical_fault_active;
}

/**
 * @brief Get currently active fault code
 * @param monitor Pointer to safety monitoring structure
 * @return Active fault code (first critical fault or first non-critical)
 */
safety_fault_code_t SafetyMonitor_GetActiveFault(const safety_monitoring_t* monitor)
{
    if ((monitor == NULL) || (monitor->fault_count == 0))
    {
        return SAFETY_FAULT_NONE;
    }
    
    /* Return first critical fault if any */
    for (uint8 i = 0; i < monitor->fault_count; i++)
    {
        if (SafetyMonitor_IsCriticalFault(monitor->active_faults[i]))
        {
            return monitor->active_faults[i];
        }
    }
    
    /* Return first non-critical fault */
    return monitor->active_faults[0];
}

/**
 * @brief Check if degraded mode is required
 * @param monitor Pointer to safety monitoring structure
 * @return TRUE if degraded mode required, FALSE otherwise
 */
boolean SafetyMonitor_IsDegradedModeRequired(const safety_monitoring_t* monitor)
{
    if (monitor == NULL)
    {
        return TRUE; /* Assume degraded mode if monitor invalid */
    }
    
    /* Degraded mode required if non-critical faults exceed threshold */
    uint8 non_critical_count = 0;
    for (uint8 i = 0; i < monitor->fault_count; i++)
    {
        if (!SafetyMonitor_IsCriticalFault(monitor->active_faults[i]))
        {
            non_critical_count++;
        }
    }
    
    return (non_critical_count >= (MAX_FAULT_COUNT / 2));
}

/**
 * @brief Handle critical error (emergency response)
 * @param fault_code Critical fault that triggered emergency
 */
static void SafetyMonitor_HandleCriticalError(safety_fault_code_t fault_code)
{
    /* Immediately disable non-critical functions */
    HAL_DisableNonCriticalFunctions();
    
    /* Set emergency dimming */
    HAL_SetEmergencyDimming(EMERGENCY_DIMMING_LEVEL);
    
    /* Log emergency event */
    SystemDiag_LogEmergencyEvent(fault_code, HAL_GetTimeMs());
    
    /* Set safety monitor to safe state */
    g_monitor_state = SAFETY_MONITOR_SAFE_STATE;
    
    /* Trigger system-level emergency shutdown */
    MirrorSystem_EmergencyShutdown();
    
    MIRROR_DEBUG_PRINT("EMERGENCY: Critical error handled, Code=%d", fault_code);
}

/**
 * @brief Initialize data integrity monitoring
 * @param data Pointer to safety-critical data
 */
void SafetyMonitor_InitializeDataIntegrity(const void* data)
{
    if (data != NULL)
    {
        /* Calculate and store initial checksum */
        uint32 checksum = SafetyMonitor_CalculateChecksum(data, sizeof(safety_critical_data_t));
        SafetyMonitor_StoreDataChecksum(checksum);
        
        /* Initialize sequence number */
        SafetyMonitor_InitializeSequenceNumber();
        
        MIRROR_DEBUG_PRINT("Data integrity monitoring initialized");
    }
}

/**
 * @brief Verify data integrity for safety-critical data
 * @param data Pointer to safety-critical data
 * @return TRUE if data integrity verified, FALSE otherwise
 */
boolean SafetyMonitor_VerifyDataIntegrity(const void* data)
{
    if (data == NULL)
    {
        return FALSE;
    }
    
    /* Calculate current checksum */
    uint32 current_checksum = SafetyMonitor_CalculateChecksum(data, sizeof(safety_critical_data_t));
    
    /* Get stored checksum */
    uint32 stored_checksum = SafetyMonitor_GetStoredChecksum();
    
    /* Verify checksum match */
    boolean integrity_valid = (current_checksum == stored_checksum);
    
    if (!integrity_valid)
    {
        SafetyMonitor_ReportFault(SAFETY_FAULT_MEMORY_CORRUPTION, 
                                  current_checksum ^ stored_checksum);
    }
    
    return integrity_valid;
}

/**
 * @brief Verify ASIL-D compliance status
 * @param monitor Pointer to safety monitoring structure
 * @return TRUE if ASIL-D compliant, FALSE otherwise
 */
boolean SafetyMonitor_VerifyASILCompliance(const safety_monitoring_t* monitor)
{
    if (monitor == NULL)
    {
        return FALSE;
    }
    
    boolean compliance_status = TRUE;
    
    /* Check safety monitor state */
    if (g_monitor_state == SAFETY_MONITOR_FAULT)
    {
        compliance_status = FALSE;
    }
    
    /* Check for active critical faults */
    if (monitor->critical_fault_active)
    {
        compliance_status = FALSE;
    }
    
    /* Check safety response timing */
    if (monitor->safety_violations_count > MAX_SAFETY_VIOLATIONS)
    {
        compliance_status = FALSE;
    }
    
    /* Check data integrity */
    if (!SafetyMonitor_VerifyDataIntegrity(&g_safety_data))
    {
        compliance_status = FALSE;
    }
    
    return compliance_status;
}

/**
 * @brief Enable continuous monitoring mode
 * @param monitor Pointer to safety monitoring structure
 */
void SafetyMonitor_EnableContinuousMode(safety_monitoring_t* monitor)
{
    if (monitor != NULL)
    {
        monitor->continuous_monitoring_enabled = TRUE;
        MIRROR_DEBUG_PRINT("Continuous monitoring enabled");
    }
}

/**
 * @brief Get fault count from safety monitor
 * @param monitor Pointer to safety monitoring structure
 * @return Number of active faults
 */
uint8 SafetyMonitor_GetFaultCount(const safety_monitoring_t* monitor)
{
    if (monitor == NULL)
    {
        return MAX_FAULT_COUNT; /* Return max to indicate error */
    }
    
    return monitor->fault_count;
}