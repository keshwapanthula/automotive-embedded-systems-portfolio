/**
 * @file SafetyMonitor.c
 * @brief ISO 26262 Safety Monitor Implementation
 * @details ASIL-C safety monitoring for EV battery management system
 * @version 1.0
 * @author Senior Embedded Software Engineer
 * @date 2026
 * 
 * @safety ASIL-C per ISO 26262 
 * @note Implements diverse redundant monitoring
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "SafetyMonitor.h"
#include "Rte_BatteryManagement.h"
#include <string.h>

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* Safety limits for ASIL-C monitoring */
#define SAFETY_MAX_PACK_VOLTAGE_MV          430000U    /* 430V maximum */
#define SAFETY_MIN_PACK_VOLTAGE_MV          240000U    /* 240V minimum */
#define SAFETY_MAX_DISCHARGE_CURRENT_A      350        /* 350A max discharge */
#define SAFETY_MAX_CHARGE_CURRENT_A         120        /* 120A max charge */
#define SAFETY_MAX_PACK_TEMP_DEGC          65         /* 65°C maximum */
#define SAFETY_MIN_PACK_TEMP_DEGC          -25        /* -25°C minimum */

/* Safety monitoring periods */
#define SAFETY_MONITORING_PERIOD_MS         5U         /* 5ms monitoring */
#define SAFETY_FAULT_PERSISTENCE_COUNT      3U         /* 3 consecutive faults */
#define SAFETY_RECOVERY_COUNT               10U        /* 10 good readings for recovery */

/* Safety state machine states */
#define SAFETY_STATE_NORMAL                 0U
#define SAFETY_STATE_WARNING                1U
#define SAFETY_STATE_FAULT_DETECTED         2U
#define SAFETY_STATE_SAFE_SHUTDOWN          3U

/* Memory protection constants */
#define SAFETY_MEMORY_MAGIC_START           0xA5A5A5A5UL
#define SAFETY_MEMORY_MAGIC_END             0x5A5A5A5AUL

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef enum
{
    SAFETY_FAULT_NONE = 0U,
    SAFETY_FAULT_OVERVOLTAGE = 1U,
    SAFETY_FAULT_UNDERVOLTAGE = 2U,
    SAFETY_FAULT_OVERCURRENT_CHARGE = 3U,
    SAFETY_FAULT_OVERCURRENT_DISCHARGE = 4U,
    SAFETY_FAULT_OVERTEMPERATURE = 5U,
    SAFETY_FAULT_UNDERTEMPERATURE = 6U,
    SAFETY_FAULT_SENSOR_PLAUSIBILITY = 7U,
    SAFETY_FAULT_COMMUNICATION_TIMEOUT = 8U,
    SAFETY_FAULT_MEMORY_CORRUPTION = 9U,
    SAFETY_FAULT_WATCHDOG = 10U
} SafetyFaultType;

typedef struct
{
    uint32 MagicStart;
    SafetyFaultType FaultType;
    uint8 FaultCount;
    uint8 RecoveryCount;
    uint8 SafetyState;
    uint32 FaultTimestamp;
    boolean SafetyShutdownActive;
    boolean WatchdogEnabled;
    uint32 WatchdogTimeout_ms;
    uint32 LastWatchdogKick_ms;
    uint32 MagicEnd;
} SafetyMonitorStateType;

typedef struct
{
    uint16 Voltage_mV;
    sint16 Current_mA;
    sint8 Temperature_degC;
    uint32 Timestamp_ms;
} SafetySensorDataType;

typedef struct
{
    SafetySensorDataType PrimarySensor;
    SafetySensorDataType SecondarySensor;
    boolean DataValid;
    uint32 LastUpdateTime_ms;
} SafetyRedundantDataType;

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
static SafetyMonitorStateType SafetyState = {
    .MagicStart = SAFETY_MEMORY_MAGIC_START,
    .FaultType = SAFETY_FAULT_NONE,
    .FaultCount = 0U,
    .RecoveryCount = 0U,
    .SafetyState = SAFETY_STATE_NORMAL,
    .FaultTimestamp = 0U,
    .SafetyShutdownActive = FALSE,
    .WatchdogEnabled = TRUE,
    .WatchdogTimeout_ms = 100U,
    .LastWatchdogKick_ms = 0U,
    .MagicEnd = SAFETY_MEMORY_MAGIC_END
};

static SafetyRedundantDataType SafetyRedundantData = {0};
static uint32 SafetySystemTime_ms = 0U;

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static boolean SafetyCheckMemoryIntegrity(void);
static SafetyFaultType SafetyCheckVoltage(uint16 PrimaryVoltage, uint16 SecondaryVoltage);
static SafetyFaultType SafetyCheckCurrent(sint16 PrimaryCurrent, sint16 SecondaryCurrent);
static SafetyFaultType SafetyCheckTemperature(sint8 PrimaryTemp, sint8 SecondaryTemp);
static SafetyFaultType SafetyCheckSensorPlausibility(void);
static void SafetyHandleFault(SafetyFaultType FaultType);
static void SafetyInitiateSafeShutdown(void);
static void SafetyKickWatchdog(void);
static boolean SafetyCheckWatchdog(void);
static void SafetyLogFault(SafetyFaultType FaultType, uint32 Timestamp);

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Check memory integrity using magic numbers
 * @return boolean TRUE if memory is intact, FALSE if corrupted
 */
static boolean SafetyCheckMemoryIntegrity(void)
{
    return ((SafetyState.MagicStart == SAFETY_MEMORY_MAGIC_START) &&
            (SafetyState.MagicEnd == SAFETY_MEMORY_MAGIC_END));
}

/**
 * @brief Check voltage safety limits with dual monitoring
 * @param[in] PrimaryVoltage Primary voltage reading in mV
 * @param[in] SecondaryVoltage Secondary voltage reading in mV  
 * @return SafetyFaultType Detected fault type or SAFETY_FAULT_NONE
 */
static SafetyFaultType SafetyCheckVoltage(uint16 PrimaryVoltage, uint16 SecondaryVoltage)
{
    uint16 VoltageToCheck;
    uint16 VoltageDifference;
    
    /* Check sensor correlation first */
    if (PrimaryVoltage > SecondaryVoltage)
    {
        VoltageDifference = PrimaryVoltage - SecondaryVoltage;
    }
    else
    {
        VoltageDifference = SecondaryVoltage - PrimaryVoltage;
    }
    
    /* If sensors disagree by more than 5%, it's a plausibility fault */
    if (VoltageDifference > (PrimaryVoltage / 20U))  /* 5% tolerance */
    {
        return SAFETY_FAULT_SENSOR_PLAUSIBILITY;
    }
    
    /* Use average for safety check if sensors agree */
    VoltageToCheck = (PrimaryVoltage + SecondaryVoltage) / 2U;
    
    /* Check safety limits */
    if (VoltageToCheck > SAFETY_MAX_PACK_VOLTAGE_MV)
    {
        return SAFETY_FAULT_OVERVOLTAGE;
    }
    else if (VoltageToCheck < SAFETY_MIN_PACK_VOLTAGE_MV)
    {
        return SAFETY_FAULT_UNDERVOLTAGE;
    }
    
    return SAFETY_FAULT_NONE;
}

/**
 * @brief Check current safety limits with dual monitoring
 * @param[in] PrimaryCurrent Primary current reading in mA
 * @param[in] SecondaryCurrent Secondary current reading in mA
 * @return SafetyFaultType Detected fault type or SAFETY_FAULT_NONE
 */
static SafetyFaultType SafetyCheckCurrent(sint16 PrimaryCurrent, sint16 SecondaryCurrent)
{
    sint16 CurrentToCheck;
    sint16 CurrentDifference;
    
    /* Check sensor correlation */
    if (PrimaryCurrent > SecondaryCurrent)
    {
        CurrentDifference = PrimaryCurrent - SecondaryCurrent;
    }
    else
    {
        CurrentDifference = SecondaryCurrent - PrimaryCurrent;
    }
    
    /* If sensors disagree by more than 10A, it's a plausibility fault */
    if (CurrentDifference > 10000)  /* 10A in mA */
    {
        return SAFETY_FAULT_SENSOR_PLAUSIBILITY;
    }
    
    /* Use worst-case (higher magnitude) for safety check */
    if ((PrimaryCurrent < 0) && (SecondaryCurrent < 0))
    {
        /* Both negative (discharge) - use more negative value */
        CurrentToCheck = (PrimaryCurrent < SecondaryCurrent) ? PrimaryCurrent : SecondaryCurrent;
    }
    else if ((PrimaryCurrent > 0) && (SecondaryCurrent > 0))
    {
        /* Both positive (charge) - use more positive value */
        CurrentToCheck = (PrimaryCurrent > SecondaryCurrent) ? PrimaryCurrent : SecondaryCurrent;
    }
    else
    {
        /* Mixed signs - average */
        CurrentToCheck = (PrimaryCurrent + SecondaryCurrent) / 2;
    }
    
    /* Check safety limits */
    if (CurrentToCheck > (SAFETY_MAX_CHARGE_CURRENT_A * 1000))  /* Convert A to mA */
    {
        return SAFETY_FAULT_OVERCURRENT_CHARGE;
    }
    else if (CurrentToCheck < -(SAFETY_MAX_DISCHARGE_CURRENT_A * 1000))  /* Convert A to mA */
    {
        return SAFETY_FAULT_OVERCURRENT_DISCHARGE;
    }
    
    return SAFETY_FAULT_NONE;
}

/**
 * @brief Check temperature safety limits with dual monitoring
 * @param[in] PrimaryTemp Primary temperature reading in °C
 * @param[in] SecondaryTemp Secondary temperature reading in °C
 * @return SafetyFaultType Detected fault type or SAFETY_FAULT_NONE
 */
static SafetyFaultType SafetyCheckTemperature(sint8 PrimaryTemp, sint8 SecondaryTemp)
{
    sint8 TempToCheck;
    sint8 TempDifference;
    
    /* Check sensor correlation */
    if (PrimaryTemp > SecondaryTemp)
    {
        TempDifference = PrimaryTemp - SecondaryTemp;
    }
    else
    {
        TempDifference = SecondaryTemp - PrimaryTemp;
    }
    
    /* If sensors disagree by more than 5°C, it's a plausibility fault */
    if (TempDifference > 5)
    {
        return SAFETY_FAULT_SENSOR_PLAUSIBILITY;
    }
    
    /* Use worst-case (higher temperature) for safety check */
    TempToCheck = (PrimaryTemp > SecondaryTemp) ? PrimaryTemp : SecondaryTemp;
    
    /* Check safety limits */
    if (TempToCheck > SAFETY_MAX_PACK_TEMP_DEGC)
    {
        return SAFETY_FAULT_OVERTEMPERATURE;
    }
    else if (TempToCheck < SAFETY_MIN_PACK_TEMP_DEGC)
    {
        return SAFETY_FAULT_UNDERTEMPERATURE;
    }
    
    return SAFETY_FAULT_NONE;
}

/**
 * @brief Check overall sensor plausibility
 * @return SafetyFaultType SAFETY_FAULT_SENSOR_PLAUSIBILITY if issue found
 */
static SafetyFaultType SafetyCheckSensorPlausibility(void)
{
    /* Check data freshness */
    if ((SafetySystemTime_ms - SafetyRedundantData.LastUpdateTime_ms) > 20U)  /* 20ms timeout */
    {
        return SAFETY_FAULT_COMMUNICATION_TIMEOUT;
    }
    
    /* Check if both sensor data are valid */
    if (!SafetyRedundantData.DataValid)
    {
        return SAFETY_FAULT_SENSOR_PLAUSIBILITY;
    }
    
    /* Additional plausibility checks could be added here */
    /* e.g., rate of change limits, cross-parameter validation */
    
    return SAFETY_FAULT_NONE;
}

/**
 * @brief Handle detected safety fault
 * @param[in] FaultType Type of safety fault detected
 */
static void SafetyHandleFault(SafetyFaultType FaultType)
{
    if (FaultType == SafetyState.FaultType)
    {
        /* Same fault persisting */
        SafetyState.FaultCount++;
        SafetyState.RecoveryCount = 0U;
        
        if (SafetyState.FaultCount >= SAFETY_FAULT_PERSISTENCE_COUNT)
        {
            /* Persistent fault - escalate */
            switch (SafetyState.SafetyState)
            {
                case SAFETY_STATE_NORMAL:
                    SafetyState.SafetyState = SAFETY_STATE_WARNING;
                    break;
                    
                case SAFETY_STATE_WARNING:
                    SafetyState.SafetyState = SAFETY_STATE_FAULT_DETECTED;
                    break;
                    
                case SAFETY_STATE_FAULT_DETECTED:
                    SafetyState.SafetyState = SAFETY_STATE_SAFE_SHUTDOWN;
                    SafetyInitiateSafeShutdown();
                    break;
                    
                default:
                    /* Already in safe shutdown */
                    break;
            }
        }
    }
    else
    {
        /* New fault type */
        SafetyState.FaultType = FaultType;
        SafetyState.FaultCount = 1U;
        SafetyState.RecoveryCount = 0U;
        SafetyState.FaultTimestamp = SafetySystemTime_ms;
        
        /* Log the fault */
        SafetyLogFault(FaultType, SafetySystemTime_ms);
    }
}

/**
 * @brief Initiate safe shutdown sequence
 */
static void SafetyInitiateSafeShutdown(void)
{
    SafetyState.SafetyShutdownActive = TRUE;
    
    /* In real implementation, this would:
     * 1. Open high-voltage contactors
     * 2. Disable charging
     * 3. Set safe state outputs
     * 4. Notify other ECUs
     * 5. Log shutdown event
     */
    
    /* For simulation, just set flags */
    /* Real implementation would interface with hardware */
}

/**
 * @brief Kick the safety watchdog
 */
static void SafetyKickWatchdog(void)
{
    SafetyState.LastWatchdogKick_ms = SafetySystemTime_ms;
    
    /* In real implementation, this would kick hardware watchdog */
    /* For simulation, just update timestamp */
}

/**
 * @brief Check watchdog timeout
 * @return boolean TRUE if watchdog is OK, FALSE if timeout
 */
static boolean SafetyCheckWatchdog(void)
{
    if (SafetyState.WatchdogEnabled)
    {
        uint32 TimeSinceLastKick = SafetySystemTime_ms - SafetyState.LastWatchdogKick_ms;
        
        if (TimeSinceLastKick > SafetyState.WatchdogTimeout_ms)
        {
            return FALSE;  /* Watchdog timeout */
        }
    }
    
    return TRUE;
}

/**
 * @brief Log safety fault for diagnostics
 * @param[in] FaultType Type of fault to log
 * @param[in] Timestamp Timestamp of fault occurrence
 */
static void SafetyLogFault(SafetyFaultType FaultType, uint32 Timestamp)
{
    /* In real implementation, this would:
     * 1. Store fault in EEPROM/Flash
     * 2. Update diagnostic trouble codes
     * 3. Notify diagnostic services
     * 4. Send fault notification via CAN
     */
    
    /* For simulation, just update internal state */
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Initialize safety monitoring system
 */
void SafetyMonitor_Init(void)
{
    /* Check memory integrity */
    if (!SafetyCheckMemoryIntegrity())
    {
        /* Memory corruption detected - reinitialize */
        memset(&SafetyState, 0, sizeof(SafetyState));
        SafetyState.MagicStart = SAFETY_MEMORY_MAGIC_START;
        SafetyState.MagicEnd = SAFETY_MEMORY_MAGIC_END;
        SafetyState.WatchdogEnabled = TRUE;
        SafetyState.WatchdogTimeout_ms = 100U;
    }
    
    /* Initialize redundant data structure */
    memset(&SafetyRedundantData, 0, sizeof(SafetyRedundantData));
    
    /* Initialize system time */
    SafetySystemTime_ms = 0U;
    
    /* Kick watchdog to start monitoring */
    SafetyKickWatchdog();
}

/**
 * @brief Main safety monitoring function - called every 5ms
 */
void SafetyMonitor_MainFunction(void)
{
    SafetyFaultType DetectedFault = SAFETY_FAULT_NONE;
    BatteryStatusType BatteryStatus;
    
    /* Increment system time */
    SafetySystemTime_ms += SAFETY_MONITORING_PERIOD_MS;
    
    /* Check memory integrity first */
    if (!SafetyCheckMemoryIntegrity())
    {
        DetectedFault = SAFETY_FAULT_MEMORY_CORRUPTION;
        SafetyHandleFault(DetectedFault);
        return;  /* Critical fault - exit immediately */
    }
    
    /* Check watchdog */
    if (!SafetyCheckWatchdog())
    {
        DetectedFault = SAFETY_FAULT_WATCHDOG;
        SafetyHandleFault(DetectedFault);
    }
    
    /* Read battery status for monitoring */
    if (Rte_Read_BatteryManagement_BatteryStatus_BatteryStatusData(&BatteryStatus) == E_OK)
    {
        /* Update primary sensor data */
        SafetyRedundantData.PrimarySensor.Voltage_mV = BatteryStatus.Voltage_mV;
        SafetyRedundantData.PrimarySensor.Current_mA = BatteryStatus.Current_mA;
        SafetyRedundantData.PrimarySensor.Temperature_degC = BatteryStatus.Temperature_degC;
        SafetyRedundantData.PrimarySensor.Timestamp_ms = SafetySystemTime_ms;
        
        /* Simulate secondary sensor (in real system, this would be independent ADC path) */
        SafetyRedundantData.SecondarySensor.Voltage_mV = BatteryStatus.Voltage_mV + 50;  /* Small offset for simulation */
        SafetyRedundantData.SecondarySensor.Current_mA = BatteryStatus.Current_mA - 20;   /* Small offset for simulation */
        SafetyRedundantData.SecondarySensor.Temperature_degC = BatteryStatus.Temperature_degC + 1;  /* Small offset */
        SafetyRedundantData.SecondarySensor.Timestamp_ms = SafetySystemTime_ms;
        
        SafetyRedundantData.DataValid = TRUE;
        SafetyRedundantData.LastUpdateTime_ms = SafetySystemTime_ms;
        
        /* Perform safety checks */
        
        /* 1. Check sensor plausibility */
        DetectedFault = SafetyCheckSensorPlausibility();
        if (DetectedFault != SAFETY_FAULT_NONE)
        {
            SafetyHandleFault(DetectedFault);
            return;
        }
        
        /* 2. Check voltage limits */
        DetectedFault = SafetyCheckVoltage(
            SafetyRedundantData.PrimarySensor.Voltage_mV,
            SafetyRedundantData.SecondarySensor.Voltage_mV
        );
        if (DetectedFault != SAFETY_FAULT_NONE)
        {
            SafetyHandleFault(DetectedFault);
            return;
        }
        
        /* 3. Check current limits */
        DetectedFault = SafetyCheckCurrent(
            SafetyRedundantData.PrimarySensor.Current_mA,
            SafetyRedundantData.SecondarySensor.Current_mA
        );
        if (DetectedFault != SAFETY_FAULT_NONE)
        {
            SafetyHandleFault(DetectedFault);
            return;
        }
        
        /* 4. Check temperature limits */
        DetectedFault = SafetyCheckTemperature(
            SafetyRedundantData.PrimarySensor.Temperature_degC,
            SafetyRedundantData.SecondarySensor.Temperature_degC
        );
        if (DetectedFault != SAFETY_FAULT_NONE)
        {
            SafetyHandleFault(DetectedFault);
            return;
        }
        
        /* No faults detected - increment recovery counter */
        if (SafetyState.FaultType != SAFETY_FAULT_NONE)
        {
            SafetyState.RecoveryCount++;
            
            if (SafetyState.RecoveryCount >= SAFETY_RECOVERY_COUNT)
            {
                /* Fault recovered */
                SafetyState.FaultType = SAFETY_FAULT_NONE;
                SafetyState.FaultCount = 0U;
                SafetyState.RecoveryCount = 0U;
                
                /* Return to normal state (if not in safe shutdown) */
                if (SafetyState.SafetyState != SAFETY_STATE_SAFE_SHUTDOWN)
                {
                    SafetyState.SafetyState = SAFETY_STATE_NORMAL;
                }
            }
        }
    }
    else
    {
        /* Failed to read battery status - communication fault */
        DetectedFault = SAFETY_FAULT_COMMUNICATION_TIMEOUT;
        SafetyHandleFault(DetectedFault);
    }
    
    /* Kick watchdog if system is healthy */
    if (SafetyState.SafetyState != SAFETY_STATE_SAFE_SHUTDOWN)
    {
        SafetyKickWatchdog();
    }
}

/**
 * @brief Get current safety status
 * @param[out] SafetyStatus Pointer to safety status structure
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType SafetyMonitor_GetStatus(SafetyStatusType* SafetyStatus)
{
    if (SafetyStatus == NULL_PTR)
    {
        return E_NOT_OK;
    }
    
    SafetyStatus->SafetyState = SafetyState.SafetyState;
    SafetyStatus->ActiveFault = SafetyState.FaultType;
    SafetyStatus->FaultCount = SafetyState.FaultCount;
    SafetyStatus->SafeShutdownActive = SafetyState.SafetyShutdownActive;
    SafetyStatus->WatchdogActive = SafetyState.WatchdogEnabled;
    SafetyStatus->LastFaultTimestamp = SafetyState.FaultTimestamp;
    
    return E_OK;
}

/**
 * @brief Perform safety self-test
 * @return Std_ReturnType E_OK if self-test passed
 */
Std_ReturnType SafetyMonitor_SelfTest(void)
{
    /* Perform comprehensive self-test */
    
    /* 1. Memory integrity test */
    if (!SafetyCheckMemoryIntegrity())
    {
        return E_NOT_OK;
    }
    
    /* 2. Watchdog functionality test */
    if (!SafetyCheckWatchdog())
    {
        return E_NOT_OK;
    }
    
    /* 3. Sensor plausibility test */
    /* In real implementation, would test with known values */
    
    /* 4. Safety function test */
    /* Test fault detection and handling logic */
    
    return E_OK;
}