/**
 * @file CanTp.h
 * @brief AUTOSAR CAN Transport Protocol
 * @details Multi-frame transport protocol for messages > 8 bytes
 *          ISO 15765-2 compliant implementation
 */

#ifndef CANTP_H
#define CANTP_H

#include "../../ComStack_Types.h"
#include "../../Std_Types.h"

/* Module Version */
#define CANTP_MODULE_ID             (35U)
#define CANTP_VENDOR_ID             (1U)

/* Frame Types */
#define CANTP_FRAME_SF              (0x00U)  /* Single Frame */
#define CANTP_FRAME_FF              (0x10U)  /* First Frame */
#define CANTP_FRAME_CF              (0x20U)  /* Consecutive Frame */
#define CANTP_FRAME_FC              (0x30U)  /* Flow Control */

/* Flow Control Status */
#define CANTP_FC_CTS                (0x00U)  /* Continue To Send */
#define CANTP_FC_WAIT               (0x01U)  /* Wait */
#define CANTP_FC_OVFLW              (0x02U)  /* Overflow */

/* Timing Parameters (ms) */
#define CANTP_TIMEOUT_AS            (1000U)  /* Sender timeout */
#define CANTP_TIMEOUT_BS            (1000U)  /* Receiver timeout */
#define CANTP_TIMEOUT_CR            (1000U)  /* Consecutive frame timeout */
#define CANTP_STMIN_DEFAULT         (10U)    /* Separation time minimum */

/* Configuration */
#define CANTP_MAX_CHANNELS          (8U)
#define CANTP_MAX_FRAME_LENGTH      (4095U)  /* 12-bit length */

typedef uint8 CanTp_ChannelType;

typedef enum {
    CANTP_IDLE = 0,
    CANTP_TX_WAIT_FC,
    CANTP_TX_SENDING_CF,
    CANTP_RX_RECEIVING_CF
} CanTp_ChannelState;

typedef struct {
    CanTp_ChannelState State;
    PduIdType PduId;
    uint16 TotalLength;
    uint16 BytesSent;
    uint16 BytesReceived;
    uint8 SequenceNumber;
    uint8 BlockSize;
    uint8 STmin;
    uint32 Timer;
    uint8 Buffer[CANTP_MAX_FRAME_LENGTH];
} CanTp_ChannelInfo;

/* Public Functions */
void CanTp_Init(const void* ConfigPtr);
Std_ReturnType CanTp_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr);
void CanTp_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);
void CanTp_TxConfirmation(PduIdType TxPduId);
void CanTp_MainFunction(void);

/* Internal Functions */
Std_ReturnType CanTp_SendSingleFrame(CanTp_ChannelType Channel, const PduInfoType* PduInfoPtr);
Std_ReturnType CanTp_SendFirstFrame(CanTp_ChannelType Channel, const PduInfoType* PduInfoPtr);
Std_ReturnType CanTp_SendConsecutiveFrame(CanTp_ChannelType Channel);
Std_ReturnType CanTp_SendFlowControl(CanTp_ChannelType Channel, uint8 FlowStatus);
void CanTp_ProcessFlowControl(CanTp_ChannelType Channel, const uint8* Data);
void CanTp_ProcessFirstFrame(CanTp_ChannelType Channel, const uint8* Data, uint8 Length);
void CanTp_ProcessConsecutiveFrame(CanTp_ChannelType Channel, const uint8* Data, uint8 Length);

#endif /* CANTP_H */
