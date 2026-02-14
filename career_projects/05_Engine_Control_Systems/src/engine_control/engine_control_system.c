/**
 * @file engine_control_system.c
 * @brief Main Engine Control System Implementation
 * @version 2.1
 * @date 2025
 * 
 * Comprehensive engine control system for Natural Gas and IC engines
 * Supports single ECM architecture with advanced control algorithms
 * Compliant with ISO 26262 and SAE J1939 standards
 */

#include "engine_control_system.h"
#include "pid_controller.h"
#include "engine_diagnostics.h"
#include "j1939_protocol.h"
#include "throttle_body_control.h"

/* Global engine control state */
static engine_control_state_t g_engine_state = ENGINE_STATE_INIT;
static engine_parameters_t g_engine_params = {0};
static control_mode_t g_control_mode = CONTROL_MODE_IDLE;

/* Engine operating data */
static engine_data_t g_engine_data = {0};
static control_outputs_t g_control_outputs = {0};

/* PID Controllers */
static pid_controller_t g_speed_controller;
static pid_controller_t g_torque_controller;
static pid_controller_t g_emission_controller;

/* Safety monitoring */
static safety_monitor_t g_safety_monitor = {0};

/**
 * @brief Initialize Engine Control System
 * @return ECS_OK on success, error code on failure
 */
ecs_result_t ECS_Initialize(void)
{
    ecs_result_t result = ECS_OK;
    
    /* Initialize hardware abstraction layer */
    HAL_Init();
    
    /* Initialize communication protocols */
    result = J1939_Initialize();
    if (result != ECS_OK)
    {
        return ECS_ERROR_COMM_INIT;
    }
    
    /* Initialize engine diagnostics */
    result = EngDiag_Initialize();
    if (result != ECS_OK)
    {
        return ECS_ERROR_DIAG_INIT;
    }
    
    /* Initialize PID controllers */
    result = ECS_InitializePIDControllers();
    if (result != ECS_OK)
    {
        return ECS_ERROR_CONTROLLER_INIT;
    }
    
    /* Initialize throttle body control */
    result = TBC_Initialize();
    if (result != ECS_OK)
    {
        return ECS_ERROR_THROTTLE_INIT;
    }
    
    /* Load engine calibration parameters */
    result = ECS_LoadCalibrationParameters();
    if (result != ECS_OK)
    {
        return ECS_ERROR_CALIBRATION;
    }
    
    /* Initialize safety monitoring */
    SafetyMon_Initialize(&g_safety_monitor);
    
    g_engine_state = ENGINE_STATE_INACTIVE;
    g_control_mode = CONTROL_MODE_IDLE;
    
    ECS_DEBUG_PRINT("Engine Control System initialized successfully");
    
    return ECS_OK;
}

/**
 * @brief Main engine control execution loop
 */
void ECS_Main(void)
{
    static uint32_t control_cycle_counter = 0;
    
    while (g_engine_state != ENGINE_STATE_SHUTDOWN)
    {
        /* Read engine sensors */
        ECS_ReadSensorInputs();
        
        /* Process communication messages */
        J1939_ProcessMessages();
        
        /* Execute control algorithm */
        switch (g_engine_state)
        {
            case ENGINE_STATE_INACTIVE:
                ECS_ProcessInactiveState();
                break;
                
            case ENGINE_STATE_STARTING:
                ECS_ProcessStartingState();
                break;
                
            case ENGINE_STATE_RUNNING:
                ECS_ProcessRunningState();
                break;
                
            case ENGINE_STATE_STOPPING:
                ECS_ProcessStoppingState();
                break;
                
            case ENGINE_STATE_FAULT:
                ECS_ProcessFaultState();
                break;
                
            default:
                g_engine_state = ENGINE_STATE_INACTIVE;
                break;
        }
        
        /* Execute safety monitoring */
        SafetyMon_Execute(&g_safety_monitor, &g_engine_data);
        
        /* Update control outputs */
        ECS_UpdateControlOutputs();
        
        /* Send diagnostic messages */
        if ((control_cycle_counter % 10) == 0)
        {
            ECS_SendDiagnosticData();
        }
        
        /* Increment cycle counter */
        control_cycle_counter++;
        
        /* Wait for next control cycle */
        HAL_Delay(CONTROL_CYCLE_TIME_MS);
    }
}

/**
 * @brief Read sensor inputs and update engine data
 */
static void ECS_ReadSensorInputs(void)
{
    /* Read engine speed sensor */
    g_engine_data.engine_speed_rpm = ADC_ReadEngineSpeed();
    
    /* Read throttle position sensor */
    g_engine_data.throttle_position_percent = ADC_ReadThrottlePosition();
    
    /* Read intake manifold pressure */
    g_engine_data.manifold_pressure_kpa = ADC_ReadManifoldPressure();
    
    /* Read engine coolant temperature */
    g_engine_data.coolant_temp_celsius = ADC_ReadCoolantTemperature();
    
    /* Read intake air temperature */
    g_engine_data.intake_temp_celsius = ADC_ReadIntakeTemperature();
    
    /* Read oxygen sensor */
    g_engine_data.lambda_value = ADC_ReadOxygenSensor();
    
    /* Read fuel pressure (for natural gas engines) */
    if (g_engine_params.engine_type == ENGINE_TYPE_NATURAL_GAS)
    {
        g_engine_data.fuel_pressure_kpa = ADC_ReadFuelPressure();
    }
    
    /* Calculate derived parameters */
    g_engine_data.engine_load_percent = ECS_CalculateEngineLoad();
    g_engine_data.air_flow_kg_per_hour = ECS_CalculateAirFlow();
    
    /* Update sensor status */
    ECS_UpdateSensorStatus();
}

/**
 * @brief Process engine running state
 */
static void ECS_ProcessRunningState(void)
{
    float speed_setpoint, torque_setpoint, emission_setpoint;
    float speed_output, torque_output, emission_output;
    
    /* Determine control setpoints based on driver demand and operating conditions */
    speed_setpoint = ECS_CalculateSpeedSetpoint();
    torque_setpoint = ECS_CalculateTorqueSetpoint();
    emission_setpoint = ECS_CalculateEmissionSetpoint();
    
    /* Execute PID control loops */
    speed_output = PID_Update(&g_speed_controller, 
                              speed_setpoint, 
                              g_engine_data.engine_speed_rpm);
    
    torque_output = PID_Update(&g_torque_controller, 
                               torque_setpoint, 
                               g_engine_data.engine_torque_nm);
    
    emission_output = PID_Update(&g_emission_controller, 
                                 emission_setpoint, 
                                 g_engine_data.lambda_value);
    
    /* Apply control outputs */
    g_control_outputs.fuel_command_percent = ECS_CalculateFuelCommand(torque_output, emission_output);
    g_control_outputs.ignition_timing_degrees = ECS_CalculateIgnitionTiming(speed_output, torque_output);
    g_control_outputs.throttle_command_percent = ECS_CalculateThrottleCommand(speed_output);
    
    /* Apply engine protection limits */
    ECS_ApplyProtectionLimits();
    
    /* Update engine state machine */
    if (g_engine_data.engine_speed_rpm < ENGINE_MIN_IDLE_SPEED)
    {
        g_engine_state = ENGINE_STATE_STOPPING;
    }
    else if (SafetyMon_IsFaultDetected(&g_safety_monitor))
    {
        g_engine_state = ENGINE_STATE_FAULT;
    }
}

/**
 * @brief Initialize PID controllers
 * @return ECS_OK on success, error code on failure
 */
static ecs_result_t ECS_InitializePIDControllers(void)
{
    /* Speed controller initialization */
    g_speed_controller.kp = g_engine_params.speed_kp;
    g_speed_controller.ki = g_engine_params.speed_ki;
    g_speed_controller.kd = g_engine_params.speed_kd;
    g_speed_controller.output_min = -100.0f;
    g_speed_controller.output_max = 100.0f;
    PID_Initialize(&g_speed_controller);
    
    /* Torque controller initialization */
    g_torque_controller.kp = g_engine_params.torque_kp;
    g_torque_controller.ki = g_engine_params.torque_ki;
    g_torque_controller.kd = g_engine_params.torque_kd;
    g_torque_controller.output_min = 0.0f;
    g_torque_controller.output_max = 100.0f;
    PID_Initialize(&g_torque_controller);
    
    /* Emission controller initialization */
    g_emission_controller.kp = g_engine_params.emission_kp;
    g_emission_controller.ki = g_engine_params.emission_ki;
    g_emission_controller.kd = g_engine_params.emission_kd;
    g_emission_controller.output_min = -10.0f;
    g_emission_controller.output_max = 10.0f;
    PID_Initialize(&g_emission_controller);
    
    ECS_DEBUG_PRINT("PID controllers initialized");
    
    return ECS_OK;
}

/**
 * @brief Calculate engine load percentage
 * @return Engine load in percent
 */
static float ECS_CalculateEngineLoad(void)
{
    float load_percent;
    float theoretical_air_flow;
    
    /* Calculate theoretical air flow at current speed and throttle */
    theoretical_air_flow = ECS_GetTheoreticalAirFlow(g_engine_data.engine_speed_rpm, 
                                                     g_engine_data.throttle_position_percent);
    
    if (theoretical_air_flow > 0.0f)
    {
        load_percent = (g_engine_data.air_flow_kg_per_hour / theoretical_air_flow) * 100.0f;
    }
    else
    {
        load_percent = 0.0f;
    }
    
    /* Limit to valid range */
    if (load_percent > 100.0f) load_percent = 100.0f;
    if (load_percent < 0.0f) load_percent = 0.0f;
    
    return load_percent;
}

/**
 * @brief Calculate fuel command based on torque and emission control
 * @param torque_output Torque controller output
 * @param emission_output Emission controller output
 * @return Fuel command in percent
 */
static float ECS_CalculateFuelCommand(float torque_output, float emission_output)
{
    float base_fuel_command;
    float fuel_command;
    
    /* Base fuel calculation from lookup tables */
    base_fuel_command = ECS_LookupBaseFuel(g_engine_data.engine_speed_rpm, 
                                           g_engine_data.engine_load_percent);
    
    /* Apply torque correction */
    fuel_command = base_fuel_command + (torque_output * g_engine_params.torque_fuel_gain);
    
    /* Apply emission correction */
    fuel_command += (emission_output * g_engine_params.emission_fuel_gain);
    
    /* Apply temperature corrections */
    fuel_command *= ECS_GetTemperatureCorrection(g_engine_data.coolant_temp_celsius);
    
    /* Apply altitude correction */
    fuel_command *= ECS_GetAltitudeCorrection(g_engine_data.manifold_pressure_kpa);
    
    /* Limit fuel command */
    if (fuel_command > MAX_FUEL_COMMAND) fuel_command = MAX_FUEL_COMMAND;
    if (fuel_command < MIN_FUEL_COMMAND) fuel_command = MIN_FUEL_COMMAND;
    
    return fuel_command;
}

/**
 * @brief Send diagnostic data via J1939
 */
static void ECS_SendDiagnosticData(void)
{
    j1939_message_t msg;
    
    /* Send engine data message (PGN 61444) */
    msg.pgn = J1939_PGN_ENGINE_DATA;
    msg.data[0] = (uint8_t)(g_engine_data.engine_speed_rpm / 0.125f);
    msg.data[1] = (uint8_t)(g_engine_data.engine_speed_rpm / 0.125f) >> 8;
    msg.data[2] = (uint8_t)(g_engine_data.engine_torque_nm / 1.0f);
    msg.data[3] = (uint8_t)(g_engine_data.coolant_temp_celsius + 40);
    msg.data[4] = (uint8_t)(g_engine_data.manifold_pressure_kpa / 2.0f);
    msg.data[5] = (uint8_t)(g_engine_data.throttle_position_percent * 2.55f);
    msg.data[6] = 0xFF; /* Reserved */
    msg.data[7] = 0xFF; /* Reserved */
    msg.dlc = 8;
    
    J1939_SendMessage(&msg);
    
    /* Send emission data if natural gas engine */
    if (g_engine_params.engine_type == ENGINE_TYPE_NATURAL_GAS)
    {
        ECS_SendEmissionData();
    }
}

/**
 * @brief Get engine control system status
 * @return Current engine state
 */
engine_control_state_t ECS_GetState(void)
{
    return g_engine_state;
}

/**
 * @brief Set engine control mode
 * @param mode Desired control mode
 * @return ECS_OK on success, error code on failure
 */
ecs_result_t ECS_SetControlMode(control_mode_t mode)
{
    if (mode >= CONTROL_MODE_MAX)
    {
        return ECS_ERROR_INVALID_PARAMS;
    }
    
    g_control_mode = mode;
    
    ECS_DEBUG_PRINT("Control mode changed to: %d", mode);
    
    return ECS_OK;
}

/**
 * @brief Emergency shutdown of engine control system
 */
void ECS_EmergencyShutdown(void)
{
    /* Stop all control outputs */
    g_control_outputs.fuel_command_percent = 0.0f;
    g_control_outputs.ignition_timing_degrees = 0.0f;
    g_control_outputs.throttle_command_percent = 0.0f;
    
    /* Update hardware outputs */
    ECS_UpdateControlOutputs();
    
    /* Set fault state */
    g_engine_state = ENGINE_STATE_FAULT;
    
    /* Log emergency shutdown */
    EngDiag_LogFault(FAULT_CODE_EMERGENCY_SHUTDOWN, FAULT_SEVERITY_CRITICAL);
    
    ECS_DEBUG_PRINT("Emergency shutdown executed");
}

/**
 * @brief Deinitialize engine control system
 */
void ECS_Deinitialize(void)
{
    /* Stop all controllers */
    PID_Reset(&g_speed_controller);
    PID_Reset(&g_torque_controller);
    PID_Reset(&g_emission_controller);
    
    /* Deinitialize subsystems */
    J1939_Deinitialize();
    EngDiag_Deinitialize();
    TBC_Deinitialize();
    
    g_engine_state = ENGINE_STATE_SHUTDOWN;
    
    ECS_DEBUG_PRINT("Engine Control System deinitialized");
}