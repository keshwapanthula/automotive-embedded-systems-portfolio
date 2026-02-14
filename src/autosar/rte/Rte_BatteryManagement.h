/**
 * @file Rte_BatteryManagement.h
 * @brief AUTOSAR RTE Interface for Battery Management Software Component
 * @details Generated RTE interfaces for EV Battery Management System
 * @version 1.0
 * @author AUTOSAR RTE Generator
 * @date 2026
 * 
 * @note This demonstrates RTE sender-receiver and client-server interfaces
 */

#ifndef RTE_BATTERYMANAGEMENT_H
#define RTE_BATTERYMANAGEMENT_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Rte_Type.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

/* RTE Instance Identifier */
#define RTE_INST_BatteryManagement  0U

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS  
==================================================================================================*/

/* Battery Status Structure */
typedef struct
{
    uint16 Voltage_mV;          /* Battery voltage in millivolts */
    sint16 Current_mA;          /* Battery current in milliamps (+ = charging, - = discharging) */
    uint8  StateOfCharge_pct;   /* State of charge percentage (0-100%) */
    uint8  StateOfHealth_pct;   /* State of health percentage (0-100%) */
    sint8  Temperature_degC;    /* Battery temperature in Celsius */
    boolean ChargingActive;     /* Charging status */
    boolean FaultPresent;       /* Fault indication */
} BatteryStatusType;

/* Thermal Management Request */
typedef struct
{
    boolean CoolingRequest;     /* Request cooling activation */
    boolean HeatingRequest;     /* Request heating activation */
    uint8   TargetTemp_degC;   /* Target temperature */
    uint8   Priority;          /* Request priority (0-255) */
} ThermalMgmtRequestType;

/* Power Limit Structure */
typedef struct
{
    uint16 MaxDischargePower_W;  /* Maximum discharge power in watts */
    uint16 MaxChargePower_W;     /* Maximum charge power in watts */
    uint8  PowerLimitReason;     /* Reason for power limitation */
} PowerLimitsType;

/*==================================================================================================
*                                   RTE API PROTOTYPES  
==================================================================================================*/

/* Sender-Receiver Interface: Battery Status */
/**
 * @brief Writes battery status data to RTE
 * @param[in] data Battery status information
 * @return Std_ReturnType RTE_E_OK if successful
 */
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Write_BatteryManagement_BatteryStatus_BatteryStatusData
(
    P2CONST(BatteryStatusType, AUTOMATIC, RTE_APPL_CONST) data
);

/**
 * @brief Writes power limits to RTE
 * @param[in] data Power limits information
 * @return Std_ReturnType RTE_E_OK if successful  
 */
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Write_BatteryManagement_PowerLimits_PowerLimitsData
(
    P2CONST(PowerLimitsType, AUTOMATIC, RTE_APPL_CONST) data
);

/**
 * @brief Reads thermal management requests from RTE
 * @param[out] data Thermal management request data
 * @return Std_ReturnType RTE_E_OK if successful, RTE_E_NO_DATA if no data available
 */
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Read_BatteryManagement_ThermalRequest_ThermalMgmtData
(
    P2VAR(ThermalMgmtRequestType, AUTOMATIC, RTE_APPL_DATA) data
);

/* Client-Server Interface: Battery Diagnostic Services */
/**
 * @brief Calls battery diagnostic service
 * @param[in] DiagnosticId Diagnostic test identifier
 * @param[out] Result Diagnostic test result
 * @return Std_ReturnType RTE_E_OK if successful
 */
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_BatteryManagement_DiagnosticService_RunDiagnostic
(
    IN uint8 DiagnosticId,
    OUT uint8* Result
);

/**
 * @brief Calls battery calibration service
 * @param[in] CalibrationMode Calibration mode
 * @return Std_ReturnType RTE_E_OK if successful
 */
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_BatteryManagement_CalibrationService_CalibrateSOC
(
    IN uint8 CalibrationMode
);

/* Mode Switch Interface */
/**
 * @brief Switches battery operating mode
 * @param[in] Mode New battery operating mode
 * @return Std_ReturnType RTE_E_OK if successful
 */
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BatteryManagement_BatteryMode_BatteryModeGroup
(
    IN uint8 Mode
);

/* Trigger Interface (for periodic runnables) */
/**
 * @brief Triggers periodic battery monitoring runnable
 * @return Std_ReturnType RTE_E_OK if successful
 */
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Trigger_BatteryManagement_BatteryMonitoring_PeriodicTask
(
    void
);

/*==================================================================================================
*                             RTE SHORTHAND MACROS
==================================================================================================*/

/* Shorthand macros for easier component implementation */
#define Rte_Write_BatteryStatus_BatteryStatusData(data) \
    Rte_Write_BatteryManagement_BatteryStatus_BatteryStatusData(data)

#define Rte_Write_PowerLimits_PowerLimitsData(data) \
    Rte_Write_BatteryManagement_PowerLimits_PowerLimitsData(data)  

#define Rte_Read_ThermalRequest_ThermalMgmtData(data) \
    Rte_Read_BatteryManagement_ThermalRequest_ThermalMgmtData(data)

#define Rte_Call_DiagnosticService_RunDiagnostic(DiagnosticId, Result) \
    Rte_Call_BatteryManagement_DiagnosticService_RunDiagnostic(DiagnosticId, Result)

#define Rte_Call_CalibrationService_CalibrateSOC(CalibrationMode) \
    Rte_Call_BatteryManagement_CalibrationService_CalibrateSOC(CalibrationMode)

#define Rte_Switch_BatteryMode_BatteryModeGroup(Mode) \
    Rte_Switch_BatteryManagement_BatteryMode_BatteryModeGroup(Mode)

/*==================================================================================================
*                                RTE EVENT DEFINITIONS
==================================================================================================*/

/* RTE Events for Battery Management Component */
#define RTE_EV_CYCLIC_BatteryMonitoring_10ms        0x01U
#define RTE_EV_CYCLIC_BatteryBalancing_100ms        0x02U  
#define RTE_EV_DATA_RECEIVED_ThermalRequest         0x04U
#define RTE_EV_MODE_SWITCH_BatteryMode              0x08U

/*==================================================================================================
*                                RUNNABLE PROTOTYPES
==================================================================================================*/

/* Battery Management Runnable Entities */
extern FUNC(void, RTE_APPL_CODE) BatteryManagement_Init(void);
extern FUNC(void, RTE_APPL_CODE) BatteryManagement_MonitoringTask(void);
extern FUNC(void, RTE_APPL_CODE) BatteryManagement_BalancingTask(void);
extern FUNC(void, RTE_APPL_CODE) BatteryManagement_ThermalRequestHandler(void);
extern FUNC(void, RTE_APPL_CODE) BatteryManagement_ModeChangeHandler(void);
extern FUNC(void, RTE_APPL_CODE) BatteryManagement_DiagnosticHandler(void);

#define RTE_STOP_SEC_CODE  
#include "Rte_MemMap.h"

#endif /* RTE_BATTERYMANAGEMENT_H */