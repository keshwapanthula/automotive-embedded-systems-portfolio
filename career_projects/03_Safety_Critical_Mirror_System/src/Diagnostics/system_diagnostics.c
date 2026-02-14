/**
 * @file system_diagnostics.c
 * @brief ASPICE-Compliant System Diagnostics Module
 * @version 4.0
 * @date 2025
 * 
 * Gentex Corporation - System Diagnostics Implementation
 * ASPICE Level 3 compliant diagnostic framework
 * Supports ISO 26262 requirement traceability and validation
 */

#include "system_diagnostics.h"
#include "safety_critical_mirror.h"
#include "safety_monitor.h"

/* System Diagnostics Configuration */
static system_diag_config_t g_diag_config = {
    .diagnostic_cycle_ms = 100,
    .health_check_period_ms = 1000,
    .maintenance_check_period_ms = 60000,    /* 1 minute */
    .mtbf_calculation_period_ms = 3600000,   /* 1 hour */
    .requirement_validation_period_ms = 10000 /* 10 seconds */
};

/* System Health Monitoring */
static system_health_t g_system_health = {0};
static diagnostic_data_t g_diagnostic_data = {0};
static requirement_status_t g_requirement_status[REQ_MAX] = {0};

/* Performance Metrics */
static performance_metrics_t g_performance_metrics = {0};
static system_statistics_t g_system_statistics = {0};

/* Diagnostic State Machine */
static diagnostic_state_t g_diagnostic_state = DIAG_STATE_INIT;
static uint32 g_last_diagnostic_time_ms = 0;
static uint32 g_diagnostic_cycle_count = 0;

/**
 * @brief Initialize System Diagnostics Module
 * @return MIRROR_OK on success, error code on failure
 */
mirror_result_t SystemDiag_Initialize(void)
{
    /* Initialize diagnostic data structures */
    memset(&g_system_health, 0, sizeof(system_health_t));
    memset(&g_diagnostic_data, 0, sizeof(diagnostic_data_t));
    memset(&g_performance_metrics, 0, sizeof(performance_metrics_t));
    memset(&g_system_statistics, 0, sizeof(system_statistics_t));
    
    /* Initialize requirement status array */
    for (uint8 i = 0; i < REQ_MAX; i++)
    {
        g_requirement_status[i].requirement_id = (system_requirement_id_t)i;
        g_requirement_status[i].status = REQ_STATUS_NOT_TESTED;
        g_requirement_status[i].last_validation_time = 0;
        g_requirement_status[i].validation_count = 0;
        g_requirement_status[i].violation_count = 0;
    }
    
    /* Initialize system health indicators */
    g_system_health.overall_health_status = HEALTH_UNKNOWN;
    g_system_health.startup_time_ms = HAL_GetTimeMs();
    g_system_health.last_health_check_ms = g_system_health.startup_time_ms;
    
    /* Initialize diagnostic event log */
    if (SystemDiag_InitializeEventLog() != MIRROR_OK)
    {
        return MIRROR_ERROR_DIAGNOSTICS_INIT;
    }
    
    /* Perform initial system health assessment */
    SystemDiag_PerformHealthAssessment();
    
    /* Initialize performance monitoring */
    SystemDiag_InitializePerformanceMonitoring();
    
    /* Set state to operational */
    g_diagnostic_state = DIAG_STATE_OPERATIONAL;
    g_last_diagnostic_time_ms = HAL_GetTimeMs();
    
    MIRROR_DEBUG_PRINT("System Diagnostics initialized successfully");
    
    return MIRROR_OK;
}

/**
 * @brief Execute system diagnostics (called every 100ms)
 */
void SystemDiag_Execute(void)
{
    uint32 current_time = HAL_GetTimeMs();
    
    /* Check execution timing */
    uint32 time_since_last_exec = current_time - g_last_diagnostic_time_ms;
    if (time_since_last_exec > (g_diag_config.diagnostic_cycle_ms * 2))
    {
        g_system_health.timing_violations++;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_TIMING_VIOLATION, time_since_last_exec);
    }
    
    g_last_diagnostic_time_ms = current_time;
    
    /* Execute diagnostics based on current state */
    switch (g_diagnostic_state)
    {
        case DIAG_STATE_OPERATIONAL:
            SystemDiag_ExecuteOperationalDiagnostics();
            break;
            
        case DIAG_STATE_MAINTENANCE:
            SystemDiag_ExecuteMaintenanceDiagnostics();
            break;
            
        case DIAG_STATE_FAULT_ANALYSIS:
            SystemDiag_ExecuteFaultAnalysisDiagnostics();
            break;
            
        case DIAG_STATE_DEGRADED:
            SystemDiag_ExecuteDegradedDiagnostics();
            break;
            
        default:
            /* Invalid state - reset to operational */
            g_diagnostic_state = DIAG_STATE_OPERATIONAL;
            SystemDiag_LogDiagnosticEvent(DIAG_EVENT_STATE_ERROR, g_diagnostic_state);
            break;
    }
    
    /* Execute periodic health checks */
    if ((current_time % g_diag_config.health_check_period_ms) == 0)
    {
        SystemDiag_PerformHealthAssessment();
    }
    
    /* Execute periodic maintenance checks */
    if ((current_time % g_diag_config.maintenance_check_period_ms) == 0)
    {
        SystemDiag_PerformMaintenanceChecks();
    }
    
    /* Execute periodic MTBF calculation */
    if ((current_time % g_diag_config.mtbf_calculation_period_ms) == 0)
    {
        SystemDiag_CalculateMTBF();
    }
    
    /* Execute periodic requirement validation */
    if ((current_time % g_diag_config.requirement_validation_period_ms) == 0)
    {
        SystemDiag_ValidateRequirements();
    }
    
    /* Update performance metrics */
    SystemDiag_UpdatePerformanceMetrics();
    
    g_diagnostic_cycle_count++;
}

/**
 * @brief Execute operational diagnostics
 */
static void SystemDiag_ExecuteOperationalDiagnostics(void)
{
    /* Test communication interfaces */
    SystemDiag_TestCommunicationInterfaces();
    
    /* Test power supply monitoring */
    SystemDiag_TestPowerSupplyMonitoring();
    
    /* Test temperature monitoring */
    SystemDiag_TestTemperatureMonitoring();
    
    /* Test sensor health */
    SystemDiag_TestSensorHealth();
    
    /* Test actuator health */
    SystemDiag_TestActuatorHealth();
    
    /* Test memory integrity */
    SystemDiag_TestMemoryIntegrity();
    
    /* Check system resource usage */
    SystemDiag_CheckResourceUsage();
    
    /* Validate system responses */
    SystemDiag_ValidateSystemResponses();
    
    /* Update system statistics */
    g_system_statistics.operational_cycles++;
    g_system_statistics.last_operational_check_ms = HAL_GetTimeMs();
}

/**
 * @brief Test communication interfaces health
 * @return TRUE if communication healthy, FALSE otherwise
 */
boolean SystemDiag_TestCommunication(void)
{
    boolean communication_healthy = TRUE;
    
    /* Test CAN bus communication */
    if (!SystemDiag_TestCANBus())
    {
        communication_healthy = FALSE;
        g_system_health.can_bus_status = COMM_STATUS_FAULT;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_CAN_BUS_FAULT, 0);
    }
    else
    {
        g_system_health.can_bus_status = COMM_STATUS_OK;
    }
    
    /* Test LIN bus communication */
    if (!SystemDiag_TestLINBus())
    {
        communication_healthy = FALSE;
        g_system_health.lin_bus_status = COMM_STATUS_FAULT;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_LIN_BUS_FAULT, 0);
    }
    else
    {
        g_system_health.lin_bus_status = COMM_STATUS_OK;
    }
    
    /* Test diagnostic communication */
    if (!SystemDiag_TestDiagnosticComm())
    {
        communication_healthy = FALSE;
        g_system_health.diagnostic_comm_status = COMM_STATUS_FAULT;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_DIAG_COMM_FAULT, 0);
    }
    else
    {
        g_system_health.diagnostic_comm_status = COMM_STATUS_OK;
    }
    
    /* Update communication health timestamp */
    if (communication_healthy)
    {
        g_system_health.last_comm_test_ms = HAL_GetTimeMs();
    }
    
    return communication_healthy;
}

/**
 * @brief Test power supply health and voltage levels
 * @return TRUE if power supply healthy, FALSE otherwise
 */
boolean SystemDiag_TestPowerSupply(void)
{
    boolean power_healthy = TRUE;
    
    /* Read main power supply voltage */
    uint16 main_voltage_mv = HAL_ReadMainSupplyVoltage();
    g_system_health.main_voltage_mv = main_voltage_mv;
    
    /* Check main voltage range (9V - 16V for automotive) */
    if ((main_voltage_mv < 9000) || (main_voltage_mv > 16000))
    {
        power_healthy = FALSE;
        g_system_health.main_power_status = POWER_STATUS_FAULT;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_MAIN_POWER_FAULT, main_voltage_mv);
    }
    else
    {
        g_system_health.main_power_status = POWER_STATUS_OK;
    }
    
    /* Read 5V auxiliary supply */
    uint16 aux_5v_mv = HAL_ReadAux5VSupply();
    g_system_health.aux_5v_voltage_mv = aux_5v_mv;
    
    /* Check 5V supply tolerance (±5%) */
    if ((aux_5v_mv < 4750) || (aux_5v_mv > 5250))
    {
        power_healthy = FALSE;
        g_system_health.aux_5v_status = POWER_STATUS_FAULT;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_AUX_5V_FAULT, aux_5v_mv);
    }
    else
    {
        g_system_health.aux_5v_status = POWER_STATUS_OK;
    }
    
    /* Read 3.3V auxiliary supply */
    uint16 aux_3v3_mv = HAL_ReadAux3V3Supply();
    g_system_health.aux_3v3_voltage_mv = aux_3v3_mv;
    
    /* Check 3.3V supply tolerance (±5%) */
    if ((aux_3v3_mv < 3135) || (aux_3v3_mv > 3465))
    {
        power_healthy = FALSE;
        g_system_health.aux_3v3_status = POWER_STATUS_FAULT;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_AUX_3V3_FAULT, aux_3v3_mv);
    }
    else
    {
        g_system_health.aux_3v3_status = POWER_STATUS_OK;
    }
    
    /* Update power test timestamp */
    if (power_healthy)
    {
        g_system_health.last_power_test_ms = HAL_GetTimeMs();
    }
    
    return power_healthy;
}

/**
 * @brief Test temperature monitoring and thermal management
 * @return TRUE if temperature within range, FALSE otherwise
 */
boolean SystemDiag_TestTemperatureMonitoring(void)
{
    boolean temp_healthy = TRUE;
    
    /* Read internal temperature sensor */
    sint16 internal_temp_c = HAL_ReadInternalTemperature();
    g_system_health.internal_temp_c = internal_temp_c;
    
    /* Check internal temperature range */
    if ((internal_temp_c < MIN_OPERATING_TEMP_C) || (internal_temp_c > MAX_OPERATING_TEMP_C))
    {
        temp_healthy = FALSE;
        g_system_health.temperature_status = TEMP_STATUS_FAULT;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_TEMP_RANGE_FAULT, internal_temp_c);
    }
    else if ((internal_temp_c < (MIN_OPERATING_TEMP_C + 10)) || 
             (internal_temp_c > (MAX_OPERATING_TEMP_C - 10)))
    {
        /* Warning range - within spec but approaching limits */
        g_system_health.temperature_status = TEMP_STATUS_WARNING;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_TEMP_WARNING, internal_temp_c);
    }
    else
    {
        g_system_health.temperature_status = TEMP_STATUS_OK;
    }
    
    /* Read external ambient temperature */
    sint16 ambient_temp_c = HAL_ReadAmbientTemperature();
    g_system_health.ambient_temp_c = ambient_temp_c;
    
    /* Check for thermal derating requirements */
    if (internal_temp_c > (MAX_OPERATING_TEMP_C - 15))
    {
        /* Enable thermal derating */
        g_system_health.thermal_derating_active = TRUE;
        SystemDiag_EnableThermalDerating(internal_temp_c);
    }
    else
    {
        g_system_health.thermal_derating_active = FALSE;
        SystemDiag_DisableThermalDerating();
    }
    
    return temp_healthy;
}

/**
 * @brief Verify temperature range requirements
 * @param max_temp_range_c Maximum temperature range requirement
 * @return TRUE if temperature range verified, FALSE otherwise
 */
boolean SystemDiag_VerifyTemperatureRange(sint8 max_temp_range_c)
{
    sint16 current_temp = g_system_health.internal_temp_c;
    
    /* Check if current temperature is within specified range */
    boolean temp_in_range = (current_temp >= MIN_OPERATING_TEMP_C) && 
                           (current_temp <= max_temp_range_c);
    
    /* Update requirement status */
    SystemDiag_UpdateRequirementStatus(REQ_004_TEMP_RANGE, temp_in_range);
    
    if (!temp_in_range)
    {
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_REQ_VIOLATION, REQ_004_TEMP_RANGE);
    }
    
    return temp_in_range;
}

/**
 * @brief Check if maintenance is required
 * @return TRUE if maintenance required, FALSE otherwise
 */
boolean SystemDiag_IsMaintenanceRequired(void)
{
    boolean maintenance_required = FALSE;
    
    /* Check operating hours */
    uint32 operating_hours = g_system_statistics.total_operating_time_ms / 3600000;
    if (operating_hours >= MAINTENANCE_INTERVAL_HOURS)
    {
        maintenance_required = TRUE;
        g_system_health.maintenance_due = TRUE;
    }
    
    /* Check fault accumulation */
    if (g_system_statistics.total_fault_count >= MAX_FAULTS_BEFORE_MAINTENANCE)
    {
        maintenance_required = TRUE;
        g_system_health.maintenance_due = TRUE;
    }
    
    /* Check performance degradation */
    if (g_performance_metrics.command_success_rate < MIN_SUCCESS_RATE_FOR_MAINTENANCE)
    {
        maintenance_required = TRUE;
        g_system_health.maintenance_due = TRUE;
    }
    
    /* Check for critical component wear */
    if (SystemDiag_CheckComponentWear())
    {
        maintenance_required = TRUE;
        g_system_health.maintenance_due = TRUE;
    }
    
    return maintenance_required;
}

/**
 * @brief Check if system health is restored after fault
 * @return TRUE if system health restored, FALSE otherwise
 */
boolean SystemDiag_IsSystemHealthRestored(void)
{
    boolean health_restored = TRUE;
    
    /* Check all critical health indicators */
    if (g_system_health.main_power_status != POWER_STATUS_OK)
    {
        health_restored = FALSE;
    }
    
    if (g_system_health.temperature_status == TEMP_STATUS_FAULT)
    {
        health_restored = FALSE;
    }
    
    if (g_system_health.can_bus_status != COMM_STATUS_OK)
    {
        health_restored = FALSE;
    }
    
    /* Check sensor health */
    if (!g_system_health.sensor_health.light_sensor_ok)
    {
        health_restored = FALSE;
    }
    
    /* Check actuator health */
    if (!g_system_health.actuator_health.dimming_actuator_ok ||
        !g_system_health.actuator_health.position_actuator_ok)
    {
        health_restored = FALSE;
    }
    
    /* Check system performance */
    if (g_performance_metrics.average_response_time_ms > MAX_RESPONSE_TIME_MS)
    {
        health_restored = FALSE;
    }
    
    /* Update health restoration timestamp */
    if (health_restored && (g_system_health.overall_health_status != HEALTH_OK))
    {
        g_system_health.health_restored_time_ms = HAL_GetTimeMs();
        g_system_health.overall_health_status = HEALTH_OK;
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_HEALTH_RESTORED, 0);
    }
    
    return health_restored;
}

/**
 * @brief Log critical fault for permanent record
 * @param fault_code Critical fault code
 * @param timestamp Fault occurrence timestamp
 */
void SystemDiag_LogCriticalFault(safety_fault_code_t fault_code, uint32 timestamp)
{
    /* Store in non-volatile memory for persistent logging */
    critical_fault_record_t fault_record = {
        .fault_code = fault_code,
        .timestamp = timestamp,
        .system_state = MirrorSystem_GetState(),
        .operating_hours = g_system_statistics.total_operating_time_ms / 3600000,
        .sequence_number = g_system_statistics.total_fault_count
    };
    
    /* Store in EEPROM or flash memory */
    HAL_StoreCriticalFaultRecord(&fault_record);
    
    /* Update system statistics */
    g_system_statistics.total_fault_count++;
    g_system_statistics.critical_fault_count++;
    g_system_statistics.last_critical_fault_time_ms = timestamp;
    
    /* Log diagnostic event */
    SystemDiag_LogDiagnosticEvent(DIAG_EVENT_CRITICAL_FAULT, fault_code);
    
    MIRROR_DEBUG_PRINT("Critical fault logged: Code=%d, Time=%lu", fault_code, timestamp);
}

/**
 * @brief Report requirement violation
 * @param requirement_id Violated requirement ID
 */
void SystemDiag_ReportRequirementViolation(system_requirement_id_t requirement_id)
{
    if (requirement_id < REQ_MAX)
    {
        /* Update requirement status */
        g_requirement_status[requirement_id].violation_count++;
        g_requirement_status[requirement_id].last_violation_time = HAL_GetTimeMs();
        g_requirement_status[requirement_id].status = REQ_STATUS_VIOLATED;
        
        /* Log requirement violation */
        SystemDiag_LogDiagnosticEvent(DIAG_EVENT_REQ_VIOLATION, requirement_id);
        
        /* Update system health if critical requirement */
        if (SystemDiag_IsCriticalRequirement(requirement_id))
        {
            g_system_health.overall_health_status = HEALTH_DEGRADED;
        }
        
        MIRROR_DEBUG_PRINT("Requirement violation: REQ-%03d", requirement_id);
    }
}

/**
 * @brief Update performance metrics
 * @param metrics Pointer to performance metrics structure
 */
void SystemDiag_UpdateMetrics(const performance_metrics_t* metrics)
{
    if (metrics != NULL)
    {
        /* Copy metrics with timestamp */
        memcpy(&g_performance_metrics, metrics, sizeof(performance_metrics_t));
        g_system_health.last_metrics_update_ms = HAL_GetTimeMs();
        
        /* Calculate trends */
        SystemDiag_CalculatePerformanceTrends();
        
        /* Check for performance degradation */
        SystemDiag_CheckPerformanceDegradation();
        
        /* Store metrics for historical analysis */
        SystemDiag_StoreMetricsHistory(metrics);
    }
}

/**
 * @brief Get current Mean Time Between Failures (MTBF)
 * @return Current MTBF in hours
 */
uint32 SystemDiag_GetMTBF(void)
{
    uint32 total_operating_hours = g_system_statistics.total_operating_time_ms / 3600000;
    
    if (g_system_statistics.total_fault_count == 0)
    {
        /* No faults recorded - return operating time as MTBF */
        return total_operating_hours;
    }
    
    /* Calculate MTBF as total operating time divided by fault count */
    uint32 mtbf_hours = total_operating_hours / g_system_statistics.total_fault_count;
    
    /* Store calculated MTBF for trend analysis */
    g_system_statistics.calculated_mtbf_hours = mtbf_hours;
    g_system_statistics.last_mtbf_calculation_ms = HAL_GetTimeMs();
    
    return mtbf_hours;
}

/**
 * @brief Disable non-critical functions for safe mode
 */
void SystemDiag_DisableNonCriticalFunctions(void)
{
    /* Disable diagnostic event logging to preserve memory */
    g_diagnostic_data.event_logging_enabled = FALSE;
    
    /* Disable performance monitoring */
    g_diagnostic_data.performance_monitoring_enabled = FALSE;
    
    /* Disable maintenance scheduling */
    g_diagnostic_data.maintenance_monitoring_enabled = FALSE;
    
    /* Keep only critical health monitoring active */
    g_diagnostic_data.critical_monitoring_only = TRUE;
    
    /* Set diagnostic state to degraded */
    g_diagnostic_state = DIAG_STATE_DEGRADED;
    
    /* Log function disable event */
    SystemDiag_LogDiagnosticEvent(DIAG_EVENT_FUNCTIONS_DISABLED, 0);
    
    MIRROR_DEBUG_PRINT("Non-critical diagnostic functions disabled");
}

/**
 * @brief Log emergency event for critical situations
 * @param fault_code Emergency fault code
 * @param timestamp Emergency occurrence timestamp
 */
void SystemDiag_LogEmergencyEvent(safety_fault_code_t fault_code, uint32 timestamp)
{
    /* Store emergency event with highest priority */
    emergency_event_record_t emergency_record = {
        .fault_code = fault_code,
        .timestamp = timestamp,
        .system_state = MirrorSystem_GetState(),
        .emergency_sequence_number = g_system_statistics.emergency_event_count
    };
    
    /* Store in protected non-volatile memory */
    HAL_StoreEmergencyRecord(&emergency_record);
    
    /* Update emergency statistics */
    g_system_statistics.emergency_event_count++;
    g_system_statistics.last_emergency_time_ms = timestamp;
    
    /* Set system health to critical */
    g_system_health.overall_health_status = HEALTH_CRITICAL;
    g_system_health.emergency_active = TRUE;
    
    /* Log emergency diagnostic event */
    SystemDiag_LogDiagnosticEvent(DIAG_EVENT_EMERGENCY, fault_code);
    
    MIRROR_DEBUG_PRINT("EMERGENCY EVENT: Code=%d, Time=%lu", fault_code, timestamp);
}

/**
 * @brief Validate system requirements compliance
 */
static void SystemDiag_ValidateRequirements(void)
{
    uint32 current_time = HAL_GetTimeMs();
    
    /* Validate each system requirement */
    for (uint8 req_id = 0; req_id < REQ_MAX; req_id++)
    {
        boolean requirement_met = FALSE;
        
        /* Validate specific requirements */
        switch ((system_requirement_id_t)req_id)
        {
            case REQ_001_DIMMING_RESPONSE_TIME:
                requirement_met = (g_performance_metrics.average_response_time_ms <= MAX_RESPONSE_TIME_MS);
                break;
                
            case REQ_002_SAFETY_INTEGRITY:
                requirement_met = SystemDiag_ValidateSafetyIntegrity();
                break;
                
            case REQ_003_LIGHT_RANGE:
                requirement_met = SystemDiag_ValidateLightSensorRange();
                break;
                
            case REQ_004_TEMP_RANGE:
                requirement_met = SystemDiag_VerifyTemperatureRange(MAX_OPERATING_TEMP_C);
                break;
                
            case REQ_005_MTBF:
                requirement_met = (SystemDiag_GetMTBF() >= MIN_MTBF_HOURS);
                break;
                
            default:
                requirement_met = TRUE; /* Unknown requirement - assume met */
                break;
        }
        
        /* Update requirement status */
        SystemDiag_UpdateRequirementStatus((system_requirement_id_t)req_id, requirement_met);
        
        /* Update validation timestamp */
        g_requirement_status[req_id].last_validation_time = current_time;
        g_requirement_status[req_id].validation_count++;
    }
    
    /* Log requirement validation completion */
    SystemDiag_LogDiagnosticEvent(DIAG_EVENT_REQ_VALIDATION_COMPLETE, 
                                  g_diagnostic_cycle_count);
}

/**
 * @brief Update requirement status with traceability
 * @param requirement_id Requirement to update
 * @param requirement_met TRUE if requirement met, FALSE if violated
 */
static void SystemDiag_UpdateRequirementStatus(system_requirement_id_t requirement_id, 
                                              boolean requirement_met)
{
    if (requirement_id < REQ_MAX)
    {
        if (requirement_met)
        {
            g_requirement_status[requirement_id].status = REQ_STATUS_MET;
        }
        else
        {
            g_requirement_status[requirement_id].status = REQ_STATUS_VIOLATED;
            g_requirement_status[requirement_id].violation_count++;
            
            /* Log violation for traceability */
            SystemDiag_LogDiagnosticEvent(DIAG_EVENT_REQ_VIOLATION, requirement_id);
        }
    }
}

/**
 * @brief Perform system health assessment
 */
static void SystemDiag_PerformHealthAssessment(void)
{
    uint32 current_time = HAL_GetTimeMs();
    
    /* Test all critical subsystems */
    boolean power_ok = SystemDiag_TestPowerSupply();
    boolean temp_ok = SystemDiag_TestTemperatureMonitoring();
    boolean comm_ok = SystemDiag_TestCommunication();
    
    /* Assess sensor health */
    SystemDiag_AssessSensorHealth();
    
    /* Assess actuator health */
    SystemDiag_AssessActuatorHealth();
    
    /* Calculate overall health status */
    if (power_ok && temp_ok && comm_ok && 
        g_system_health.sensor_health.light_sensor_ok &&
        g_system_health.actuator_health.dimming_actuator_ok)
    {
        if (g_system_health.overall_health_status == HEALTH_CRITICAL ||
            g_system_health.overall_health_status == HEALTH_FAULT)
        {
            /* Health restored from critical/fault state */
            g_system_health.overall_health_status = HEALTH_OK;
            g_system_health.health_restored_time_ms = current_time;
            SystemDiag_LogDiagnosticEvent(DIAG_EVENT_HEALTH_RESTORED, 0);
        }
        else
        {
            g_system_health.overall_health_status = HEALTH_OK;
        }
    }
    else if (power_ok && temp_ok)
    {
        /* Some secondary systems degraded but core systems OK */
        g_system_health.overall_health_status = HEALTH_DEGRADED;
    }
    else
    {
        /* Critical systems not OK */
        g_system_health.overall_health_status = HEALTH_FAULT;
    }
    
    /* Update health assessment timestamp */
    g_system_health.last_health_check_ms = current_time;
    
    /* Log health assessment result */
    SystemDiag_LogDiagnosticEvent(DIAG_EVENT_HEALTH_ASSESSMENT, 
                                  g_system_health.overall_health_status);
}

/**
 * @brief Initialize performance monitoring
 */
static void SystemDiag_InitializePerformanceMonitoring(void)
{
    /* Initialize performance metrics */
    g_performance_metrics.average_response_time_ms = 0;
    g_performance_metrics.system_uptime_hours = 0;
    g_performance_metrics.fault_free_operating_hours = 0;
    g_performance_metrics.availability_percent = 100.0f;
    g_performance_metrics.total_commands_executed = 0;
    g_performance_metrics.successful_commands = 0;
    g_performance_metrics.command_success_rate = 100.0f;
    
    /* Initialize system statistics */
    g_system_statistics.startup_time_ms = HAL_GetTimeMs();
    g_system_statistics.total_operating_time_ms = 0;
    g_system_statistics.total_fault_count = 0;
    g_system_statistics.critical_fault_count = 0;
    g_system_statistics.emergency_event_count = 0;
    
    /* Enable performance monitoring */
    g_diagnostic_data.performance_monitoring_enabled = TRUE;
    
    MIRROR_DEBUG_PRINT("Performance monitoring initialized");
}