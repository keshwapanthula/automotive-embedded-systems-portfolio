/**
 * @file Com.c
 * @brief AUTOSAR COM Module Implementation
 * @details Production-grade signal routing and I-PDU management
 */

#include "Com.h"
#include "../../Det.h"
#include "../canif/CanIf.h"
#include <string.h>

/******************************************************************************
 * Module State
 ******************************************************************************/

typedef enum {
    COM_UNINIT = 0,
    COM_INIT
} Com_StatusType;

static Com_StatusType Com_Status = COM_UNINIT;
static Com_SignalBuffer Com_SignalBuffers[COM_MAX_SIGNALS];
static Com_IPduBuffer Com_IPduBuffers[COM_MAX_IPDUS];

/******************************************************************************
 * Signal Configuration Table
 ******************************************************************************/

static const Com_SignalConfigType Com_SignalConfig[COM_MAX_SIGNALS] = {
    /* TX Signals - Battery Status PDU */
    {COM_SIG_BATTERY_VOLTAGE, COM_UINT16, 0, 16, COM_IPDU_BATTERY_STATUS, COM_TRIGGERED, NULL, 0.01f, 0.0f},
    {COM_SIG_BATTERY_CURRENT, COM_SINT16, 16, 16, COM_IPDU_BATTERY_STATUS, COM_TRIGGERED, NULL, 0.1f, 0.0f},
    {COM_SIG_BATTERY_SOC, COM_UINT8, 32, 8, COM_IPDU_BATTERY_STATUS, COM_TRIGGERED, NULL, 0.5f, 0.0f},
    {COM_SIG_BATTERY_TEMP, COM_SINT8, 40, 8, COM_IPDU_BATTERY_STATUS, COM_TRIGGERED, NULL, 1.0f, -40.0f},
    
    /* TX Signals - Motor Status PDU */
    {COM_SIG_MOTOR_SPEED, COM_UINT16, 0, 16, COM_IPDU_MOTOR_STATUS, COM_TRIGGERED, NULL, 1.0f, 0.0f},
    {COM_SIG_MOTOR_TORQUE, COM_SINT16, 16, 16, COM_IPDU_MOTOR_STATUS, COM_TRIGGERED, NULL, 0.1f, 0.0f},
    {COM_SIG_INVERTER_TEMP, COM_SINT8, 32, 8, COM_IPDU_MOTOR_STATUS, COM_TRIGGERED, NULL, 1.0f, -40.0f},
    
    /* TX Signals - Powertrain Status PDU */
    {COM_SIG_VEHICLE_SPEED, COM_UINT16, 0, 16, COM_IPDU_POWERTRAIN_STATUS, COM_TRIGGERED, NULL, 0.01f, 0.0f},
    {COM_SIG_POWER_CONSUMPTION, COM_UINT16, 16, 16, COM_IPDU_POWERTRAIN_STATUS, COM_TRIGGERED, NULL, 0.1f, 0.0f},
    {COM_SIG_REGEN_POWER, COM_UINT16, 32, 16, COM_IPDU_POWERTRAIN_STATUS, COM_TRIGGERED, NULL, 0.1f, 0.0f},
    
    /* RX Signals - Driver Input PDU */
    {COM_SIG_TORQUE_REQUEST, COM_SINT16, 0, 16, COM_IPDU_DRIVER_INPUT, COM_TRIGGERED, NULL, 0.1f, 0.0f},
    {COM_SIG_BRAKE_PEDAL, COM_UINT8, 16, 8, COM_IPDU_DRIVER_INPUT, COM_TRIGGERED, NULL, 0.5f, 0.0f},
    {COM_SIG_ACCEL_PEDAL, COM_UINT8, 24, 8, COM_IPDU_DRIVER_INPUT, COM_TRIGGERED, NULL, 0.5f, 0.0f},
    
    /* RX Signals - Vehicle Command PDU */
    {COM_SIG_GEAR_POSITION, COM_UINT8, 0, 8, COM_IPDU_VEHICLE_COMMAND, COM_TRIGGERED, NULL, 1.0f, 0.0f},
    {COM_SIG_VEHICLE_MODE, COM_UINT8, 8, 8, COM_IPDU_VEHICLE_COMMAND, COM_TRIGGERED, NULL, 1.0f, 0.0f}
};

static const Com_SignalIdType BatteryStatusSigs[] = {0, 1, 2, 3};
static const Com_SignalIdType MotorStatusSigs[] = {4, 5, 6};
static const Com_SignalIdType PowertrainStatusSigs[] = {7, 8, 9};
static const Com_SignalIdType DriverInputSigs[] = {10, 11, 12};
static const Com_SignalIdType VehicleCommandSigs[] = {13, 14};

static const Com_IPduConfigType Com_IPduConfig[COM_MAX_IPDUS] = {
    {COM_IPDU_BATTERY_STATUS, COM_TX_IPDU, 8, 100, 4, BatteryStatusSigs},
    {COM_IPDU_MOTOR_STATUS, COM_TX_IPDU, 8, 50, 3, MotorStatusSigs},
    {COM_IPDU_POWERTRAIN_STATUS, COM_TX_IPDU, 8, 100, 3, PowertrainStatusSigs},
    {COM_IPDU_VEHICLE_COMMAND, COM_RX_IPDU, 8, 0, 2, VehicleCommandSigs},
    {COM_IPDU_DRIVER_INPUT, COM_RX_IPDU, 8, 0, 3, DriverInputSigs}
};

/******************************************************************************
 * Helper Functions
 ******************************************************************************/

static uint32 Com_GetTimestamp(void) {
    /* In production: Get system time from OS or timer */
    static uint32 timestamp = 0;
    return timestamp++;
}

static void Com_ClearBuffer(uint8* buffer, uint8 length) {
    memset(buffer, 0, length);
}

/******************************************************************************
 * Public Functions
 ******************************************************************************/

void Com_Init(const void* ConfigPtr) {
    uint8 i;
    
    /* Initialize signal buffers */
    for (i = 0; i < COM_MAX_SIGNALS; i++) {
        Com_SignalBuffers[i].IsUpdated = FALSE;
        Com_SignalBuffers[i].Timestamp = 0;
        Com_ClearBuffer(Com_SignalBuffers[i].Data, sizeof(Com_SignalBuffers[i].Data));
        Com_SignalBuffers[i].Stats.TxCount = 0;
        Com_SignalBuffers[i].Stats.RxCount = 0;
        Com_SignalBuffers[i].Stats.ErrorCount = 0;
        Com_SignalBuffers[i].Stats.TimeoutCount = 0;
    }
    
    /* Initialize I-PDU buffers */
    for (i = 0; i < COM_MAX_IPDUS; i++) {
        Com_IPduBuffers[i].IsPending = FALSE;
        Com_IPduBuffers[i].LastTxTime = 0;
        Com_ClearBuffer(Com_IPduBuffers[i].Data, sizeof(Com_IPduBuffers[i].Data));
        Com_IPduBuffers[i].Stats.TxCount = 0;
        Com_IPduBuffers[i].Stats.RxCount = 0;
        Com_IPduBuffers[i].Stats.ErrorCount = 0;
    }
    
    Com_Status = COM_INIT;
}

void Com_DeInit(void) {
    if (Com_Status == COM_UNINIT) {
        Det_ReportError(COM_MODULE_ID, 0, COM_DEINIT_SID, COM_E_UNINIT);
        return;
    }
    
    Com_Status = COM_UNINIT;
}

Std_ReturnType Com_SendSignal(Com_SignalIdType SignalId, const void* SignalDataPtr) {
    uint8 i;
    Com_PduIdType pduId;
    
    /* Validation */
    if (Com_Status == COM_UNINIT) {
        Det_ReportError(COM_MODULE_ID, 0, COM_SEND_SIGNAL_SID, COM_E_UNINIT);
        return E_NOT_OK;
    }
    
    if (SignalId >= COM_MAX_SIGNALS) {
        Det_ReportError(COM_MODULE_ID, 0, COM_SEND_SIGNAL_SID, COM_E_PARAM);
        return E_NOT_OK;
    }
    
    if (SignalDataPtr == NULL) {
        Det_ReportError(COM_MODULE_ID, 0, COM_SEND_SIGNAL_SID, COM_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    
    /* Copy signal data to buffer */
    memcpy(Com_SignalBuffers[SignalId].Data, SignalDataPtr, 8);
    Com_SignalBuffers[SignalId].IsUpdated = TRUE;
    Com_SignalBuffers[SignalId].Timestamp = Com_GetTimestamp();
    Com_SignalBuffers[SignalId].Stats.TxCount++;
    
    /* Mark I-PDU as pending */
    pduId = Com_SignalConfig[SignalId].PduId;
    Com_IPduBuffers[pduId].IsPending = TRUE;
    
    /* If event-triggered, send immediately */
    if (Com_SignalConfig[SignalId].TransferProperty == COM_TRIGGERED) {
        return Com_TriggerIPDUSend(pduId);
    }
    
    return E_OK;
}

Std_ReturnType Com_ReceiveSignal(Com_SignalIdType SignalId, void* SignalDataPtr) {
    /* Validation */
    if (Com_Status == COM_UNINIT) {
        Det_ReportError(COM_MODULE_ID, 0, COM_RECEIVE_SIGNAL_SID, COM_E_UNINIT);
        return E_NOT_OK;
    }
    
    if (SignalId >= COM_MAX_SIGNALS || SignalId < COM_MAX_TX_SIGNALS) {
        Det_ReportError(COM_MODULE_ID, 0, COM_RECEIVE_SIGNAL_SID, COM_E_PARAM);
        return E_NOT_OK;
    }
    
    if (SignalDataPtr == NULL) {
        Det_ReportError(COM_MODULE_ID, 0, COM_RECEIVE_SIGNAL_SID, COM_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    
    /* Copy signal data */
    memcpy(SignalDataPtr, Com_SignalBuffers[SignalId].Data, 8);
    Com_SignalBuffers[SignalId].Stats.RxCount++;
    
    return E_OK;
}

void Com_PackSignal(Com_SignalIdType SignalId, const void* SignalDataPtr, uint8* PduBufferPtr) {
    const Com_SignalConfigType* sigCfg = &Com_SignalConfig[SignalId];
    uint8 bytePos = sigCfg->BitPosition / 8;
    uint8 bitPos = sigCfg->BitPosition % 8;
    uint16 rawValue = 0;
    
    /* Get raw value based on signal type */
    switch (sigCfg->SignalType) {
        case COM_UINT8:
            rawValue = *(const uint8*)SignalDataPtr;
            break;
        case COM_UINT16:
            rawValue = *(const uint16*)SignalDataPtr;
            break;
        case COM_SINT8:
            rawValue = (uint16)(*(const sint8*)SignalDataPtr);
            break;
        case COM_SINT16:
            rawValue = (uint16)(*(const sint16*)SignalDataPtr);
            break;
        default:
            break;
    }
    
    /* Pack into PDU buffer (simplified - assumes byte-aligned) */
    if (sigCfg->BitSize == 8) {
        PduBufferPtr[bytePos] = (uint8)rawValue;
    } else if (sigCfg->BitSize == 16) {
        PduBufferPtr[bytePos] = (uint8)(rawValue >> 8);
        PduBufferPtr[bytePos + 1] = (uint8)rawValue;
    }
}

void Com_UnpackSignal(Com_SignalIdType SignalId, const uint8* PduBufferPtr, void* SignalDataPtr) {
    const Com_SignalConfigType* sigCfg = &Com_SignalConfig[SignalId];
    uint8 bytePos = sigCfg->BitPosition / 8;
    uint16 rawValue = 0;
    
    /* Unpack from PDU buffer (simplified - assumes byte-aligned) */
    if (sigCfg->BitSize == 8) {
        rawValue = PduBufferPtr[bytePos];
    } else if (sigCfg->BitSize == 16) {
        rawValue = ((uint16)PduBufferPtr[bytePos] << 8) | PduBufferPtr[bytePos + 1];
    }
    
    /* Store based on signal type */
    switch (sigCfg->SignalType) {
        case COM_UINT8:
            *(uint8*)SignalDataPtr = (uint8)rawValue;
            break;
        case COM_UINT16:
            *(uint16*)SignalDataPtr = rawValue;
            break;
        case COM_SINT8:
            *(sint8*)SignalDataPtr = (sint8)rawValue;
            break;
        case COM_SINT16:
            *(sint16*)SignalDataPtr = (sint16)rawValue;
            break;
        default:
            break;
    }
}

Std_ReturnType Com_TriggerIPDUSend(Com_PduIdType PduId) {
    uint8 i;
    const Com_IPduConfigType* pduCfg;
    PduInfoType pduInfo;
    
    if (PduId >= COM_MAX_IPDUS) {
        return E_NOT_OK;
    }
    
    pduCfg = &Com_IPduConfig[PduId];
    
    if (pduCfg->Direction != COM_TX_IPDU) {
        return E_NOT_OK;
    }
    
    /* Pack all signals into I-PDU */
    Com_ClearBuffer(Com_IPduBuffers[PduId].Data, pduCfg->Length);
    
    for (i = 0; i < pduCfg->SignalCount; i++) {
        Com_SignalIdType sigId = pduCfg->SignalIds[i];
        Com_PackSignal(sigId, Com_SignalBuffers[sigId].Data, Com_IPduBuffers[PduId].Data);
    }
    
    /* Transmit via CanIf */
    pduInfo.SduDataPtr = Com_IPduBuffers[PduId].Data;
    pduInfo.SduLength = pduCfg->Length;
    
    Com_IPduBuffers[PduId].IsPending = FALSE;
    Com_IPduBuffers[PduId].LastTxTime = Com_GetTimestamp();
    Com_IPduBuffers[PduId].Stats.TxCount++;
    
    return CanIf_Transmit(PduId, &pduInfo);
}

void Com_MainFunctionTx(void) {
    uint8 i;
    uint32 currentTime;
    
    if (Com_Status == COM_UNINIT) {
        return;
    }
    
    currentTime = Com_GetTimestamp();
    
    /* Check periodic I-PDUs */
    for (i = 0; i < COM_MAX_TX_IPDUS; i++) {
        const Com_IPduConfigType* pduCfg = &Com_IPduConfig[i];
        
        if (pduCfg->TransmitPeriod > 0) {
            uint32 elapsed = currentTime - Com_IPduBuffers[i].LastTxTime;
            
            if (elapsed >= pduCfg->TransmitPeriod) {
                Com_TriggerIPDUSend(i);
            }
        }
    }
}

void Com_MainFunctionRx(void) {
    /* RX processing handled in Com_RxIndication */
}

void Com_TxConfirmation(PduIdType TxPduId) {
    /* Transmission confirmed - update statistics */
    if (TxPduId < COM_MAX_IPDUS) {
        /* Success - no action needed */
    }
}

BufReq_ReturnType Com_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr) {
    uint8 i;
    const Com_IPduConfigType* pduCfg;
    
    if (RxPduId >= COM_MAX_IPDUS || PduInfoPtr == NULL) {
        return BUFREQ_E_NOT_OK;
    }
    
    pduCfg = &Com_IPduConfig[RxPduId];
    
    if (pduCfg->Direction != COM_RX_IPDU) {
        return BUFREQ_E_NOT_OK;
    }
    
    /* Copy received data */
    memcpy(Com_IPduBuffers[RxPduId].Data, PduInfoPtr->SduDataPtr, PduInfoPtr->SduLength);
    Com_IPduBuffers[RxPduId].Stats.RxCount++;
    
    /* Unpack all signals */
    for (i = 0; i < pduCfg->SignalCount; i++) {
        Com_SignalIdType sigId = pduCfg->SignalIds[i];
        Com_UnpackSignal(sigId, Com_IPduBuffers[RxPduId].Data, Com_SignalBuffers[sigId].Data);
        Com_SignalBuffers[sigId].IsUpdated = TRUE;
        Com_SignalBuffers[sigId].Timestamp = Com_GetTimestamp();
    }
    
    return BUFREQ_OK;
}

const Com_SignalStatistics* Com_GetSignalStatistics(Com_SignalIdType SignalId) {
    if (SignalId >= COM_MAX_SIGNALS) {
        return NULL;
    }
    return &Com_SignalBuffers[SignalId].Stats;
}
