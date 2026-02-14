/**
 * @file ev_powertrain_control.c
 * @brief Electric Vehicle Powertrain Control System
 * @version 3.1
 * @date 2025
 * 
 * Ford Motor Corporation - EV Powertrain Control Implementation
 * Battery Management System, Motor Control, and Power Electronics
 * Hardware-software emulation and BMS testing capabilities
 */

#include "ev_powertrain_control.h"
#include "battery_management.h"
#include "motor_control.h"
#include "power_electronics.h"
#include "thermal_management.h"
#include "safety_monitor.h"

/* Global EV System State */
static ev_system_state_t g_ev_state = EV_STATE_INIT;
static ev_powertrain_data_t g_powertrain_data = {0};
static ev_control_commands_t g_control_commands = {0};

/* Sub-system instances */
static bms_instance_t g_bms_instance;
static motor_ctrl_instance_t g_motor_instance;
static power_electronics_t g_power_electronics;
static thermal_mgmt_t g_thermal_mgmt;

/* Performance metrics */
static ev_performance_metrics_t g_performance_metrics = {0};

/**
 * @brief Initialize EV Powertrain Control System
 * @return EV_OK on success, error code on failure
 */
ev_result_t EV_PowertrainControl_Init(void)
{
    ev_result_t result = EV_OK;
    
    /* Initialize hardware abstraction layer */
    HAL_Init();
    
    /* Initialize Battery Management System */
    result = BMS_Initialize(&g_bms_instance);
    if (result != EV_OK)
    {
        EV_DEBUG_PRINT("BMS initialization failed: %d", result);
        return EV_ERROR_BMS_INIT;
    }
    
    /* Initialize Motor Control System */
    result = MotorCtrl_Initialize(&g_motor_instance);
    if (result != EV_OK)
    {
        EV_DEBUG_PRINT("Motor control initialization failed: %d", result);
        return EV_ERROR_MOTOR_INIT;
    }
    
    /* Initialize Power Electronics */
    result = PowerElectronics_Initialize(&g_power_electronics);
    if (result != EV_OK)
    {
        EV_DEBUG_PRINT("Power electronics initialization failed: %d", result);
        return EV_ERROR_POWER_INIT;
    }
    
    /* Initialize Thermal Management */
    result = ThermalMgmt_Initialize(&g_thermal_mgmt);
    if (result != EV_OK)
    {
        EV_DEBUG_PRINT("Thermal management initialization failed: %d", result);
        return EV_ERROR_THERMAL_INIT;
    }
    
    /* Initialize safety monitoring */
    SafetyMonitor_EV_Initialize();
    
    g_ev_state = EV_STATE_READY;
    
    EV_DEBUG_PRINT("EV Powertrain Control System initialized successfully");
    
    return EV_OK;
}

/**
 * @brief Main EV Powertrain Control Execution
 * Called every 1ms for high-frequency control
 */
void EV_PowertrainControl_Main(void)
{
    static uint32_t cycle_counter = 0;
    
    /* Read vehicle inputs and sensors */
    EV_ReadVehicleInputs();
    
    /* Execute BMS functions (every cycle) */
    BMS_MainFunction(&g_bms_instance, &g_powertrain_data);
    
    /* Execute motor control (every cycle) */
    MotorCtrl_MainFunction(&g_motor_instance, &g_powertrain_data, &g_control_commands);
    
    /* Execute power electronics control (every cycle) */
    PowerElectronics_MainFunction(&g_power_electronics, &g_powertrain_data);
    
    /* Execute thermal management (every 10ms) */
    if ((cycle_counter % 10) == 0)
    {
        ThermalMgmt_MainFunction(&g_thermal_mgmt, &g_powertrain_data);
    }
    
    /* Execute system state machine */
    EV_ExecuteStateMachine();
    
    /* Execute safety monitoring */
    SafetyMonitor_EV_Execute(&g_powertrain_data);
    
    /* Update performance metrics (every 100ms) */
    if ((cycle_counter % 100) == 0)
    {
        EV_UpdatePerformanceMetrics();
    }
    
    /* Apply control outputs */
    EV_ApplyControlOutputs();
    
    cycle_counter++;
}

/**
 * @brief Read vehicle inputs and sensor data
 */
static void EV_ReadVehicleInputs(void)
{
    /* Read accelerator pedal position */
    g_powertrain_data.accelerator_pedal_percent = ADC_ReadAcceleratorPedal();
    
    /* Read brake pedal position */
    g_powertrain_data.brake_pedal_percent = ADC_ReadBrakePedal();
    
    /* Read gear selector position */
    g_powertrain_data.gear_position = GPIO_ReadGearSelector();
    
    /* Read vehicle speed from wheel speed sensors */
    g_powertrain_data.vehicle_speed_kmh = CAN_ReadVehicleSpeed();
    
    /* Read steering wheel angle */
    g_powertrain_data.steering_angle_degrees = CAN_ReadSteeringAngle();
    
    /* Read ambient temperature */
    g_powertrain_data.ambient_temperature_celsius = ADC_ReadAmbientTemperature();
    
    /* Calculate driver torque demand */
    g_powertrain_data.driver_torque_demand_nm = EV_CalculateDriverTorqueDemand();
    
    /* Calculate regenerative braking demand */
    if (g_powertrain_data.brake_pedal_percent > 0)
    {
        g_powertrain_data.regen_braking_demand_nm = EV_CalculateRegenDemand();
    }
    else
    {
        g_powertrain_data.regen_braking_demand_nm = 0.0f;
    }
}

/**
 * @brief Execute EV system state machine
 */
static void EV_ExecuteStateMachine(void)
{
    ev_system_state_t next_state = g_ev_state;
    
    switch (g_ev_state)
    {
        case EV_STATE_INIT:
            /* System is initializing */
            if (BMS_IsReady(&g_bms_instance) && MotorCtrl_IsReady(&g_motor_instance))
            {
                next_state = EV_STATE_READY;
            }
            break;
            
        case EV_STATE_READY:
            /* System ready, waiting for drive enable */
            if (EV_IsDriveEnabled())
            {
                next_state = EV_STATE_DRIVE;
            }
            else if (EV_IsChargingConnected())
            {
                next_state = EV_STATE_CHARGING;
            }
            break;
            
        case EV_STATE_DRIVE:
            /* Vehicle is in drive mode */
            EV_ExecuteDriveMode();
            
            if (!EV_IsDriveEnabled())
            {
                next_state = EV_STATE_READY;
            }
            else if (SafetyMonitor_EV_IsCriticalFault())
            {
                next_state = EV_STATE_FAULT;
            }
            break;
            
        case EV_STATE_CHARGING:
            /* Vehicle is charging */
            EV_ExecuteChargingMode();
            
            if (!EV_IsChargingConnected())
            {
                next_state = EV_STATE_READY;
            }
            break;
            
        case EV_STATE_FAULT:
            /* System in fault condition */
            EV_ExecuteFaultMode();
            
            if (EV_CanRecoverFromFault())
            {
                next_state = EV_STATE_READY;
            }
            break;
            
        default:
            next_state = EV_STATE_FAULT;
            break;
    }
    
    /* State transition handling */
    if (next_state != g_ev_state)
    {
        EV_HandleStateTransition(g_ev_state, next_state);
        g_ev_state = next_state;
    }
}

/**
 * @brief Execute drive mode operations
 */
static void EV_ExecuteDriveMode(void)
{
    float motor_torque_command = 0.0f;
    float power_limit_kw = 0.0f;
    
    /* Get power limit from BMS */
    power_limit_kw = BMS_GetMaxDischargePower(&g_bms_instance);
    
    /* Calculate motor torque command */
    if (g_powertrain_data.brake_pedal_percent > REGEN_BRAKE_THRESHOLD)
    {
        /* Regenerative braking mode */
        motor_torque_command = -g_powertrain_data.regen_braking_demand_nm;
        
        /* Limit regenerative power by BMS charge capability */
        float max_regen_power = BMS_GetMaxChargePower(&g_bms_instance);
        if (fabsf(motor_torque_command * g_powertrain_data.motor_speed_rpm / 9550.0f) > max_regen_power)
        {
            motor_torque_command = -(max_regen_power * 9550.0f) / g_powertrain_data.motor_speed_rpm;
        }
    }
    else
    {
        /* Motoring mode */
        motor_torque_command = g_powertrain_data.driver_torque_demand_nm;
        
        /* Apply power limit */
        float requested_power = motor_torque_command * g_powertrain_data.motor_speed_rpm / 9550.0f;
        if (requested_power > power_limit_kw)
        {
            motor_torque_command = (power_limit_kw * 9550.0f) / g_powertrain_data.motor_speed_rpm;
        }
    }
    
    /* Apply thermal derating */
    motor_torque_command = ThermalMgmt_ApplyDerating(&g_thermal_mgmt, motor_torque_command);
    
    /* Set motor command */
    g_control_commands.motor_torque_command_nm = motor_torque_command;
    
    /* Update efficiency optimization */
    EV_OptimizeEfficiency();
}

/**
 * @brief Calculate driver torque demand from accelerator pedal
 * @return Torque demand in Nm
 */
static float EV_CalculateDriverTorqueDemand(void)
{
    float torque_demand = 0.0f;
    float pedal_position = g_powertrain_data.accelerator_pedal_percent;
    
    if (pedal_position < PEDAL_DEAD_ZONE_PERCENT)
    {
        torque_demand = 0.0f;
    }
    else
    {
        /* Apply torque curve based on pedal position and vehicle speed */
        torque_demand = EV_LookupTorqueCurve(pedal_position, g_powertrain_data.vehicle_speed_kmh);
        
        /* Apply sport/eco mode modifiers */
        switch (g_powertrain_data.drive_mode)
        {
            case EV_DRIVE_MODE_ECO:
                torque_demand *= ECO_MODE_TORQUE_FACTOR;
                break;
                
            case EV_DRIVE_MODE_SPORT:
                torque_demand *= SPORT_MODE_TORQUE_FACTOR;
                break;
                
            case EV_DRIVE_MODE_NORMAL:
            default:
                /* No modification */
                break;
        }
    }
    
    /* Apply maximum torque limit */
    if (torque_demand > MAX_MOTOR_TORQUE_NM)
    {
        torque_demand = MAX_MOTOR_TORQUE_NM;
    }
    
    return torque_demand;
}

/**
 * @brief Battery Management System core functionality
 * Implements Ford's BMS testing and validation procedures
 */
ev_result_t BMS_MainFunction(bms_instance_t* bms, ev_powertrain_data_t* data)
{
    if (bms == NULL || data == NULL)
    {
        return EV_ERROR_INVALID_PARAMS;
    }
    
    /* Read battery cell voltages */
    BMS_ReadCellVoltages(bms);
    
    /* Read battery cell temperatures */
    BMS_ReadCellTemperatures(bms);
    
    /* Read battery current */
    BMS_ReadCurrent(bms);
    
    /* Calculate State of Charge (SOC) */
    BMS_CalculateSOC(bms);
    
    /* Calculate State of Health (SOH) */
    BMS_CalculateSOH(bms);
    
    /* Execute cell balancing */
    BMS_ExecuteCellBalancing(bms);
    
    /* Monitor safety limits */
    BMS_MonitorSafetyLimits(bms);
    
    /* Update powertrain data */
    data->battery_voltage_v = bms->pack_voltage;
    data->battery_current_a = bms->pack_current;
    data->battery_soc_percent = bms->state_of_charge;
    data->battery_temperature_celsius = bms->max_cell_temperature;
    data->battery_power_kw = (bms->pack_voltage * bms->pack_current) / 1000.0f;
    
    return EV_OK;
}

/**
 * @brief Execute charging mode operations
 * Implements AC and DC fast charging protocols
 */
static void EV_ExecuteChargingMode(void)
{
    charging_state_t charging_state = CHARGING_STATE_IDLE;
    float charging_current_limit = 0.0f;
    float charging_voltage_limit = 0.0f;
    
    /* Determine charging type and limits */
    if (EV_IsDCFastCharging())
    {
        charging_state = CHARGING_STATE_DC_FAST;
        charging_current_limit = DC_FAST_CHARGE_CURRENT_LIMIT_A;
        charging_voltage_limit = DC_FAST_CHARGE_VOLTAGE_LIMIT_V;
    }
    else if (EV_IsACCharging())
    {
        charging_state = CHARGING_STATE_AC;
        charging_current_limit = AC_CHARGE_CURRENT_LIMIT_A;
        charging_voltage_limit = AC_CHARGE_VOLTAGE_LIMIT_V;
    }
    
    /* Apply BMS charging limits */
    BMS_ApplyChargingLimits(&g_bms_instance, &charging_current_limit, &charging_voltage_limit);
    
    /* Apply thermal limits during charging */
    ThermalMgmt_ApplyChargingLimits(&g_thermal_mgmt, &charging_current_limit);
    
    /* Control charging process */
    g_control_commands.charging_current_command_a = charging_current_limit;
    g_control_commands.charging_voltage_command_v = charging_voltage_limit;
    
    /* Monitor charging completion */
    if (g_powertrain_data.battery_soc_percent >= CHARGING_COMPLETE_SOC_PERCENT)
    {
        EV_CompleteCharging();
    }
}

/**
 * @brief Update EV performance metrics
 * Tracking efficiency, range, and energy consumption
 */
static void EV_UpdatePerformanceMetrics(void)
{
    static uint32_t energy_integration_counter = 0;
    static float energy_consumed_wh = 0.0f;
    
    /* Calculate instantaneous efficiency */
    if (g_powertrain_data.vehicle_speed_kmh > MIN_SPEED_FOR_EFFICIENCY_CALC)
    {
        float power_consumed_kw = fabsf(g_powertrain_data.battery_power_kw);
        g_performance_metrics.efficiency_kmh_per_kwh = 
            g_powertrain_data.vehicle_speed_kmh / power_consumed_kw;
    }
    
    /* Integrate energy consumption */
    energy_consumed_wh += fabsf(g_powertrain_data.battery_power_kw) * 
                         PERFORMANCE_UPDATE_PERIOD_S / 3600.0f;
    energy_integration_counter++;
    
    /* Update average energy consumption every minute */
    if (energy_integration_counter >= (60 / PERFORMANCE_UPDATE_PERIOD_S))
    {
        g_performance_metrics.average_energy_consumption_kwh_per_100km = 
            (energy_consumed_wh / 1000.0f) * 100.0f / g_performance_metrics.total_distance_km;
        
        energy_integration_counter = 0;
        energy_consumed_wh = 0.0f;
    }
    
    /* Calculate remaining range */
    float usable_energy_kwh = g_powertrain_data.battery_soc_percent * 
                             BATTERY_TOTAL_CAPACITY_KWH / 100.0f;
    g_performance_metrics.estimated_range_km = 
        usable_energy_kwh * g_performance_metrics.efficiency_kmh_per_kwh;
    
    /* Update peak power tracking */
    if (fabsf(g_powertrain_data.battery_power_kw) > g_performance_metrics.peak_power_kw)
    {
        g_performance_metrics.peak_power_kw = fabsf(g_powertrain_data.battery_power_kw);
    }
}

/**
 * @brief Apply control outputs to hardware
 */
static void EV_ApplyControlOutputs(void)
{
    /* Apply motor torque command */
    MotorCtrl_SetTorqueCommand(&g_motor_instance, g_control_commands.motor_torque_command_nm);
    
    /* Apply inverter commands */
    PowerElectronics_SetInverterCommand(&g_power_electronics, 
                                        g_control_commands.inverter_enable,
                                        g_control_commands.inverter_mode);
    
    /* Apply charging commands if in charging mode */
    if (g_ev_state == EV_STATE_CHARGING)
    {
        ChargingSystem_SetCurrentCommand(g_control_commands.charging_current_command_a);
        ChargingSystem_SetVoltageCommand(g_control_commands.charging_voltage_command_v);
    }
    
    /* Apply cooling system commands */
    ThermalMgmt_SetCoolingCommand(&g_thermal_mgmt, g_control_commands.cooling_pump_speed_percent);
}

/**
 * @brief Get current EV system state
 * @return Current system state
 */
ev_system_state_t EV_GetSystemState(void)
{
    return g_ev_state;
}

/**
 * @brief Get EV performance metrics
 * @param metrics Pointer to store metrics data
 * @return EV_OK on success
 */
ev_result_t EV_GetPerformanceMetrics(ev_performance_metrics_t* metrics)
{
    if (metrics == NULL)
    {
        return EV_ERROR_INVALID_PARAMS;
    }
    
    memcpy(metrics, &g_performance_metrics, sizeof(ev_performance_metrics_t));
    
    return EV_OK;
}

/**
 * @brief Emergency shutdown of EV powertrain
 */
void EV_EmergencyShutdown(void)
{
    /* Stop motor immediately */
    g_control_commands.motor_torque_command_nm = 0.0f;
    MotorCtrl_EmergencyStop(&g_motor_instance);
    
    /* Disable inverter */
    g_control_commands.inverter_enable = FALSE;
    PowerElectronics_EmergencyDisable(&g_power_electronics);
    
    /* Stop charging if active */
    if (g_ev_state == EV_STATE_CHARGING)
    {
        ChargingSystem_EmergencyStop();
    }
    
    /* Activate emergency cooling */
    ThermalMgmt_EmergencyMode(&g_thermal_mgmt);
    
    /* Set fault state */
    g_ev_state = EV_STATE_FAULT;
    
    EV_DEBUG_PRINT("EV Emergency shutdown executed");
}