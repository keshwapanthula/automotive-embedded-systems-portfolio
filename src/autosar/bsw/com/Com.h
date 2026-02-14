/**
 * @file Com.h
 * @brief AUTOSAR COM Module - Communication Services
 * @details Production-grade COM module for signal transmission/reception
 *          Implements AUTOSAR 4.x COM specification
 * @author Interview Preparation - Automotive Embedded
 * @date January 2026
 */

#ifndef COM_H
#define COM_H

#include "../../ComStack_Types.h"
#include "../../Std_Types.h"

/******************************************************************************
 * AUTOSAR COM Configuration
 ******************************************************************************/

/* COM Module Version Info */
#define COM_VENDOR_ID               (1U)
#define COM_MODULE_ID               (50U)
#define COM_AR_RELEASE_MAJOR        (4U)
#define COM_AR_RELEASE_MINOR        (3U)

/* Development Error Codes */
#define COM_E_PARAM                 (0x01U)
#define COM_E_UNINIT                (0x02U)
#define COM_E_PARAM_POINTER         (0x03U)

/* Service IDs for DET */
#define COM_INIT_SID                (0x01U)
#define COM_DEINIT_SID              (0x02U)
#define COM_SEND_SIGNAL_SID         (0x0AU)
#define COM_RECEIVE_SIGNAL_SID      (0x0BU)

/******************************************************************************
 * Signal Configuration
 ******************************************************************************/

/* Signal IDs - Powertrain ECU */
typedef uint16 Com_SignalIdType;

/* Transmit Signals */
#define COM_SIG_BATTERY_VOLTAGE         (0U)
#define COM_SIG_BATTERY_CURRENT         (1U)
#define COM_SIG_BATTERY_SOC             (2U)
#define COM_SIG_BATTERY_TEMP            (3U)
#define COM_SIG_MOTOR_SPEED             (4U)
#define COM_SIG_MOTOR_TORQUE            (5U)
#define COM_SIG_INVERTER_TEMP           (6U)
#define COM_SIG_VEHICLE_SPEED           (7U)
#define COM_SIG_POWER_CONSUMPTION       (8U)
#define COM_SIG_REGEN_POWER             (9U)

/* Receive Signals */
#define COM_SIG_TORQUE_REQUEST          (10U)
#define COM_SIG_BRAKE_PEDAL             (11U)
#define COM_SIG_ACCEL_PEDAL             (12U)
#define COM_SIG_GEAR_POSITION           (13U)
#define COM_SIG_VEHICLE_MODE            (14U)

/* Total Signal Count */
#define COM_MAX_TX_SIGNALS              (10U)
#define COM_MAX_RX_SIGNALS              (5U)
#define COM_MAX_SIGNALS                 (15U)

/* I-PDU IDs */
typedef uint16 Com_PduIdType;

#define COM_IPDU_BATTERY_STATUS         (0U)
#define COM_IPDU_MOTOR_STATUS           (1U)
#define COM_IPDU_POWERTRAIN_STATUS      (2U)
#define COM_IPDU_VEHICLE_COMMAND        (3U)
#define COM_IPDU_DRIVER_INPUT           (4U)

#define COM_MAX_TX_IPDUS                (3U)
#define COM_MAX_RX_IPDUS                (2U)
#define COM_MAX_IPDUS                   (5U)

/******************************************************************************
 * Signal Properties
 ******************************************************************************/

typedef enum {
    COM_UINT8 = 0,
    COM_UINT16,
    COM_UINT32,
    COM_SINT8,
    COM_SINT16,
    COM_SINT32,
    COM_FLOAT32
} Com_SignalType;

typedef enum {
    COM_PENDING = 0,
    COM_TRIGGERED
} Com_TransferPropertyType;

typedef struct {
    Com_SignalIdType SignalId;
    Com_SignalType SignalType;
    uint8 BitPosition;
    uint8 BitSize;
    Com_PduIdType PduId;
    Com_TransferPropertyType TransferProperty;
    void* InitValue;
    float32 Factor;
    float32 Offset;
} Com_SignalConfigType;

/******************************************************************************
 * I-PDU Configuration
 ******************************************************************************/

typedef enum {
    COM_TX_IPDU = 0,
    COM_RX_IPDU
} Com_IPduDirection;

typedef struct {
    Com_PduIdType PduId;
    Com_IPduDirection Direction;
    uint8 Length;
    uint16 TransmitPeriod;      /* ms, 0 = event triggered */
    uint8 SignalCount;
    const Com_SignalIdType* SignalIds;
} Com_IPduConfigType;

/******************************************************************************
 * Runtime Data Structures
 ******************************************************************************/

typedef struct {
    uint32 TxCount;
    uint32 RxCount;
    uint32 ErrorCount;
    uint32 TimeoutCount;
} Com_SignalStatistics;

typedef struct {
    boolean IsUpdated;
    uint32 Timestamp;
    uint8 Data[8];              /* Max 64-bit signal */
    Com_SignalStatistics Stats;
} Com_SignalBuffer;

typedef struct {
    boolean IsPending;
    uint32 LastTxTime;
    uint8 Data[64];             /* Max CAN FD frame */
    Com_SignalStatistics Stats;
} Com_IPduBuffer;

/******************************************************************************
 * Public Function Declarations
 ******************************************************************************/

/**
 * @brief Initialize AUTOSAR COM module
 * @param ConfigPtr Pointer to COM configuration
 */
void Com_Init(const void* ConfigPtr);

/**
 * @brief De-initialize COM module
 */
void Com_DeInit(void);

/**
 * @brief Send a signal value
 * @param SignalId Signal identifier
 * @param SignalDataPtr Pointer to signal data
 * @return E_OK: Success, E_NOT_OK: Failure
 */
Std_ReturnType Com_SendSignal(Com_SignalIdType SignalId, const void* SignalDataPtr);

/**
 * @brief Receive a signal value
 * @param SignalId Signal identifier
 * @param SignalDataPtr Pointer to buffer for signal data
 * @return E_OK: Success, E_NOT_OK: Failure
 */
Std_ReturnType Com_ReceiveSignal(Com_SignalIdType SignalId, void* SignalDataPtr);

/**
 * @brief Trigger transmission of I-PDU
 * @param PduId I-PDU identifier
 * @return E_OK: Success, E_NOT_OK: Failure
 */
Std_ReturnType Com_TriggerIPDUSend(Com_PduIdType PduId);

/**
 * @brief Main processing function (called cyclically)
 */
void Com_MainFunctionTx(void);
void Com_MainFunctionRx(void);

/**
 * @brief Callback from lower layer when PDU transmitted
 * @param TxPduId I-PDU that was transmitted
 */
void Com_TxConfirmation(PduIdType TxPduId);

/**
 * @brief Callback from lower layer when PDU received
 * @param RxPduId I-PDU identifier
 * @param PduInfoPtr Pointer to received PDU data
 * @return BUFREQ_OK: Success
 */
BufReq_ReturnType Com_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);

/**
 * @brief Get signal value (internal processing)
 * @param SignalId Signal identifier
 * @param DataPtr Output buffer
 * @return Signal update status
 */
boolean Com_GetSignalValue(Com_SignalIdType SignalId, void* DataPtr);

/**
 * @brief Pack signal into I-PDU buffer
 * @param SignalId Signal identifier
 * @param SignalDataPtr Signal data
 * @param PduBufferPtr I-PDU buffer
 */
void Com_PackSignal(Com_SignalIdType SignalId, const void* SignalDataPtr, uint8* PduBufferPtr);

/**
 * @brief Unpack signal from I-PDU buffer
 * @param SignalId Signal identifier
 * @param PduBufferPtr I-PDU buffer
 * @param SignalDataPtr Output signal data
 */
void Com_UnpackSignal(Com_SignalIdType SignalId, const uint8* PduBufferPtr, void* SignalDataPtr);

/**
 * @brief Get COM module statistics
 * @param SignalId Signal identifier
 * @return Pointer to signal statistics
 */
const Com_SignalStatistics* Com_GetSignalStatistics(Com_SignalIdType SignalId);

#endif /* COM_H */
