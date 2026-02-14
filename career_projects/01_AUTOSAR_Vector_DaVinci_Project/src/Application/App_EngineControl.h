/**
 * @file App_EngineControl.h
 * @brief AUTOSAR Application Engine Control Header
 * @version 2.1
 * @date 2025
 */

#ifndef APP_ENGINECONTROL_H
#define APP_ENGINECONTROL_H

#include "Std_Types.h"
#include "Rte_Type.h"

/* Module identification */
#define APP_MODULE_ID                   (200U)
#define APP_INSTANCE_ID                 (0U)
#define APP_INIT_API_ID                 (0x01U)

/* Development error detection */
#define APP_DEV_ERROR_DETECT            STD_ON
#define APP_E_INIT_FAILED              (0x01U)
#define APP_E_UNINIT                   (0x02U)

/* Engine Control Constants */
#define MAX_ENGINE_SPEED_RPM           (8000U)
#define MIN_ENGINE_SPEED_RPM           (600U)
#define MAX_FUEL_PULSE_MS              (25U)
#define MAX_IGNITION_ADVANCE           (45U)
#define IDLE_SPEED_RPM                 (800U)

/* DEM Event IDs */
#define DEM_EVENT_APP_INIT_SUCCESS     (1U)
#define DEM_EVENT_APP_INIT_FAILURE     (2U)
#define DEM_EVENT_ENGINE_OVERSPEED     (3U)
#define DEM_EVENT_ENGINE_STALL         (4U)
#define DEM_EVENT_CAN_COMMUNICATION_LOST (5U)

/* Diagnostic Session Types */
typedef enum
{
    DIAG_SESSION_DEFAULT = 0x01,
    DIAG_SESSION_EXTENDED = 0x03,
    DIAG_SESSION_PROGRAMMING = 0x02
} App_DiagSessionType_t;

/* Engine Data Structure */
typedef struct
{
    uint16 engine_speed_rpm;
    uint8 throttle_position;
    uint8 engine_load;
    sint8 coolant_temperature;
    uint8 fuel_injection_pulse_ms;
    uint8 ignition_timing_degrees;
} App_EngineDataType;

/* Communication Data Structure */
typedef struct
{
    uint8 vehicle_speed_kmh;
    boolean brake_pedal_pressed;
    boolean communication_enabled;
    boolean communication_error;
    uint8 message_counter;
    uint32 last_received_time;
} App_CommDataType;

/* Diagnostic Data Structure */
typedef struct
{
    uint16 active_faults;
    uint16 pending_faults;
    App_DiagSessionType_t diagnostic_session;
} App_DiagDataType;

/* Calibration Data Structure */
typedef struct
{
    uint16 fuel_map[16][16];
    uint8 ignition_map[16][16];
    uint8 idle_speed_target;
    uint8 engine_protection_limits[10];
} App_CalibrationDataType;

/* Global Variables */
extern App_EngineDataType App_EngineData;
extern App_CommDataType App_CommData;
extern App_DiagDataType App_DiagData;
extern App_CalibrationDataType App_CalibrationData;

/* Function Prototypes - Application Management */
FUNC(void, RTE_APPL_CODE) App_Main(void);
FUNC(void, RTE_APPL_CODE) App_Init(void);

/* Function Prototypes - Engine Control */
FUNC(Std_ReturnType, RTE_APPL_CODE) App_EngineControl_Init(void);
FUNC(void, RTE_APPL_CODE) App_EngineControl_MainFunction(void);
FUNC(void, RTE_APPL_CODE) App_CalculateEngineOutput(void);

/* Function Prototypes - Vehicle Communication */
FUNC(Std_ReturnType, RTE_APPL_CODE) App_VehicleComm_Init(void);
FUNC(void, RTE_APPL_CODE) App_VehicleComm_MainFunction(void);
FUNC(void, RTE_APPL_CODE) App_HandleCommTimeout(void);

/* Function Prototypes - Diagnostics */
FUNC(Std_ReturnType, RTE_APPL_CODE) App_Diagnostics_Init(void);
FUNC(void, RTE_APPL_CODE) App_Diagnostics_MainFunction(void);
FUNC(void, RTE_APPL_CODE) App_MonitorEngineSpeed(void);
FUNC(void, RTE_APPL_CODE) App_MonitorThrottlePosition(void);
FUNC(void, RTE_APPL_CODE) App_MonitorCoolantTemperature(void);
FUNC(void, RTE_APPL_CODE) App_MonitorCanCommunication(void);
FUNC(void, RTE_APPL_CODE) App_ExecuteDiagnosticRoutines(void);

/* Function Prototypes - System Monitor */
FUNC(void, RTE_APPL_CODE) App_SystemMonitor_MainFunction(void);
FUNC(void, RTE_APPL_CODE) App_MonitorStackUsage(void);
FUNC(void, RTE_APPL_CODE) App_MonitorCpuLoad(void);

/* Function Prototypes - RTE Runnables */
FUNC(void, RTE_APPL_CODE) App_ComMMode_RequestedMode(Rte_ModeType_ComMMode mode);

/* Utility Functions */
FUNC(uint16, RTE_APPL_CODE) App_LookupBaseFuel(uint16 engine_speed, uint8 throttle_pos);
FUNC(uint8, RTE_APPL_CODE) App_CalculateLoadCorrection(uint8 engine_load);
FUNC(uint8, RTE_APPL_CODE) App_CalculateTemperatureCorrection(sint8 coolant_temp);
FUNC(uint8, RTE_APPL_CODE) App_CalculateIgnitionTiming(uint16 speed, uint8 load, sint8 temp);

#endif /* APP_ENGINECONTROL_H */