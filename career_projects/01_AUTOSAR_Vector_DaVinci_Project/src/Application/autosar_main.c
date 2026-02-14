/**
 * @file autosar_main.c
 * @brief AUTOSAR Classic Platform Main Application
 * @version 2.1
 * @date 2025
 * 
 * Ford Motor Corporation - AUTOSAR BSW and Application Development
 * Using Vector DaVinci tool for MCAL, BSW, and RTE configuration
 */

#include "Std_Types.h"
#include "Os.h"
#include "Rte_Main.h"
#include "Dem.h"
#include "Det.h"
#include "EcuM.h"
#include "ComM.h"
#include "CanIf.h"
#include "CanSM.h"
#include "PduR.h"
#include "Com.h"
#include "Dcm.h"

/* Application includes */
#include "App_EngineControl.h"
#include "App_VehicleComm.h"
#include "App_Diagnostics.h"

/* Global AUTOSAR application state */
static Std_ReturnType g_autosar_state = E_OK;
static boolean g_system_initialized = FALSE;

/**
 * @brief AUTOSAR Application Main Function
 * Called from OS Task_Main every 10ms
 */
FUNC(void, RTE_APPL_CODE) App_Main(void)
{
    static uint32 cycle_counter = 0;
    
    if (!g_system_initialized)
    {
        /* System not ready yet */
        return;
    }
    
    /* Execute application functions */
    App_EngineControl_MainFunction();
    App_VehicleComm_MainFunction();
    
    /* Execute diagnostics every 100ms */
    if ((cycle_counter % 10) == 0)
    {
        App_Diagnostics_MainFunction();
    }
    
    /* Execute system monitoring */
    App_SystemMonitor_MainFunction();
    
    cycle_counter++;
}

/**
 * @brief AUTOSAR Application Initialization
 * Called after RTE is initialized
 */
FUNC(void, RTE_APPL_CODE) App_Init(void)
{
    Std_ReturnType retVal = E_OK;
    
    /* Initialize application modules */
    retVal |= App_EngineControl_Init();
    retVal |= App_VehicleComm_Init();
    retVal |= App_Diagnostics_Init();
    
    if (retVal == E_OK)
    {
        g_system_initialized = TRUE;
        
        /* Set diagnostic event for successful initialization */
        (void)Dem_SetEventStatus(DEM_EVENT_APP_INIT_SUCCESS, DEM_EVENT_STATUS_PASSED);
    }
    else
    {
        /* Report initialization failure */
        (void)Dem_SetEventStatus(DEM_EVENT_APP_INIT_FAILURE, DEM_EVENT_STATUS_FAILED);
        
        /* Call Det error reporting in development mode */
        #if (STD_ON == APP_DEV_ERROR_DETECT)
        (void)Det_ReportError(APP_MODULE_ID, APP_INSTANCE_ID, APP_INIT_API_ID, APP_E_INIT_FAILED);
        #endif
    }
    
    g_autosar_state = retVal;
}

/**
 * @brief Engine Control Application Module
 * Implements engine management functions via RTE
 */
FUNC(Std_ReturnType, RTE_APPL_CODE) App_EngineControl_Init(void)
{
    /* Initialize engine control parameters */
    App_EngineData.engine_speed_rpm = 0;
    App_EngineData.throttle_position = 0;
    App_EngineData.engine_load = 0;
    App_EngineData.coolant_temperature = -40; /* Default cold temperature */
    
    /* Read calibration parameters from NvM */
    (void)Rte_Read_NvMService_NvMBlock_CalibrationData(&App_CalibrationData);
    
    return E_OK;
}

/**
 * @brief Engine Control Main Function
 * Executes engine control algorithms using RTE interfaces
 */
FUNC(void, RTE_APPL_CODE) App_EngineControl_MainFunction(void)
{
    Std_ReturnType retVal;
    uint16 engineSpeedRaw;
    uint16 throttlePositionRaw;
    uint8 fuelInjectionPulse;
    uint8 ignitionTiming;
    
    /* Read sensor data via RTE */
    retVal = Rte_Read_SensorData_EngineSpeed(&engineSpeedRaw);
    if (retVal == E_OK)
    {
        App_EngineData.engine_speed_rpm = (uint16)(engineSpeedRaw * 0.25f); /* Scale factor from DaVinci configuration */
    }
    
    retVal = Rte_Read_SensorData_ThrottlePosition(&throttlePositionRaw);
    if (retVal == E_OK)
    {
        App_EngineData.throttle_position = (uint8)(throttlePositionRaw / 10); /* Convert to percentage */
    }
    
    /* Execute engine control algorithm */
    App_CalculateEngineOutput();
    
    /* Write actuator commands via RTE */
    fuelInjectionPulse = App_EngineData.fuel_injection_pulse_ms;
    ignitionTiming = App_EngineData.ignition_timing_degrees;
    
    (void)Rte_Write_ActuatorCmd_FuelInjection(fuelInjectionPulse);
    (void)Rte_Write_ActuatorCmd_IgnitionTiming(ignitionTiming);
    
    /* Send engine data to communication module */
    (void)Rte_Write_EngineData_EngineSpeed(App_EngineData.engine_speed_rpm);
    (void)Rte_Write_EngineData_EngineLoad(App_EngineData.engine_load);
}

/**
 * @brief Calculate Engine Output based on current conditions
 * Implements Ford-specific engine control algorithms
 */
FUNC(void, RTE_APPL_CODE) App_CalculateEngineOutput(void)
{
    uint16 base_fuel_pulse;
    uint8 load_correction;
    uint8 temp_correction;
    
    /* Base fuel calculation using lookup table */
    base_fuel_pulse = App_LookupBaseFuel(App_EngineData.engine_speed_rpm, 
                                         App_EngineData.throttle_position);
    
    /* Apply load correction */
    load_correction = App_CalculateLoadCorrection(App_EngineData.engine_load);
    
    /* Apply temperature correction */
    temp_correction = App_CalculateTemperatureCorrection(App_EngineData.coolant_temperature);
    
    /* Calculate final fuel injection pulse */
    App_EngineData.fuel_injection_pulse_ms = (uint8)(
        (base_fuel_pulse * load_correction * temp_correction) / 10000
    );
    
    /* Calculate ignition timing */
    App_EngineData.ignition_timing_degrees = App_CalculateIgnitionTiming(
        App_EngineData.engine_speed_rpm,
        App_EngineData.engine_load,
        App_EngineData.coolant_temperature
    );
    
    /* Apply limits */
    if (App_EngineData.fuel_injection_pulse_ms > MAX_FUEL_PULSE_MS)
    {
        App_EngineData.fuel_injection_pulse_ms = MAX_FUEL_PULSE_MS;
    }
    
    if (App_EngineData.ignition_timing_degrees > MAX_IGNITION_ADVANCE)
    {
        App_EngineData.ignition_timing_degrees = MAX_IGNITION_ADVANCE;
    }
}

/**
 * @brief Vehicle Communication Module
 * Handles CAN communication via Com module
 */
FUNC(Std_ReturnType, RTE_APPL_CODE) App_VehicleComm_Init(void)
{
    /* Initialize communication parameters */
    App_CommData.message_counter = 0;
    App_CommData.last_received_time = 0;
    App_CommData.communication_error = FALSE;
    
    return E_OK;
}

/**
 * @brief Vehicle Communication Main Function
 * Processes incoming/outgoing CAN messages
 */
FUNC(void, RTE_APPL_CODE) App_VehicleComm_MainFunction(void)
{
    Std_ReturnType retVal;
    uint8 vehicleSpeedKmh;
    boolean brakepedalPressed;
    
    /* Read vehicle data from other ECUs */
    retVal = Rte_Read_VehicleData_VehicleSpeed(&vehicleSpeedKmh);
    if (retVal == E_OK)
    {
        App_CommData.vehicle_speed_kmh = vehicleSpeedKmh;
    }
    else
    {
        /* Handle communication timeout */
        App_HandleCommTimeout();
    }
    
    retVal = Rte_Read_VehicleData_BrakePedalStatus(&brakepedalPressed);
    if (retVal == E_OK)
    {
        App_CommData.brake_pedal_pressed = brakepedalPressed;
    }
    
    /* Send engine data to network */
    (void)Rte_Write_EngineDataOut_EngineSpeed(App_EngineData.engine_speed_rpm);
    (void)Rte_Write_EngineDataOut_EngineLoad(App_EngineData.engine_load);
    (void)Rte_Write_EngineDataOut_CoolantTemp(App_EngineData.coolant_temperature);
    
    /* Update message counter for alive monitoring */
    App_CommData.message_counter++;
    (void)Rte_Write_StatusData_MessageCounter(App_CommData.message_counter);
}

/**
 * @brief Diagnostic Module
 * Implements UDS services and fault management
 */
FUNC(Std_ReturnType, RTE_APPL_CODE) App_Diagnostics_Init(void)
{
    /* Initialize diagnostic data */
    App_DiagData.active_faults = 0;
    App_DiagData.pending_faults = 0;
    App_DiagData.diagnostic_session = DIAG_SESSION_DEFAULT;
    
    return E_OK;
}

/**
 * @brief Diagnostics Main Function
 * Monitors system health and manages fault codes
 */
FUNC(void, RTE_APPL_CODE) App_Diagnostics_MainFunction(void)
{
    /* Monitor engine sensors */
    App_MonitorEngineSpeed();
    App_MonitorThrottlePosition();
    App_MonitorCoolantTemperature();
    
    /* Monitor communication */
    App_MonitorCanCommunication();
    
    /* Execute diagnostic routines */
    if (App_DiagData.diagnostic_session == DIAG_SESSION_EXTENDED)
    {
        App_ExecuteDiagnosticRoutines();
    }
}

/**
 * @brief Monitor Engine Speed Sensor
 */
FUNC(void, RTE_APPL_CODE) App_MonitorEngineSpeed(void)
{
    if (App_EngineData.engine_speed_rpm > MAX_ENGINE_SPEED_RPM)
    {
        /* Report DTC for engine overspeed */
        (void)Dem_SetEventStatus(DEM_EVENT_ENGINE_OVERSPEED, DEM_EVENT_STATUS_FAILED);
    }
    else if (App_EngineData.engine_speed_rpm < MIN_ENGINE_SPEED_RPM && 
             App_EngineData.throttle_position > 0)
    {
        /* Report DTC for engine stall */
        (void)Dem_SetEventStatus(DEM_EVENT_ENGINE_STALL, DEM_EVENT_STATUS_FAILED);
    }
    else
    {
        /* Clear fault conditions */
        (void)Dem_SetEventStatus(DEM_EVENT_ENGINE_OVERSPEED, DEM_EVENT_STATUS_PASSED);
        (void)Dem_SetEventStatus(DEM_EVENT_ENGINE_STALL, DEM_EVENT_STATUS_PASSED);
    }
}

/**
 * @brief System Monitor Function
 * Monitors overall system health
 */
FUNC(void, RTE_APPL_CODE) App_SystemMonitor_MainFunction(void)
{
    static uint32 watchdog_counter = 0;
    
    /* Feed the watchdog */
    watchdog_counter++;
    if ((watchdog_counter % 50) == 0) /* Every 500ms */
    {
        (void)Rte_Call_WdgMService_SetMode(WDGM_MODE_ALIVE_OK);
    }
    
    /* Monitor system resources */
    App_MonitorStackUsage();
    App_MonitorCpuLoad();
}

/**
 * @brief Handle Communication Timeout
 */
FUNC(void, RTE_APPL_CODE) App_HandleCommTimeout(void)
{
    App_CommData.communication_error = TRUE;
    
    /* Set default values */
    App_CommData.vehicle_speed_kmh = 0;
    App_CommData.brake_pedal_pressed = FALSE;
    
    /* Report communication DTC */
    (void)Dem_SetEventStatus(DEM_EVENT_CAN_COMMUNICATION_LOST, DEM_EVENT_STATUS_FAILED);
}

/**
 * @brief RTE Runnable for Mode Management
 * Called when ComM mode changes
 */
FUNC(void, RTE_APPL_CODE) App_ComMMode_RequestedMode(Rte_ModeType_ComMMode mode)
{
    switch(mode)
    {
        case RTE_MODE_ComMMode_COMM_FULL_COMMUNICATION:
            /* Enable all communication */
            App_CommData.communication_enabled = TRUE;
            break;
            
        case RTE_MODE_ComMMode_COMM_NO_COMMUNICATION:
            /* Disable communication */
            App_CommData.communication_enabled = FALSE;
            break;
            
        default:
            /* Silent communication */
            App_CommData.communication_enabled = FALSE;
            break;
    }
}