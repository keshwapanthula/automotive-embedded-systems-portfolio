/**
 * @file stubs.c
 * @brief Stub implementations for demo compilation
 * @version 1.0
 */

#include "Std_Types.h"

/* Forward declarations for RTE types */
typedef struct {
    uint32 Voltage_mV;
    sint32 Current_mA;
    uint8 StateOfCharge_pct;
    uint8 StateOfHealth_pct;
    sint16 Temperature_degC;
    boolean ChargingActive;
    boolean FaultPresent;
} BatteryStatusType;

typedef struct {
    uint32 MaxDischargePower_W;
    uint32 MaxChargePower_W;
    uint8 PowerLimitReason;
} PowerLimitsType;

typedef struct {
    boolean CoolingRequest;
    boolean HeatingRequest;
    sint16 TargetTemp_degC;
    uint8 Priority;
} ThermalMgmtRequestType;

/* Forward declarations for CAN types */
typedef struct {
    uint8 dummy;
} Can_ConfigType;

typedef struct {
    uint8 dummy;
} Can_ControllerConfigType;

typedef struct {
    uint8 swPduHandle;
    uint8 length;
    uint32 id;
    uint8* sdu;
} Can_PduType;

typedef uint8 Can_HwHandleType;

typedef enum {
    CAN_T_START,
    CAN_T_STOP,
    CAN_T_SLEEP,
    CAN_T_WAKEUP
} Can_StateTransitionType;

typedef enum {
    CAN_OK,
    CAN_NOT_OK,
    CAN_BUSY
} Can_ReturnType;

#define RTE_E_OK E_OK

// Development Error Tracer stub
Std_ReturnType Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
    (void)ModuleId; (void)InstanceId; (void)ApiId; (void)ErrorId;
    return E_OK;
}

// RTE function stubs
Std_ReturnType Rte_Read_BatteryManagement_BatteryStatus_BatteryStatusData(BatteryStatusType* data)
{
    if (data != NULL_PTR) {
        data->Voltage_mV = 350000;
        data->Current_mA = 0;
        data->StateOfCharge_pct = 50;
        data->StateOfHealth_pct = 100;
        data->Temperature_degC = 25;
        data->ChargingActive = FALSE;
        data->FaultPresent = FALSE;
    }
    return RTE_E_OK;
}

Std_ReturnType Rte_Read_BatteryManagement_PowerLimits_PowerLimitsData(PowerLimitsType* data)
{
    if (data != NULL_PTR) {
        data->MaxDischargePower_W = 100000;
        data->MaxChargePower_W = 50000;
        data->PowerLimitReason = 0;
    }
    return RTE_E_OK;
}

Std_ReturnType Rte_Read_BatteryManagement_ThermalRequest_ThermalMgmtData(ThermalMgmtRequestType* data)
{
    if (data != NULL_PTR) {
        data->CoolingRequest = FALSE;
        data->HeatingRequest = FALSE;
        data->TargetTemp_degC = 25;
        data->Priority = 100;
    }
    return RTE_E_OK;
}

Std_ReturnType Rte_Write_BatteryManagement_BatteryStatus_BatteryStatusData(const BatteryStatusType* data)
{
    (void)data;
    return RTE_E_OK;
}

Std_ReturnType Rte_Write_BatteryManagement_PowerLimits_PowerLimitsData(const PowerLimitsType* data)
{
    (void)data;
    return RTE_E_OK;
}

// CAN driver stubs
const Can_ConfigType Can_Config = {0};

void Can_Init(const Can_ConfigType* Config) { (void)Config; }
void Can_InitController(uint8 Controller, const Can_ControllerConfigType* Config) { (void)Controller; (void)Config; }
Can_ReturnType Can_SetControllerMode(uint8 Controller, Can_StateTransitionType Transition) { (void)Controller; (void)Transition; return CAN_OK; }
Can_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType* PduInfo) { (void)Hth; (void)PduInfo; return CAN_OK; }
void Can_MainFunction_Write(void) {}
void Can_MainFunction_Read(void) {}
void Can_MainFunction_BusOff(void) {}
void Can_MainFunction_Error(void) {}
void Can_MainFunction_Mode(void) {}