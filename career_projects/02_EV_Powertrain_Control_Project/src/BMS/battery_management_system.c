/**
 * @file battery_management_system.c
 * @brief Battery Management System Implementation
 * @version 2.5
 * @date 2025
 * 
 * Ford Motor Corporation - Advanced BMS Implementation
 * Comprehensive battery monitoring, balancing, and safety management
 * Supports cell-level monitoring and thermal management
 */

#include "battery_management_system.h"
#include "bms_safety.h"
#include "cell_monitoring.h"
#include "thermal_management.h"

/* BMS Configuration Constants */
#define BMS_MAX_CELL_VOLTAGE_MV         (4200)  /* 4.2V per cell */
#define BMS_MIN_CELL_VOLTAGE_MV         (2800)  /* 2.8V per cell */
#define BMS_MAX_CELL_TEMP_CELSIUS       (60)    /* Maximum cell temperature */
#define BMS_MIN_CELL_TEMP_CELSIUS       (-20)   /* Minimum cell temperature */
#define BMS_MAX_DISCHARGE_CURRENT_A     (400)   /* Maximum discharge current */
#define BMS_MAX_CHARGE_CURRENT_A        (150)   /* Maximum charge current */

/* Cell balancing parameters */
#define BMS_BALANCE_VOLTAGE_THRESHOLD   (10)    /* 10mV threshold for balancing */
#define BMS_BALANCE_CURRENT_MA          (200)   /* 200mA balancing current */

/* SOC calculation parameters */
#define BMS_COULOMB_COUNTING_EFFICIENCY (0.98f) /* 98% efficiency */
#define BMS_SOC_UPDATE_PERIOD_MS        (100)   /* Update SOC every 100ms */

/* Static variables */
static bms_cell_data_t g_cell_data[BMS_TOTAL_CELLS];
static bms_pack_data_t g_pack_data;
static bms_safety_status_t g_safety_status;
static bms_balancing_state_t g_balancing_state;

/**
 * @brief Initialize Battery Management System
 * @param bms Pointer to BMS instance
 * @return EV_OK on success, error code on failure
 */
ev_result_t BMS_Initialize(bms_instance_t* bms)
{
    if (bms == NULL)
    {
        return EV_ERROR_INVALID_PARAMS;
    }
    
    /* Initialize hardware interfaces */
    BMS_InitializeCellMonitors();
    BMS_InitializeCurrentSensors();
    BMS_InitializeBalancingCircuits();
    
    /* Initialize cell data arrays */
    for (uint16_t i = 0; i < BMS_TOTAL_CELLS; i++)
    {
        g_cell_data[i].voltage_mv = 0;
        g_cell_data[i].temperature_celsius = 25; /* Room temperature default */
        g_cell_data[i].balancing_active = FALSE;
        g_cell_data[i].fault_status = BMS_CELL_STATUS_OK;
    }
    
    /* Initialize pack data */
    g_pack_data.total_voltage_v = 0.0f;
    g_pack_data.current_a = 0.0f;
    g_pack_data.state_of_charge_percent = 50.0f; /* Default 50% SOC */
    g_pack_data.state_of_health_percent = 100.0f;
    g_pack_data.capacity_ah = BMS_NOMINAL_CAPACITY_AH;
    
    /* Initialize safety monitoring */
    BMS_InitializeSafetyMonitoring(&g_safety_status);
    
    /* Load calibration data from EEPROM */
    BMS_LoadCalibrationData(bms);
    
    bms->initialized = TRUE;
    
    BMS_DEBUG_PRINT("BMS initialized with %d cells", BMS_TOTAL_CELLS);
    
    return EV_OK;
}

/**
 * @brief Read all cell voltages using AFE (Analog Front End)
 * @param bms Pointer to BMS instance
 */
void BMS_ReadCellVoltages(bms_instance_t* bms)
{
    uint16_t cell_voltage_mv;
    uint16_t min_voltage = 0xFFFF;
    uint16_t max_voltage = 0;
    uint32_t total_voltage_mv = 0;
    
    /* Read voltages from all cells */
    for (uint16_t cell = 0; cell < BMS_TOTAL_CELLS; cell++)
    {
        /* Read from AFE (LTC6813 or similar) via SPI */
        cell_voltage_mv = AFE_ReadCellVoltage(cell);
        
        /* Apply calibration correction */
        cell_voltage_mv = BMS_ApplyVoltageCalibration(cell, cell_voltage_mv);
        
        /* Store cell voltage */
        g_cell_data[cell].voltage_mv = cell_voltage_mv;
        
        /* Track min/max for pack statistics */
        if (cell_voltage_mv < min_voltage)
        {
            min_voltage = cell_voltage_mv;
            g_pack_data.min_cell_voltage_mv = cell_voltage_mv;
            g_pack_data.min_voltage_cell_index = cell;
        }
        
        if (cell_voltage_mv > max_voltage)
        {
            max_voltage = cell_voltage_mv;
            g_pack_data.max_cell_voltage_mv = cell_voltage_mv;
            g_pack_data.max_voltage_cell_index = cell;
        }
        
        total_voltage_mv += cell_voltage_mv;
        
        /* Check cell voltage limits */
        BMS_CheckCellVoltageLimits(cell, cell_voltage_mv);
    }
    
    /* Calculate pack voltage */
    g_pack_data.total_voltage_v = (float)total_voltage_mv / 1000.0f;
    bms->pack_voltage = g_pack_data.total_voltage_v;
    
    /* Calculate voltage imbalance */
    g_pack_data.voltage_imbalance_mv = max_voltage - min_voltage;
}

/**
 * @brief Read all cell temperatures using thermistors
 * @param bms Pointer to BMS instance
 */
void BMS_ReadCellTemperatures(bms_instance_t* bms)
{
    int8_t cell_temperature;
    int8_t min_temp = 127;
    int8_t max_temp = -128;
    int32_t total_temp = 0;
    uint16_t temp_sensor_count = 0;
    
    /* Read temperatures from thermistors */
    for (uint16_t cell = 0; cell < BMS_TOTAL_CELLS; cell += BMS_CELLS_PER_TEMP_SENSOR)
    {
        /* Read thermistor via ADC */
        uint16_t adc_value = ADC_ReadThermistor(temp_sensor_count);
        
        /* Convert ADC value to temperature using lookup table */
        cell_temperature = BMS_ConvertAdcToTemperature(adc_value);
        
        /* Apply multiple cells to this temperature sensor */
        for (uint8_t i = 0; i < BMS_CELLS_PER_TEMP_SENSOR && (cell + i) < BMS_TOTAL_CELLS; i++)
        {
            g_cell_data[cell + i].temperature_celsius = cell_temperature;
        }
        
        /* Track min/max temperatures */
        if (cell_temperature < min_temp)
        {
            min_temp = cell_temperature;
            g_pack_data.min_temperature_celsius = cell_temperature;
            g_pack_data.min_temp_sensor_index = temp_sensor_count;
        }
        
        if (cell_temperature > max_temp)
        {
            max_temp = cell_temperature;
            g_pack_data.max_temperature_celsius = cell_temperature;
            g_pack_data.max_temp_sensor_index = temp_sensor_count;
        }
        
        total_temp += cell_temperature;
        temp_sensor_count++;
        
        /* Check temperature limits */
        BMS_CheckTemperatureLimits(temp_sensor_count, cell_temperature);
    }
    
    /* Calculate average temperature */
    g_pack_data.average_temperature_celsius = (int8_t)(total_temp / temp_sensor_count);
    bms->max_cell_temperature = g_pack_data.max_temperature_celsius;
}

/**
 * @brief Read battery pack current using hall effect sensor
 * @param bms Pointer to BMS instance
 */
void BMS_ReadCurrent(bms_instance_t* bms)
{
    static float current_filter = 0.0f;
    static uint32_t current_integration_counter = 0;
    static float coulomb_counter_ah = 0.0f;
    
    /* Read current from hall effect sensor */
    uint16_t current_adc = ADC_ReadPackCurrent();
    
    /* Convert ADC to current (A) */
    float instantaneous_current = BMS_ConvertAdcToCurrent(current_adc);
    
    /* Apply low-pass filter to reduce noise */
    const float filter_alpha = 0.1f;
    current_filter = (filter_alpha * instantaneous_current) + ((1.0f - filter_alpha) * current_filter);
    
    /* Store filtered current */
    g_pack_data.current_a = current_filter;
    bms->pack_current = current_filter;
    
    /* Coulomb counting for SOC calculation */
    coulomb_counter_ah += (current_filter * BMS_SOC_UPDATE_PERIOD_MS) / (3600.0f * 1000.0f);
    current_integration_counter++;
    
    /* Update SOC every second */
    if (current_integration_counter >= (1000 / BMS_SOC_UPDATE_PERIOD_MS))
    {
        BMS_UpdateSOCFromCoulombCounting(coulomb_counter_ah);
        coulomb_counter_ah = 0.0f;
        current_integration_counter = 0;
    }
    
    /* Monitor current limits */
    BMS_CheckCurrentLimits(instantaneous_current);
}

/**
 * @brief Calculate State of Charge using multiple algorithms
 * @param bms Pointer to BMS instance
 */
void BMS_CalculateSOC(bms_instance_t* bms)
{
    float soc_coulomb_counting = 0.0f;
    float soc_open_circuit_voltage = 0.0f;
    float soc_kalman_filter = 0.0f;
    
    /* Method 1: Coulomb counting */
    soc_coulomb_counting = BMS_CalculateSOCCoulombCounting();
    
    /* Method 2: Open circuit voltage lookup */
    if (fabsf(g_pack_data.current_a) < BMS_REST_CURRENT_THRESHOLD_A)
    {
        soc_open_circuit_voltage = BMS_LookupSOCFromOCV(g_pack_data.total_voltage_v);
    }
    
    /* Method 3: Kalman filter fusion */
    soc_kalman_filter = BMS_KalmanFilterSOC(soc_coulomb_counting, 
                                             soc_open_circuit_voltage,
                                             g_pack_data.current_a,
                                             g_pack_data.total_voltage_v);
    
    /* Use Kalman filter result as primary SOC */
    g_pack_data.state_of_charge_percent = soc_kalman_filter;
    bms->state_of_charge = g_pack_data.state_of_charge_percent;
    
    /* Limit SOC to valid range */
    if (bms->state_of_charge > 100.0f) bms->state_of_charge = 100.0f;
    if (bms->state_of_charge < 0.0f) bms->state_of_charge = 0.0f;
    
    BMS_DEBUG_PRINT("SOC: Coulomb=%.1f%%, OCV=%.1f%%, Kalman=%.1f%%", 
                     soc_coulomb_counting, soc_open_circuit_voltage, soc_kalman_filter);
}

/**
 * @brief Calculate State of Health based on capacity degradation
 * @param bms Pointer to BMS instance
 */
void BMS_CalculateSOH(bms_instance_t* bms)
{
    static float last_full_charge_capacity_ah = 0.0f;
    static uint32_t full_cycle_count = 0;
    
    /* Detect full charge-discharge cycle completion */
    if (BMS_IsFullCycleCompleted())
    {
        float current_capacity = BMS_MeasureActualCapacity();
        
        /* Calculate SOH based on capacity ratio */
        float capacity_ratio = current_capacity / BMS_NOMINAL_CAPACITY_AH;
        g_pack_data.state_of_health_percent = capacity_ratio * 100.0f;
        
        /* Update capacity for future calculations */
        g_pack_data.capacity_ah = current_capacity;
        last_full_charge_capacity_ah = current_capacity;
        
        full_cycle_count++;
        
        BMS_DEBUG_PRINT("SOH updated: %.1f%% (Capacity: %.1fAh, Cycles: %d)",
                         g_pack_data.state_of_health_percent,
                         current_capacity,
                         full_cycle_count);
    }
    
    bms->state_of_health = g_pack_data.state_of_health_percent;
}

/**
 * @brief Execute cell balancing algorithm
 * @param bms Pointer to BMS instance
 */
void BMS_ExecuteCellBalancing(bms_instance_t* bms)
{
    uint16_t min_voltage = g_pack_data.min_cell_voltage_mv;
    boolean balancing_needed = FALSE;
    
    /* Disable balancing during high current conditions */
    if (fabsf(g_pack_data.current_a) > BMS_MAX_BALANCING_CURRENT_A)
    {
        BMS_DisableAllBalancing();
        return;
    }
    
    /* Check each cell for balancing requirement */
    for (uint16_t cell = 0; cell < BMS_TOTAL_CELLS; cell++)
    {
        uint16_t voltage_diff = g_cell_data[cell].voltage_mv - min_voltage;
        
        if (voltage_diff > BMS_BALANCE_VOLTAGE_THRESHOLD)
        {
            /* Enable balancing for this cell */
            if (!g_cell_data[cell].balancing_active)
            {
                BMS_EnableCellBalancing(cell);
                g_cell_data[cell].balancing_active = TRUE;
                balancing_needed = TRUE;
                
                BMS_DEBUG_PRINT("Balancing enabled for cell %d (voltage diff: %dmV)", 
                                 cell, voltage_diff);
            }
        }
        else
        {
            /* Disable balancing for this cell */
            if (g_cell_data[cell].balancing_active)
            {
                BMS_DisableCellBalancing(cell);
                g_cell_data[cell].balancing_active = FALSE;
                
                BMS_DEBUG_PRINT("Balancing disabled for cell %d", cell);
            }
        }
    }
    
    /* Update balancing state */
    g_balancing_state.balancing_active = balancing_needed;
    g_balancing_state.max_imbalance_mv = g_pack_data.voltage_imbalance_mv;
}

/**
 * @brief Monitor BMS safety limits and generate faults
 * @param bms Pointer to BMS instance
 */
void BMS_MonitorSafetyLimits(bms_instance_t* bms)
{
    boolean fault_detected = FALSE;
    
    /* Check cell voltage limits */
    for (uint16_t cell = 0; cell < BMS_TOTAL_CELLS; cell++)
    {
        if (g_cell_data[cell].voltage_mv > BMS_MAX_CELL_VOLTAGE_MV)
        {
            BMS_SetFault(BMS_FAULT_CELL_OVERVOLTAGE, cell);
            fault_detected = TRUE;
        }
        
        if (g_cell_data[cell].voltage_mv < BMS_MIN_CELL_VOLTAGE_MV)
        {
            BMS_SetFault(BMS_FAULT_CELL_UNDERVOLTAGE, cell);
            fault_detected = TRUE;
        }
    }
    
    /* Check temperature limits */
    if (g_pack_data.max_temperature_celsius > BMS_MAX_CELL_TEMP_CELSIUS)
    {
        BMS_SetFault(BMS_FAULT_OVERTEMPERATURE, g_pack_data.max_temp_sensor_index);
        fault_detected = TRUE;
    }
    
    if (g_pack_data.min_temperature_celsius < BMS_MIN_CELL_TEMP_CELSIUS)
    {
        BMS_SetFault(BMS_FAULT_UNDERTEMPERATURE, g_pack_data.min_temp_sensor_index);
        fault_detected = TRUE;
    }
    
    /* Check current limits */
    if (g_pack_data.current_a > BMS_MAX_DISCHARGE_CURRENT_A)
    {
        BMS_SetFault(BMS_FAULT_OVERCURRENT_DISCHARGE, 0);
        fault_detected = TRUE;
    }
    
    if (g_pack_data.current_a < -BMS_MAX_CHARGE_CURRENT_A)
    {
        BMS_SetFault(BMS_FAULT_OVERCURRENT_CHARGE, 0);
        fault_detected = TRUE;
    }
    
    /* Check voltage imbalance */
    if (g_pack_data.voltage_imbalance_mv > BMS_MAX_VOLTAGE_IMBALANCE_MV)
    {
        BMS_SetFault(BMS_FAULT_VOLTAGE_IMBALANCE, 0);
        fault_detected = TRUE;
    }
    
    /* Update overall safety status */
    g_safety_status.any_fault_active = fault_detected;
}

/**
 * @brief Get maximum discharge power limit
 * @param bms Pointer to BMS instance  
 * @return Maximum power in kW
 */
float BMS_GetMaxDischargePower(bms_instance_t* bms)
{
    float power_limit_voltage = 0.0f;
    float power_limit_current = 0.0f;
    float power_limit_temp = 0.0f;
    float power_limit_soc = 0.0f;
    
    /* Voltage-based power limit */
    if (g_pack_data.min_cell_voltage_mv > BMS_MIN_CELL_VOLTAGE_MV)
    {
        power_limit_voltage = g_pack_data.total_voltage_v * BMS_MAX_DISCHARGE_CURRENT_A / 1000.0f;
    }
    else
    {
        power_limit_voltage = 0.0f; /* No discharge allowed */
    }
    
    /* Current-based power limit */
    power_limit_current = g_pack_data.total_voltage_v * BMS_MAX_DISCHARGE_CURRENT_A / 1000.0f;
    
    /* Temperature-based power limit */
    power_limit_temp = BMS_GetTemperatureLimitedPower(g_pack_data.max_temperature_celsius);
    
    /* SOC-based power limit */
    power_limit_soc = BMS_GetSOCLimitedPower(g_pack_data.state_of_charge_percent);
    
    /* Return minimum of all limits */
    float min_power = power_limit_voltage;
    if (power_limit_current < min_power) min_power = power_limit_current;
    if (power_limit_temp < min_power) min_power = power_limit_temp;
    if (power_limit_soc < min_power) min_power = power_limit_soc;
    
    return min_power;
}

/**
 * @brief Get maximum charge power limit
 * @param bms Pointer to BMS instance
 * @return Maximum charge power in kW
 */
float BMS_GetMaxChargePower(bms_instance_t* bms)
{
    float charge_power_limit = 0.0f;
    
    /* Check if charging is allowed */
    if (g_pack_data.max_cell_voltage_mv >= BMS_MAX_CELL_VOLTAGE_MV ||
        g_pack_data.max_temperature_celsius >= BMS_MAX_CHARGE_TEMP_CELSIUS ||
        g_pack_data.state_of_charge_percent >= 100.0f)
    {
        return 0.0f; /* No charging allowed */
    }
    
    /* Calculate charge power based on voltage and temperature */
    float voltage_limited_current = BMS_GetVoltageLimitedChargeCurrent();
    float temp_limited_current = BMS_GetTempLimitedChargeCurrent();
    
    float min_current = (voltage_limited_current < temp_limited_current) ? 
                        voltage_limited_current : temp_limited_current;
    
    charge_power_limit = g_pack_data.total_voltage_v * min_current / 1000.0f;
    
    return charge_power_limit;
}

/**
 * @brief Check if BMS is ready for operation
 * @param bms Pointer to BMS instance
 * @return TRUE if ready, FALSE otherwise
 */
boolean BMS_IsReady(bms_instance_t* bms)
{
    if (bms == NULL || !bms->initialized)
    {
        return FALSE;
    }
    
    /* Check for active faults */
    if (g_safety_status.any_fault_active)
    {
        return FALSE;
    }
    
    /* Check voltage range */
    if (g_pack_data.total_voltage_v < BMS_MIN_PACK_VOLTAGE_V ||
        g_pack_data.total_voltage_v > BMS_MAX_PACK_VOLTAGE_V)
    {
        return FALSE;
    }
    
    /* Check temperature range */
    if (g_pack_data.max_temperature_celsius > BMS_MAX_OPERATING_TEMP_CELSIUS ||
        g_pack_data.min_temperature_celsius < BMS_MIN_OPERATING_TEMP_CELSIUS)
    {
        return FALSE;
    }
    
    return TRUE;
}