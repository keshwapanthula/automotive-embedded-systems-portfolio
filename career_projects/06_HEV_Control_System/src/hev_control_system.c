/**
 * @file hev_control_system.c
 * @brief Hybrid Electric Vehicle Control System Implementation
 * @version 3.0
 * @date 2025
 * 
 * Complete HEV controller with Electric Solo, Engine Solo, and Blending modes
 * Implements energy management, regenerative braking, and battery protection
 */

#include "hev_control_system.h"
#include "battery_management.h"
#include "motor_control.h"
#include "energy_management.h"

/* HEV System State */
static hev_state_t g_hev_state = HEV_STATE_INIT;
static hev_mode_t g_operating_mode = HEV_MODE_ELECTRIC_SOLO;
static vehicle_data_t g_vehicle_data = {0};
static torque_distribution_t g_torque_dist = {0};

/* Subsystem Controllers */
static battery_mgmt_t g_battery_mgmt;
static motor_control_t g_motor_ctrl;
static energy_mgmt_t g_energy_mgmt;

/**
 * @brief Initialize HEV Control System
 * @return HEV_OK on success, error code on failure
 */
hev_result_t HEV_Initialize(void)
{
    hev_result_t result = HEV_OK;
    
    /* Initialize battery management system */
    result = BatteryMgmt_Initialize(&g_battery_mgmt);
    if (result != HEV_OK) return result;
    
    /* Initialize motor control */
    result = MotorCtrl_Initialize(&g_motor_ctrl);
    if (result != HEV_OK) return result;
    
    /* Initialize energy management */
    result = EnergyMgmt_Initialize(&g_energy_mgmt);
    if (result != HEV_OK) return result;
    
    g_hev_state = HEV_STATE_READY;
    g_operating_mode = HEV_MODE_ELECTRIC_SOLO;
    
    return HEV_OK;
}

/**
 * @brief Main HEV control execution
 */
void HEV_Main(void)
{
    /* Read vehicle inputs */
    HEV_ReadVehicleInputs();
    
    /* Update battery management */
    BatteryMgmt_Update(&g_battery_mgmt, &g_vehicle_data);
    
    /* Determine optimal operating mode */
    g_operating_mode = EnergyMgmt_DetermineOptimalMode(&g_energy_mgmt, &g_vehicle_data);
    
    /* Execute operating mode */
    switch (g_operating_mode)
    {
        case HEV_MODE_ELECTRIC_SOLO:
            HEV_ExecuteElectricSolo();
            break;
            
        case HEV_MODE_ENGINE_SOLO:
            HEV_ExecuteEngineSolo();
            break;
            
        case HEV_MODE_BLENDING:
            HEV_ExecuteBlendingMode();
            break;
            
        case HEV_MODE_REGENERATIVE_BRAKING:
            HEV_ExecuteRegenerativeBraking();
            break;
            
        default:
            HEV_ExecuteElectricSolo(); /* Default to electric */
            break;
    }
    
    /* Apply torque distribution */
    HEV_ApplyTorqueDistribution();
}

/**
 * @brief Execute Electric Solo Mode
 */
static void HEV_ExecuteElectricSolo(void)
{
    float motor_torque_request;
    
    /* Calculate motor torque based on driver demand */
    motor_torque_request = g_vehicle_data.accelerator_pedal_percent * 
                          g_motor_ctrl.max_torque_nm / 100.0f;
    
    /* Apply battery power limits */
    motor_torque_request = BatteryMgmt_LimitTorque(&g_battery_mgmt, motor_torque_request);
    
    /* Set motor torque */
    g_torque_dist.motor_torque_nm = motor_torque_request;
    g_torque_dist.engine_torque_nm = 0.0f;
    
    /* Monitor battery SOC for mode transition */
    if (g_battery_mgmt.state_of_charge_percent < ELECTRIC_MODE_MIN_SOC)
    {
        g_operating_mode = HEV_MODE_BLENDING;
    }
}

/**
 * @brief Execute Blending Mode for optimal efficiency
 */
static void HEV_ExecuteBlendingMode(void)
{
    float total_torque_request;
    float optimal_split_ratio;
    
    /* Calculate total torque demand */
    total_torque_request = g_vehicle_data.accelerator_pedal_percent * 
                          (g_motor_ctrl.max_torque_nm + ENGINE_MAX_TORQUE_NM) / 100.0f;
    
    /* Determine optimal power split */
    optimal_split_ratio = EnergyMgmt_CalculateOptimalSplit(&g_energy_mgmt, 
                                                           total_torque_request,
                                                           &g_vehicle_data);
    
    /* Distribute torque between motor and engine */
    g_torque_dist.motor_torque_nm = total_torque_request * optimal_split_ratio;
    g_torque_dist.engine_torque_nm = total_torque_request * (1.0f - optimal_split_ratio);
    
    /* Apply constraints */
    HEV_ApplyTorqueConstraints();
}

/**
 * @brief Execute Regenerative Braking
 */
static void HEV_ExecuteRegenerativeBraking(void)
{
    float regen_torque;
    float max_regen_power;
    
    /* Calculate maximum regenerative power based on battery capacity */
    max_regen_power = BatteryMgmt_GetMaxRegenPower(&g_battery_mgmt);
    
    /* Calculate regenerative torque based on brake pedal position */
    regen_torque = g_vehicle_data.brake_pedal_percent * MAX_REGEN_TORQUE_NM / 100.0f;
    
    /* Limit regenerative torque by battery power acceptance */
    if ((regen_torque * g_vehicle_data.vehicle_speed_kmh / 3.6f) > max_regen_power)
    {
        regen_torque = max_regen_power * 3.6f / g_vehicle_data.vehicle_speed_kmh;
    }
    
    /* Apply regenerative braking */
    g_torque_dist.motor_torque_nm = -regen_torque; /* Negative for regeneration */
    g_torque_dist.engine_torque_nm = 0.0f;
    
    /* Calculate energy recovery */
    float recovered_energy = regen_torque * g_vehicle_data.vehicle_speed_kmh / 3.6f * 0.01f; /* kWh */
    BatteryMgmt_AddEnergy(&g_battery_mgmt, recovered_energy);
}