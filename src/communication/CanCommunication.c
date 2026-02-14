/**
 * @file CanCommunication.c
 * @brief CAN Communication Manager for EV Systems
 * @details Handles CAN bus communication for powertrain and body networks
 * @version 1.0
 * @author Senior Embedded Software Engineer
 * @date 2026
 * 
 * @note Implements J1939 and custom EV protocols
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "CanCommunication.h"
#include "can.h"
#include "Rte_BatteryManagement.h"
#include <string.h>

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* CAN Message IDs for EV System */
#define CAN_MSG_BATTERY_STATUS_1        0x101U  /* Battery voltage, current, SOC */
#define CAN_MSG_BATTERY_STATUS_2        0x102U  /* Battery temperature, SOH */
#define CAN_MSG_MOTOR_CONTROL_CMD       0x110U  /* Motor torque/speed commands */
#define CAN_MSG_MOTOR_STATUS            0x111U  /* Motor feedback status */
#define CAN_MSG_INVERTER_STATUS         0x120U  /* Inverter status and diagnostics */
#define CAN_MSG_VEHICLE_STATE           0x130U  /* Vehicle speed, gear, mode */
#define CAN_MSG_CHARGING_STATUS         0x140U  /* Charging status and parameters */
#define CAN_MSG_THERMAL_STATUS          0x150U  /* Thermal management status */

/* CAN DLC definitions */
#define CAN_DLC_8_BYTES                 8U

/* Message transmission periods (in ms) */
#define CAN_TX_PERIOD_BATTERY_STATUS    100U
#define CAN_TX_PERIOD_MOTOR_CONTROL     50U
#define CAN_TX_PERIOD_VEHICLE_STATE     250U

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef enum
{
    CAN_TX_PENDING = 0U,
    CAN_TX_SUCCESS = 1U,
    CAN_TX_FAILED = 2U
} CanTxStatusType;

typedef struct
{
    uint32 MessageId;
    uint8 Data[CAN_DLC_8_BYTES];
    uint8 Dlc;
    uint32 LastTransmitTime;
    uint32 TransmitPeriod;
    CanTxStatusType TxStatus;
} CanTxMessageType;

typedef struct
{
    uint32 MessageId;
    uint8 Data[CAN_DLC_8_BYTES];
    uint8 Dlc;
    uint32 LastReceiveTime;
    uint32 TimeoutThreshold;
    boolean DataValid;
} CanRxMessageType;

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
/* CAN transmit message buffers */
static CanTxMessageType CanTxMessages[] = {
    {CAN_MSG_BATTERY_STATUS_1, {0}, CAN_DLC_8_BYTES, 0U, CAN_TX_PERIOD_BATTERY_STATUS, CAN_TX_PENDING},
    {CAN_MSG_BATTERY_STATUS_2, {0}, CAN_DLC_8_BYTES, 0U, CAN_TX_PERIOD_BATTERY_STATUS, CAN_TX_PENDING},
    {CAN_MSG_MOTOR_CONTROL_CMD, {0}, CAN_DLC_8_BYTES, 0U, CAN_TX_PERIOD_MOTOR_CONTROL, CAN_TX_PENDING},
    {CAN_MSG_VEHICLE_STATE, {0}, CAN_DLC_8_BYTES, 0U, CAN_TX_PERIOD_VEHICLE_STATE, CAN_TX_PENDING}
};

/* CAN receive message buffers */
static CanRxMessageType CanRxMessages[] = {
    {CAN_MSG_MOTOR_STATUS, {0}, 0U, 0U, 200U, FALSE},
    {CAN_MSG_INVERTER_STATUS, {0}, 0U, 0U, 500U, FALSE},
    {CAN_MSG_CHARGING_STATUS, {0}, 0U, 0U, 1000U, FALSE},
    {CAN_MSG_THERMAL_STATUS, {0}, 0U, 0U, 500U, FALSE}
};

static uint32 SystemTime_ms = 0U;
static boolean CanCommunicationInitialized = FALSE;

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static void CanCom_PackBatteryStatus1(uint8* Data);
static void CanCom_PackBatteryStatus2(uint8* Data);
static void CanCom_PackMotorControl(uint8* Data);
static void CanCom_PackVehicleState(uint8* Data);
static void CanCom_UnpackMotorStatus(const uint8* Data);
static void CanCom_UnpackInverterStatus(const uint8* Data);
static void CanCom_UnpackChargingStatus(const uint8* Data);
static void CanCom_UnpackThermalStatus(const uint8* Data);
static void CanCom_ProcessTxMessage(CanTxMessageType* Message);
static void CanCom_ProcessRxMessage(CanRxMessageType* Message, const uint8* Data, uint8 Dlc);
static uint16 CanCom_SwapBytes16(uint16 Value);
static uint32 CanCom_SwapBytes32(uint32 Value);

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Pack battery status message 1 (voltage, current, SOC)
 */
static void CanCom_PackBatteryStatus1(uint8* Data)
{
    BatteryStatusType BatteryStatus;
    
    /* Read battery status from RTE */
    if (Rte_Read_BatteryManagement_BatteryStatus_BatteryStatusData(&BatteryStatus) == E_OK)
    {
        /* Pack data in little-endian format */
        Data[0] = (uint8)(BatteryStatus.Voltage_mV & 0xFFU);
        Data[1] = (uint8)((BatteryStatus.Voltage_mV >> 8U) & 0xFFU);
        
        Data[2] = (uint8)(BatteryStatus.Current_mA & 0xFFU);
        Data[3] = (uint8)((BatteryStatus.Current_mA >> 8U) & 0xFFU);
        
        Data[4] = BatteryStatus.StateOfCharge_pct;
        Data[5] = BatteryStatus.StateOfHealth_pct;
        
        Data[6] = (BatteryStatus.ChargingActive ? 0x01U : 0x00U) |
                  (BatteryStatus.FaultPresent ? 0x02U : 0x00U);
        
        Data[7] = 0x00U;  /* Reserved */
    }
}

/**
 * @brief Pack battery status message 2 (temperature, additional info)
 */
static void CanCom_PackBatteryStatus2(uint8* Data)
{
    BatteryStatusType BatteryStatus;
    PowerLimitsType PowerLimits;
    
    /* Read battery status and power limits from RTE */
    if ((Rte_Read_BatteryManagement_BatteryStatus_BatteryStatusData(&BatteryStatus) == E_OK) &&
        (Rte_Read_BatteryManagement_PowerLimits_PowerLimitsData(&PowerLimits) == E_OK))
    {
        /* Pack temperature (offset by 40 for signed representation) */
        Data[0] = (uint8)(BatteryStatus.Temperature_degC + 40);
        
        /* Pack power limits (scaled to fit in 2 bytes each) */
        uint16 MaxDischargePower_kW = PowerLimits.MaxDischargePower_W / 1000U;
        uint16 MaxChargePower_kW = PowerLimits.MaxChargePower_W / 1000U;
        
        Data[1] = (uint8)(MaxDischargePower_kW & 0xFFU);
        Data[2] = (uint8)((MaxDischargePower_kW >> 8U) & 0xFFU);
        
        Data[3] = (uint8)(MaxChargePower_kW & 0xFFU);
        Data[4] = (uint8)((MaxChargePower_kW >> 8U) & 0xFFU);
        
        Data[5] = PowerLimits.PowerLimitReason;
        Data[6] = 0x00U;  /* Reserved */
        Data[7] = 0x00U;  /* Reserved */
    }
}

/**
 * @brief Pack motor control message
 */
static void CanCom_PackMotorControl(uint8* Data)
{
    /* Simplified motor control message */
    /* In real implementation, this would read from motor control SW-C */
    
    sint16 TorqueRequest_Nm = 0;      /* Motor torque request */
    uint16 SpeedRequest_rpm = 0;      /* Motor speed request */
    uint8 MotorMode = 0;              /* Motor operating mode */
    
    Data[0] = (uint8)(TorqueRequest_Nm & 0xFFU);
    Data[1] = (uint8)((TorqueRequest_Nm >> 8U) & 0xFFU);
    
    Data[2] = (uint8)(SpeedRequest_rpm & 0xFFU);
    Data[3] = (uint8)((SpeedRequest_rpm >> 8U) & 0xFFU);
    
    Data[4] = MotorMode;
    Data[5] = 0x00U;  /* Reserved */
    Data[6] = 0x00U;  /* Reserved */
    Data[7] = 0x00U;  /* Reserved */
}

/**
 * @brief Pack vehicle state message
 */
static void CanCom_PackVehicleState(uint8* Data)
{
    /* Simplified vehicle state message */
    uint16 VehicleSpeed_kph = 0;
    uint8 GearPosition = 0;
    uint8 VehicleMode = 0;
    
    Data[0] = (uint8)(VehicleSpeed_kph & 0xFFU);
    Data[1] = (uint8)((VehicleSpeed_kph >> 8U) & 0xFFU);
    
    Data[2] = GearPosition;
    Data[3] = VehicleMode;
    Data[4] = 0x00U;  /* Reserved */
    Data[5] = 0x00U;  /* Reserved */
    Data[6] = 0x00U;  /* Reserved */
    Data[7] = 0x00U;  /* Reserved */
}

/**
 * @brief Unpack motor status message
 */
static void CanCom_UnpackMotorStatus(const uint8* Data)
{
    sint16 ActualTorque_Nm;
    uint16 ActualSpeed_rpm;
    uint8 MotorStatus;
    uint8 MotorFaults;
    
    /* Unpack motor status data */
    ActualTorque_Nm = (sint16)((Data[1] << 8U) | Data[0]);
    ActualSpeed_rpm = (uint16)((Data[3] << 8U) | Data[2]);
    MotorStatus = Data[4];
    MotorFaults = Data[5];
    
    /* Process motor status information */
    /* In real implementation, this would update motor status SW-C */
}

/**
 * @brief Unpack inverter status message
 */
static void CanCom_UnpackInverterStatus(const uint8* Data)
{
    uint16 InverterVoltage_V;
    sint16 InverterCurrent_A;
    sint8 InverterTemp_degC;
    uint8 InverterStatus;
    
    /* Unpack inverter status data */
    InverterVoltage_V = (uint16)((Data[1] << 8U) | Data[0]);
    InverterCurrent_A = (sint16)((Data[3] << 8U) | Data[2]);
    InverterTemp_degC = (sint8)(Data[4] - 40);  /* Remove temperature offset */
    InverterStatus = Data[5];
    
    /* Process inverter status information */
}

/**
 * @brief Unpack charging status message
 */
static void CanCom_UnpackChargingStatus(const uint8* Data)
{
    uint16 ChargerVoltage_V;
    uint16 ChargerCurrent_A;
    uint8 ChargerStatus;
    uint8 ChargerFaults;
    
    /* Unpack charging status data */
    ChargerVoltage_V = (uint16)((Data[1] << 8U) | Data[0]);
    ChargerCurrent_A = (uint16)((Data[3] << 8U) | Data[2]);
    ChargerStatus = Data[4];
    ChargerFaults = Data[5];
    
    /* Process charging status information */
}

/**
 * @brief Unpack thermal status message
 */
static void CanCom_UnpackThermalStatus(const uint8* Data)
{
    sint8 CoolantTemp_degC;
    uint8 FanSpeed_pct;
    uint8 PumpSpeed_pct;
    uint8 ThermalStatus;
    
    /* Unpack thermal status data */
    CoolantTemp_degC = (sint8)(Data[0] - 40);  /* Remove temperature offset */
    FanSpeed_pct = Data[1];
    PumpSpeed_pct = Data[2];
    ThermalStatus = Data[3];
    
    /* Process thermal status information */
}

/**
 * @brief Process transmit message
 */
static void CanCom_ProcessTxMessage(CanTxMessageType* Message)
{
    Can_PduType CanPdu;
    Can_ReturnType CanResult;
    
    /* Check if message is due for transmission */
    if ((SystemTime_ms - Message->LastTransmitTime) >= Message->TransmitPeriod)
    {
        /* Pack message data based on message ID */
        switch (Message->MessageId)
        {
            case CAN_MSG_BATTERY_STATUS_1:
                CanCom_PackBatteryStatus1(Message->Data);
                break;
                
            case CAN_MSG_BATTERY_STATUS_2:
                CanCom_PackBatteryStatus2(Message->Data);
                break;
                
            case CAN_MSG_MOTOR_CONTROL_CMD:
                CanCom_PackMotorControl(Message->Data);
                break;
                
            case CAN_MSG_VEHICLE_STATE:
                CanCom_PackVehicleState(Message->Data);
                break;
                
            default:
                /* Unknown message ID */
                return;
        }
        
        /* Prepare CAN PDU */
        CanPdu.CanId = (Can_IdType)Message->MessageId;
        CanPdu.CanDlc = Message->Dlc;
        memcpy(CanPdu.CanSdu, Message->Data, Message->Dlc);
        
        /* Transmit CAN message */
        CanResult = Can_Write(0U, &CanPdu);  /* Using HTH 0 */
        
        if (CanResult == CAN_OK)
        {
            Message->TxStatus = CAN_TX_SUCCESS;
            Message->LastTransmitTime = SystemTime_ms;
        }
        else
        {
            Message->TxStatus = CAN_TX_FAILED;
        }
    }
}

/**
 * @brief Process received message
 */
static void CanCom_ProcessRxMessage(CanRxMessageType* Message, const uint8* Data, uint8 Dlc)
{
    /* Update message data */
    memcpy(Message->Data, Data, Dlc);
    Message->Dlc = Dlc;
    Message->LastReceiveTime = SystemTime_ms;
    Message->DataValid = TRUE;
    
    /* Unpack message data based on message ID */
    switch (Message->MessageId)
    {
        case CAN_MSG_MOTOR_STATUS:
            CanCom_UnpackMotorStatus(Data);
            break;
            
        case CAN_MSG_INVERTER_STATUS:
            CanCom_UnpackInverterStatus(Data);
            break;
            
        case CAN_MSG_CHARGING_STATUS:
            CanCom_UnpackChargingStatus(Data);
            break;
            
        case CAN_MSG_THERMAL_STATUS:
            CanCom_UnpackThermalStatus(Data);
            break;
            
        default:
            /* Unknown message ID */
            break;
    }
}

/**
 * @brief Byte swap utility for 16-bit values
 */
static uint16 CanCom_SwapBytes16(uint16 Value)
{
    return (uint16)(((Value & 0x00FFU) << 8U) | ((Value & 0xFF00U) >> 8U));
}

/**
 * @brief Byte swap utility for 32-bit values
 */
static uint32 CanCom_SwapBytes32(uint32 Value)
{
    return ((Value & 0x000000FFUL) << 24U) |
           ((Value & 0x0000FF00UL) << 8U) |
           ((Value & 0x00FF0000UL) >> 8U) |
           ((Value & 0xFF000000UL) >> 24U);
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Initialize CAN communication
 */
void CanCom_Init(void)
{
    uint8 TxIndex, RxIndex;
    
    /* Initialize CAN driver */
    Can_Init(&Can_Config);
    
    /* Initialize controller */
    Can_InitController(0U, &Can_Config.CanController[0]);
    
    /* Set controller to started mode */
    (void)Can_SetControllerMode(0U, CAN_T_START);
    
    /* Initialize transmit message timestamps */
    for (TxIndex = 0U; TxIndex < (sizeof(CanTxMessages) / sizeof(CanTxMessages[0])); TxIndex++)
    {
        CanTxMessages[TxIndex].LastTransmitTime = 0U;
        CanTxMessages[TxIndex].TxStatus = CAN_TX_PENDING;
    }
    
    /* Initialize receive message data */
    for (RxIndex = 0U; RxIndex < (sizeof(CanRxMessages) / sizeof(CanRxMessages[0])); RxIndex++)
    {
        CanRxMessages[RxIndex].LastReceiveTime = 0U;
        CanRxMessages[RxIndex].DataValid = FALSE;
        memset(CanRxMessages[RxIndex].Data, 0, CAN_DLC_8_BYTES);
    }
    
    CanCommunicationInitialized = TRUE;
}

/**
 * @brief Main communication task (called periodically)
 */
void CanCom_MainFunction(void)
{
    uint8 TxIndex, RxIndex;
    
    if (!CanCommunicationInitialized)
    {
        return;
    }
    
    /* Increment system time (assuming 10ms call period) */
    SystemTime_ms += 10U;
    
    /* Process transmit messages */
    for (TxIndex = 0U; TxIndex < (sizeof(CanTxMessages) / sizeof(CanTxMessages[0])); TxIndex++)
    {
        CanCom_ProcessTxMessage(&CanTxMessages[TxIndex]);
    }
    
    /* Check for message timeouts */
    for (RxIndex = 0U; RxIndex < (sizeof(CanRxMessages) / sizeof(CanRxMessages[0])); RxIndex++)
    {
        if (CanRxMessages[RxIndex].DataValid)
        {
            if ((SystemTime_ms - CanRxMessages[RxIndex].LastReceiveTime) > 
                CanRxMessages[RxIndex].TimeoutThreshold)
            {
                /* Message timeout - mark as invalid */
                CanRxMessages[RxIndex].DataValid = FALSE;
            }
        }
    }
    
    /* Call CAN driver main functions */
    Can_MainFunction_Write();
    Can_MainFunction_Read();
    Can_MainFunction_BusOff();
    Can_MainFunction_Error();
    Can_MainFunction_Mode();
}

/**
 * @brief CAN receive indication callback
 */
void CanIf_RxIndication(Can_HwHandleType Hrh, Can_IdType CanId, uint8 CanDlc, const uint8* CanSduPtr)
{
    uint8 RxIndex;
    
    /* Find matching receive message */
    for (RxIndex = 0U; RxIndex < (sizeof(CanRxMessages) / sizeof(CanRxMessages[0])); RxIndex++)
    {
        if (CanRxMessages[RxIndex].MessageId == (uint32)CanId)
        {
            /* Process received message */
            CanCom_ProcessRxMessage(&CanRxMessages[RxIndex], CanSduPtr, CanDlc);
            break;
        }
    }
}

/**
 * @brief CAN transmit confirmation callback
 */
void CanIf_TxConfirmation(PduIdType CanTxPduId)
{
    /* Handle transmit confirmation */
    /* Update transmit status if needed */
}