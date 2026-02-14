/**
 * @file BatteryManagement.c
 * @brief Battery Management System Software Component  
 * @details EV Battery Management algorithms with state estimation and thermal control
 * @version 1.0
 * @author Senior Embedded Software Engineer
 * @date 2026
 * 
 * @note Demonstrates model-based control algorithms for EV systems
 * @safety ASIL-C component per ISO 26262
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "BatteryManagement.h"
#include "Rte_BatteryManagement.h"
#include "adc.h"
#include <math.h>
#include <string.h>

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define BMS_MAX_CELL_VOLTAGE_MV         4200U    /* Maximum safe cell voltage */
#define BMS_MIN_CELL_VOLTAGE_MV         2500U    /* Minimum safe cell voltage */
#define BMS_MAX_PACK_TEMP_DEGC          60       /* Maximum pack temperature */
#define BMS_MIN_PACK_TEMP_DEGC          -20      /* Minimum pack temperature */
#define BMS_MAX_DISCHARGE_CURRENT_A     300      /* Maximum discharge current */
#define BMS_MAX_CHARGE_CURRENT_A        100      /* Maximum charge current */

#define BMS_SOC_LUT_SIZE                21U      /* Size of SOC lookup table */
#define BMS_TEMP_COMPENSATION_FACTOR    0.002f   /* Temperature compensation factor */
#define BMS_COULOMB_COUNTING_EFFICIENCY 0.98f    /* Coulomb counting efficiency */

#define BMS_CELL_COUNT                  96U      /* Number of cells in pack */
#define BMS_SERIES_COUNT                96U      /* Cells in series */
#define BMS_PARALLEL_COUNT              1U       /* Cells in parallel */

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef enum
{
    BMS_MODE_INITIALIZATION = 0U,
    BMS_MODE_NORMAL_OPERATION = 1U,
    BMS_MODE_CHARGING = 2U,
    BMS_MODE_FAULT = 3U,
    BMS_MODE_SHUTDOWN = 4U
} BmsOperatingModeType;

typedef struct
{
    float VoltageOCV_V[BMS_SOC_LUT_SIZE];      /* Open Circuit Voltage lookup */
    float StateOfCharge[BMS_SOC_LUT_SIZE];     /* SOC values for lookup */
} BmsOcvLookupType;

typedef struct
{
    float EstimatedSOC;                /* Kalman filter estimated SOC */
    float EstimatedSOH;                /* State of Health estimate */
    float InternalResistance;          /* Estimated internal resistance */
    float Capacity_Ah;                 /* Current battery capacity */
    float AccumulatedCharge_Ah;        /* Accumulated charge/discharge */
    uint32 CycleCount;                 /* Battery cycle count */
} BmsBatteryStateType;

typedef struct
{
    boolean OvervoltageFlag;
    boolean UndervoltageFlag; 
    boolean OvertemperatureFlag;
    boolean UndertemperatureFlag;
    boolean OvercurrentChargeFlag;
    boolean OvercurrentDischargeFlag;
    boolean CellImbalanceFlag;
    boolean CommunicationFaultFlag;
} BmsFaultStatusType;

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/
/* Open Circuit Voltage vs State of Charge lookup table */
static const BmsOcvLookupType BmsOcvLookup = {
    .VoltageOCV_V = {
        3.20f, 3.35f, 3.45f, 3.52f, 3.57f, 3.61f, 3.65f, 3.68f, 3.72f, 3.76f,
        3.80f, 3.85f, 3.90f, 3.95f, 4.00f, 4.05f, 4.10f, 4.15f, 4.18f, 4.20f, 4.20f
    },
    .StateOfCharge = {
        0.0f, 0.05f, 0.10f, 0.15f, 0.20f, 0.25f, 0.30f, 0.35f, 0.40f, 0.45f,
        0.50f, 0.55f, 0.60f, 0.65f, 0.70f, 0.75f, 0.80f, 0.85f, 0.90f, 0.95f, 1.00f
    }
};

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
static BmsOperatingModeType BmsCurrentMode = BMS_MODE_INITIALIZATION;
static BmsBatteryStateType BmsBatteryState = {0};
static BmsFaultStatusType BmsFaultStatus = {0};
static BatteryStatusType BmsPublicStatus = {0};
static PowerLimitsType BmsPowerLimits = {0};

/* Kalman filter state variables */
static float KalmanState[2] = {0.5f, 0.0f};  /* [SOC, Current_bias] */
static float KalmanCovariance[4] = {1.0f, 0.0f, 0.0f, 1.0f};  /* 2x2 covariance matrix */

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static void BmsInitializeSystem(void);
static void BmsReadSensorData(void);
static void BmsUpdateStateEstimation(void);
static void BmsCalculatePowerLimits(void);
static void BmsCheckFaultConditions(void);
static void BmsUpdateThermalManagement(void);
static float BmsInterpolateSOCFromOCV(float voltage);
static float BmsInterpolateOCVFromSOC(float soc);
static void BmsKalmanFilterUpdate(float measured_voltage, float measured_current, float delta_time);
static void BmsPerformCellBalancing(void);

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Initialize battery management system
 */
static void BmsInitializeSystem(void)
{
    /* Initialize battery state */
    BmsBatteryState.EstimatedSOC = 0.5f;          /* Start at 50% SOC estimate */
    BmsBatteryState.EstimatedSOH = 1.0f;          /* Assume 100% SOH initially */
    BmsBatteryState.InternalResistance = 0.1f;    /* Initial resistance estimate */
    BmsBatteryState.Capacity_Ah = 75.0f;          /* Nominal battery capacity */
    BmsBatteryState.AccumulatedCharge_Ah = 0.0f;
    BmsBatteryState.CycleCount = 0U;
    
    /* Initialize Kalman filter */
    KalmanState[0] = 0.5f;  /* Initial SOC estimate */
    KalmanState[1] = 0.0f;  /* Initial current bias estimate */
    
    /* Clear fault flags */
    memset(&BmsFaultStatus, 0, sizeof(BmsFaultStatus));
    
    BmsCurrentMode = BMS_MODE_NORMAL_OPERATION;
}

/**
 * @brief Read sensor data from ADC channels
 */
static void BmsReadSensorData(void)
{
    Adc_ValueGroupType AdcResults[6];
    Std_ReturnType AdcStatus;
    
    /* Start ADC conversion for battery monitoring group */
    Adc_StartGroupConversion(0U);
    
    /* Read ADC results */
    AdcStatus = Adc_ReadGroup(0U, AdcResults);
    
    if (AdcStatus == E_OK)
    {
        /* Convert ADC readings to engineering units */
        /* Battery voltage: 400V pack scaled to 12-bit ADC */
        BmsPublicStatus.Voltage_mV = (uint16)((AdcResults[ADC_CHANNEL_BATTERY_VOLTAGE] * 400000UL) / 4095UL);
        
        /* Battery current: +/- 300A scaled to 12-bit ADC (2048 = 0A) */
        BmsPublicStatus.Current_mA = (sint16)(((sint32)AdcResults[ADC_CHANNEL_BATTERY_CURRENT] - 2048) * 300000 / 2048);
        
        /* Battery temperature */
        BmsPublicStatus.Temperature_degC = (sint8)((AdcResults[ADC_CHANNEL_MOTOR_TEMP] * 120) / 4095) - 40;
    }
}

/**
 * @brief Interpolate SOC from Open Circuit Voltage
 */
static float BmsInterpolateSOCFromOCV(float voltage)
{
    uint8 i;
    float soc = 0.0f;
    
    /* Clamp voltage to lookup table range */
    if (voltage <= BmsOcvLookup.VoltageOCV_V[0])
    {
        soc = BmsOcvLookup.StateOfCharge[0];
    }
    else if (voltage >= BmsOcvLookup.VoltageOCV_V[BMS_SOC_LUT_SIZE - 1U])
    {
        soc = BmsOcvLookup.StateOfCharge[BMS_SOC_LUT_SIZE - 1U];
    }
    else
    {
        /* Linear interpolation */
        for (i = 0U; i < (BMS_SOC_LUT_SIZE - 1U); i++)
        {
            if ((voltage >= BmsOcvLookup.VoltageOCV_V[i]) && 
                (voltage <= BmsOcvLookup.VoltageOCV_V[i + 1U]))
            {
                float weight = (voltage - BmsOcvLookup.VoltageOCV_V[i]) / 
                              (BmsOcvLookup.VoltageOCV_V[i + 1U] - BmsOcvLookup.VoltageOCV_V[i]);
                
                soc = BmsOcvLookup.StateOfCharge[i] + 
                      weight * (BmsOcvLookup.StateOfCharge[i + 1U] - BmsOcvLookup.StateOfCharge[i]);
                break;
            }
        }
    }
    
    return soc;
}

/**
 * @brief Interpolate OCV from State of Charge
 */
static float BmsInterpolateOCVFromSOC(float soc)
{
    uint8 i;
    float voltage = 0.0f;
    
    /* Clamp SOC to lookup table range */
    if (soc <= BmsOcvLookup.StateOfCharge[0])
    {
        voltage = BmsOcvLookup.VoltageOCV_V[0];
    }
    else if (soc >= BmsOcvLookup.StateOfCharge[BMS_SOC_LUT_SIZE - 1U])
    {
        voltage = BmsOcvLookup.VoltageOCV_V[BMS_SOC_LUT_SIZE - 1U];
    }
    else
    {
        /* Linear interpolation */
        for (i = 0U; i < (BMS_SOC_LUT_SIZE - 1U); i++)
        {
            if ((soc >= BmsOcvLookup.StateOfCharge[i]) && 
                (soc <= BmsOcvLookup.StateOfCharge[i + 1U]))
            {
                float weight = (soc - BmsOcvLookup.StateOfCharge[i]) / 
                              (BmsOcvLookup.StateOfCharge[i + 1U] - BmsOcvLookup.StateOfCharge[i]);
                
                voltage = BmsOcvLookup.VoltageOCV_V[i] + 
                         weight * (BmsOcvLookup.VoltageOCV_V[i + 1U] - BmsOcvLookup.VoltageOCV_V[i]);
                break;
            }
        }
    }
    
    return voltage;
}

/**
 * @brief Extended Kalman Filter for SOC estimation
 */
static void BmsKalmanFilterUpdate(float measured_voltage, float measured_current, float delta_time)
{
    /* State: [SOC, Current_bias] */
    /* Measurement: Terminal voltage */
    
    float dt = delta_time;
    float capacity = BmsBatteryState.Capacity_Ah;
    
    /* Process model: SOC(k+1) = SOC(k) - (Current + bias) * dt / (3600 * Capacity) */
    float predicted_soc = KalmanState[0] - (measured_current + KalmanState[1]) * dt / (3600.0f * capacity);
    float predicted_bias = KalmanState[1];  /* Bias assumed constant */
    
    /* Clamp SOC to valid range */
    if (predicted_soc < 0.0f) predicted_soc = 0.0f;
    if (predicted_soc > 1.0f) predicted_soc = 1.0f;
    
    /* Predicted measurement: Terminal voltage = OCV - I*R */
    float predicted_ocv = BmsInterpolateOCVFromSOC(predicted_soc);
    float predicted_voltage = predicted_ocv - (measured_current + predicted_bias) * BmsBatteryState.InternalResistance;
    
    /* Innovation (measurement residual) */
    float innovation = measured_voltage - predicted_voltage;
    
    /* Innovation covariance (simplified) */
    float innovation_cov = 0.01f;  /* Measurement noise variance */
    
    /* Kalman gain (simplified for 2-state system) */
    float kalman_gain_soc = KalmanCovariance[0] / (KalmanCovariance[0] + innovation_cov);
    float kalman_gain_bias = KalmanCovariance[2] / (KalmanCovariance[2] + innovation_cov);
    
    /* State update */
    KalmanState[0] = predicted_soc + kalman_gain_soc * innovation;
    KalmanState[1] = predicted_bias + kalman_gain_bias * innovation;
    
    /* Covariance update (simplified) */
    KalmanCovariance[0] *= (1.0f - kalman_gain_soc);
    KalmanCovariance[3] *= (1.0f - kalman_gain_bias);
    
    /* Update battery state */
    BmsBatteryState.EstimatedSOC = KalmanState[0];
}

/**
 * @brief Update state estimation using sensor fusion
 */
static void BmsUpdateStateEstimation(void)
{
    static float LastUpdateTime = 0.0f;
    float CurrentTime = 0.01f;  /* Assume 10ms sampling period */
    float DeltaTime = CurrentTime - LastUpdateTime;
    
    /* Convert measured values to floating point */
    float MeasuredVoltage = (float)BmsPublicStatus.Voltage_mV / 1000.0f;  /* Convert to volts */
    float MeasuredCurrent = (float)BmsPublicStatus.Current_mA / 1000.0f;  /* Convert to amps */
    
    /* Run Kalman filter for SOC estimation */
    BmsKalmanFilterUpdate(MeasuredVoltage, MeasuredCurrent, DeltaTime);
    
    /* Update coulomb counting */
    BmsBatteryState.AccumulatedCharge_Ah += (MeasuredCurrent * DeltaTime) / 3600.0f;
    
    /* Update public SOC (convert to percentage) */
    BmsPublicStatus.StateOfCharge_pct = (uint8)(BmsBatteryState.EstimatedSOC * 100.0f);
    BmsPublicStatus.StateOfHealth_pct = (uint8)(BmsBatteryState.EstimatedSOH * 100.0f);
    
    LastUpdateTime = CurrentTime;
}

/**
 * @brief Calculate power limits based on current state
 */
static void BmsCalculatePowerLimits(void)
{
    float CurrentSOC = BmsBatteryState.EstimatedSOC;
    float Temperature = (float)BmsPublicStatus.Temperature_degC;
    float MaxDischargeCurrent = (float)BMS_MAX_DISCHARGE_CURRENT_A;
    float MaxChargeCurrent = (float)BMS_MAX_CHARGE_CURRENT_A;
    float PackVoltage = (float)BmsPublicStatus.Voltage_mV / 1000.0f;
    
    /* Temperature-based current derating */
    if (Temperature < -10.0f)
    {
        MaxDischargeCurrent *= 0.5f;  /* 50% power at low temperature */
        MaxChargeCurrent *= 0.3f;     /* 30% charge power at low temperature */
    }
    else if (Temperature > 50.0f)
    {
        MaxDischargeCurrent *= 0.8f;  /* 80% power at high temperature */
        MaxChargeCurrent *= 0.7f;     /* 70% charge power at high temperature */
    }
    
    /* SOC-based current limiting */
    if (CurrentSOC < 0.05f)  /* Below 5% SOC */
    {
        MaxDischargeCurrent *= 0.1f;  /* Severely limit discharge */
    }
    else if (CurrentSOC < 0.10f)  /* Below 10% SOC */
    {
        MaxDischargeCurrent *= 0.5f;  /* Limit discharge */
    }
    
    if (CurrentSOC > 0.95f)  /* Above 95% SOC */
    {
        MaxChargeCurrent *= 0.1f;  /* Severely limit charge */
    }
    else if (CurrentSOC > 0.90f)  /* Above 90% SOC */
    {
        MaxChargeCurrent *= 0.5f;  /* Limit charge */
    }
    
    /* Calculate power limits */
    BmsPowerLimits.MaxDischargePower_W = (uint16)(MaxDischargeCurrent * PackVoltage);
    BmsPowerLimits.MaxChargePower_W = (uint16)(MaxChargeCurrent * PackVoltage);
    
    /* Set power limit reason */
    if (Temperature < -10.0f || Temperature > 50.0f)
    {
        BmsPowerLimits.PowerLimitReason = 1U;  /* Temperature limited */
    }
    else if (CurrentSOC < 0.10f || CurrentSOC > 0.90f)
    {
        BmsPowerLimits.PowerLimitReason = 2U;  /* SOC limited */
    }
    else
    {
        BmsPowerLimits.PowerLimitReason = 0U;  /* No limits */
    }
}

/**
 * @brief Check fault conditions and update fault status
 */
static void BmsCheckFaultConditions(void)
{
    float PackVoltage = (float)BmsPublicStatus.Voltage_mV;
    float Current = (float)BmsPublicStatus.Current_mA / 1000.0f;  /* Convert to amps */
    sint8 Temperature = BmsPublicStatus.Temperature_degC;
    
    /* Check voltage limits */
    BmsFaultStatus.OvervoltageFlag = (PackVoltage > (BMS_MAX_CELL_VOLTAGE_MV * BMS_SERIES_COUNT));
    BmsFaultStatus.UndervoltageFlag = (PackVoltage < (BMS_MIN_CELL_VOLTAGE_MV * BMS_SERIES_COUNT));
    
    /* Check temperature limits */
    BmsFaultStatus.OvertemperatureFlag = (Temperature > BMS_MAX_PACK_TEMP_DEGC);
    BmsFaultStatus.UndertemperatureFlag = (Temperature < BMS_MIN_PACK_TEMP_DEGC);
    
    /* Check current limits */
    BmsFaultStatus.OvercurrentDischargeFlag = (Current < -(float)BMS_MAX_DISCHARGE_CURRENT_A);
    BmsFaultStatus.OvercurrentChargeFlag = (Current > (float)BMS_MAX_CHARGE_CURRENT_A);
    
    /* Update public fault status */
    BmsPublicStatus.FaultPresent = (BmsFaultStatus.OvervoltageFlag ||
                                   BmsFaultStatus.UndervoltageFlag ||
                                   BmsFaultStatus.OvertemperatureFlag ||
                                   BmsFaultStatus.UndertemperatureFlag ||
                                   BmsFaultStatus.OvercurrentChargeFlag ||
                                   BmsFaultStatus.OvercurrentDischargeFlag);
                                   
    /* Enter fault mode if critical fault detected */
    if (BmsPublicStatus.FaultPresent && (BmsCurrentMode != BMS_MODE_FAULT))
    {
        BmsCurrentMode = BMS_MODE_FAULT;
    }
}

/**
 * @brief Update thermal management requests
 */
static void BmsUpdateThermalManagement(void)
{
    ThermalMgmtRequestType ThermalRequest = {0};
    
    /* Read current thermal management request */
    (void)Rte_Read_ThermalRequest_ThermalMgmtData(&ThermalRequest);
    
    /* Process thermal management based on battery temperature */
    if (BmsPublicStatus.Temperature_degC > 45)
    {
        /* Request cooling if temperature is high */
        ThermalRequest.CoolingRequest = TRUE;
        ThermalRequest.TargetTemp_degC = 35U;
        ThermalRequest.Priority = 200U;  /* High priority */
    }
    else if (BmsPublicStatus.Temperature_degC < -5)
    {
        /* Request heating if temperature is low */
        ThermalRequest.HeatingRequest = TRUE;
        ThermalRequest.TargetTemp_degC = 10U;
        ThermalRequest.Priority = 150U;  /* Medium priority */
    }
    else
    {
        /* Normal temperature range */
        ThermalRequest.CoolingRequest = FALSE;
        ThermalRequest.HeatingRequest = FALSE;
        ThermalRequest.Priority = 100U;  /* Low priority */
    }
}

/**
 * @brief Perform cell balancing algorithm
 */
static void BmsPerformCellBalancing(void)
{
    /* Simplified cell balancing logic */
    /* In real implementation, this would control individual cell balancing circuits */
    
    if (BmsBatteryState.EstimatedSOC > 0.8f)  /* Only balance at high SOC */
    {
        /* Simulate balancing by adjusting SOC estimation slightly */
        /* Real implementation would measure individual cell voltages */
        /* and activate balancing for high cells */
    }
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Battery Management initialization runnable
 */
void BatteryManagement_Init(void)
{
    BmsInitializeSystem();
}

/**
 * @brief 10ms periodic monitoring task
 */
void BatteryManagement_MonitoringTask(void)
{
    /* Read sensor data */
    BmsReadSensorData();
    
    /* Update state estimation */
    BmsUpdateStateEstimation();
    
    /* Calculate power limits */
    BmsCalculatePowerLimits();
    
    /* Check fault conditions */
    BmsCheckFaultConditions();
    
    /* Update thermal management */
    BmsUpdateThermalManagement();
    
    /* Publish battery status */
    (void)Rte_Write_BatteryStatus_BatteryStatusData(&BmsPublicStatus);
    
    /* Publish power limits */
    (void)Rte_Write_PowerLimits_PowerLimitsData(&BmsPowerLimits);
}

/**
 * @brief 100ms periodic balancing task
 */
void BatteryManagement_BalancingTask(void)
{
    BmsPerformCellBalancing();
}

/**
 * @brief Thermal request handler
 */
void BatteryManagement_ThermalRequestHandler(void)
{
    /* Handle incoming thermal management requests */
    /* This runnable is triggered when thermal data is received */
}

/**
 * @brief Mode change handler
 */
void BatteryManagement_ModeChangeHandler(void)
{
    /* Handle battery mode changes */
    /* This runnable is triggered when mode switch occurs */
}

/**
 * @brief Diagnostic handler
 */
void BatteryManagement_DiagnosticHandler(void)
{
    /* Handle diagnostic requests */
    /* This runnable is triggered when diagnostic service is called */
}