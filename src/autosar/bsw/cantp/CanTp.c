/**
 * @file CanTp.c
 * @brief CAN Transport Protocol Implementation
 */

#include "CanTp.h"
#include "../canif/CanIf.h"
#include <string.h>

static CanTp_ChannelInfo CanTp_Channels[CANTP_MAX_CHANNELS];
static boolean CanTp_Initialized = FALSE;

void CanTp_Init(const void* ConfigPtr) {
    uint8 i;
    
    for (i = 0; i < CANTP_MAX_CHANNELS; i++) {
        CanTp_Channels[i].State = CANTP_IDLE;
        CanTp_Channels[i].PduId = 0;
        CanTp_Channels[i].TotalLength = 0;
        CanTp_Channels[i].BytesSent = 0;
        CanTp_Channels[i].BytesReceived = 0;
        CanTp_Channels[i].SequenceNumber = 0;
        CanTp_Channels[i].BlockSize = 0;
        CanTp_Channels[i].STmin = CANTP_STMIN_DEFAULT;
        CanTp_Channels[i].Timer = 0;
        memset(CanTp_Channels[i].Buffer, 0, CANTP_MAX_FRAME_LENGTH);
    }
    
    CanTp_Initialized = TRUE;
}

Std_ReturnType CanTp_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr) {
    CanTp_ChannelType channel = 0; /* Simplified: Use channel 0 */
    
    if (!CanTp_Initialized || PduInfoPtr == NULL) {
        return E_NOT_OK;
    }
    
    if (CanTp_Channels[channel].State != CANTP_IDLE) {
        return E_NOT_OK; /* Channel busy */
    }
    
    /* Copy data to channel buffer */
    CanTp_Channels[channel].PduId = TxPduId;
    CanTp_Channels[channel].TotalLength = PduInfoPtr->SduLength;
    memcpy(CanTp_Channels[channel].Buffer, PduInfoPtr->SduDataPtr, PduInfoPtr->SduLength);
    CanTp_Channels[channel].BytesSent = 0;
    CanTp_Channels[channel].SequenceNumber = 0;
    
    /* Single frame or multi-frame? */
    if (PduInfoPtr->SduLength <= 7) {
        return CanTp_SendSingleFrame(channel, PduInfoPtr);
    } else {
        return CanTp_SendFirstFrame(channel, PduInfoPtr);
    }
}

Std_ReturnType CanTp_SendSingleFrame(CanTp_ChannelType Channel, const PduInfoType* PduInfoPtr) {
    uint8 txData[8];
    PduInfoType txPdu;
    
    /* Format: [SF_DL | Data...] */
    txData[0] = CANTP_FRAME_SF | (uint8)PduInfoPtr->SduLength;
    memcpy(&txData[1], PduInfoPtr->SduDataPtr, PduInfoPtr->SduLength);
    
    txPdu.SduDataPtr = txData;
    txPdu.SduLength = 1 + PduInfoPtr->SduLength;
    
    CanTp_Channels[Channel].State = CANTP_IDLE;
    
    return CanIf_Transmit(CanTp_Channels[Channel].PduId, &txPdu);
}

Std_ReturnType CanTp_SendFirstFrame(CanTp_ChannelType Channel, const PduInfoType* PduInfoPtr) {
    uint8 txData[8];
    PduInfoType txPdu;
    uint16 length = PduInfoPtr->SduLength;
    
    /* Format: [FF_DL_high | FF_DL_low | Data...] */
    txData[0] = CANTP_FRAME_FF | (uint8)((length >> 8) & 0x0F);
    txData[1] = (uint8)(length & 0xFF);
    memcpy(&txData[2], PduInfoPtr->SduDataPtr, 6);
    
    CanTp_Channels[Channel].BytesSent = 6;
    CanTp_Channels[Channel].SequenceNumber = 1;
    CanTp_Channels[Channel].State = CANTP_TX_WAIT_FC;
    CanTp_Channels[Channel].Timer = CANTP_TIMEOUT_BS;
    
    txPdu.SduDataPtr = txData;
    txPdu.SduLength = 8;
    
    return CanIf_Transmit(CanTp_Channels[Channel].PduId, &txPdu);
}

Std_ReturnType CanTp_SendConsecutiveFrame(CanTp_ChannelType Channel) {
    uint8 txData[8];
    PduInfoType txPdu;
    uint16 remaining;
    uint8 dataLen;
    
    remaining = CanTp_Channels[Channel].TotalLength - CanTp_Channels[Channel].BytesSent;
    dataLen = (remaining > 7) ? 7 : (uint8)remaining;
    
    /* Format: [CF_SN | Data...] */
    txData[0] = CANTP_FRAME_CF | (CanTp_Channels[Channel].SequenceNumber & 0x0F);
    memcpy(&txData[1], &CanTp_Channels[Channel].Buffer[CanTp_Channels[Channel].BytesSent], dataLen);
    
    CanTp_Channels[Channel].BytesSent += dataLen;
    CanTp_Channels[Channel].SequenceNumber = (CanTp_Channels[Channel].SequenceNumber + 1) & 0x0F;
    
    if (CanTp_Channels[Channel].BytesSent >= CanTp_Channels[Channel].TotalLength) {
        CanTp_Channels[Channel].State = CANTP_IDLE;
    }
    
    txPdu.SduDataPtr = txData;
    txPdu.SduLength = 1 + dataLen;
    
    return CanIf_Transmit(CanTp_Channels[Channel].PduId, &txPdu);
}

Std_ReturnType CanTp_SendFlowControl(CanTp_ChannelType Channel, uint8 FlowStatus) {
    uint8 txData[8] = {0};
    PduInfoType txPdu;
    
    /* Format: [FC_FS | BS | STmin] */
    txData[0] = CANTP_FRAME_FC | (FlowStatus & 0x0F);
    txData[1] = 0x00; /* Block size = 0 (no limit) */
    txData[2] = CANTP_STMIN_DEFAULT;
    
    txPdu.SduDataPtr = txData;
    txPdu.SduLength = 3;
    
    return CanIf_Transmit(CanTp_Channels[Channel].PduId, &txPdu);
}

void CanTp_ProcessFlowControl(CanTp_ChannelType Channel, const uint8* Data) {
    uint8 flowStatus = Data[0] & 0x0F;
    
    if (CanTp_Channels[Channel].State != CANTP_TX_WAIT_FC) {
        return;
    }
    
    switch (flowStatus) {
        case CANTP_FC_CTS:
            CanTp_Channels[Channel].BlockSize = Data[1];
            CanTp_Channels[Channel].STmin = Data[2];
            CanTp_Channels[Channel].State = CANTP_TX_SENDING_CF;
            CanTp_Channels[Channel].Timer = CANTP_TIMEOUT_AS;
            break;
            
        case CANTP_FC_WAIT:
            /* Keep waiting */
            CanTp_Channels[Channel].Timer = CANTP_TIMEOUT_BS;
            break;
            
        case CANTP_FC_OVFLW:
            /* Abort transmission */
            CanTp_Channels[Channel].State = CANTP_IDLE;
            break;
    }
}

void CanTp_ProcessFirstFrame(CanTp_ChannelType Channel, const uint8* Data, uint8 Length) {
    uint16 totalLength;
    
    /* Extract length from FF */
    totalLength = ((uint16)(Data[0] & 0x0F) << 8) | Data[1];
    
    if (totalLength > CANTP_MAX_FRAME_LENGTH) {
        CanTp_SendFlowControl(Channel, CANTP_FC_OVFLW);
        return;
    }
    
    /* Initialize reception */
    CanTp_Channels[Channel].TotalLength = totalLength;
    CanTp_Channels[Channel].BytesReceived = 6;
    CanTp_Channels[Channel].SequenceNumber = 1;
    memcpy(CanTp_Channels[Channel].Buffer, &Data[2], 6);
    
    CanTp_Channels[Channel].State = CANTP_RX_RECEIVING_CF;
    CanTp_Channels[Channel].Timer = CANTP_TIMEOUT_CR;
    
    /* Send Flow Control */
    CanTp_SendFlowControl(Channel, CANTP_FC_CTS);
}

void CanTp_ProcessConsecutiveFrame(CanTp_ChannelType Channel, const uint8* Data, uint8 Length) {
    uint8 sn = Data[0] & 0x0F;
    uint8 dataLen = Length - 1;
    
    if (CanTp_Channels[Channel].State != CANTP_RX_RECEIVING_CF) {
        return;
    }
    
    /* Check sequence number */
    if (sn != CanTp_Channels[Channel].SequenceNumber) {
        CanTp_Channels[Channel].State = CANTP_IDLE;
        return;
    }
    
    /* Copy data */
    memcpy(&CanTp_Channels[Channel].Buffer[CanTp_Channels[Channel].BytesReceived], 
           &Data[1], dataLen);
    CanTp_Channels[Channel].BytesReceived += dataLen;
    CanTp_Channels[Channel].SequenceNumber = (sn + 1) & 0x0F;
    
    /* Check if complete */
    if (CanTp_Channels[Channel].BytesReceived >= CanTp_Channels[Channel].TotalLength) {
        /* Reception complete - notify upper layer */
        PduInfoType pduInfo;
        pduInfo.SduDataPtr = CanTp_Channels[Channel].Buffer;
        pduInfo.SduLength = CanTp_Channels[Channel].TotalLength;
        
        /* Upper layer callback would go here */
        
        CanTp_Channels[Channel].State = CANTP_IDLE;
    } else {
        CanTp_Channels[Channel].Timer = CANTP_TIMEOUT_CR;
    }
}

void CanTp_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr) {
    CanTp_ChannelType channel = 0;
    uint8 frameType;
    
    if (!CanTp_Initialized || PduInfoPtr == NULL) {
        return;
    }
    
    frameType = PduInfoPtr->SduDataPtr[0] & 0xF0;
    
    switch (frameType) {
        case CANTP_FRAME_SF:
            /* Single frame - deliver immediately */
            break;
            
        case CANTP_FRAME_FF:
            CanTp_ProcessFirstFrame(channel, PduInfoPtr->SduDataPtr, PduInfoPtr->SduLength);
            break;
            
        case CANTP_FRAME_CF:
            CanTp_ProcessConsecutiveFrame(channel, PduInfoPtr->SduDataPtr, PduInfoPtr->SduLength);
            break;
            
        case CANTP_FRAME_FC:
            CanTp_ProcessFlowControl(channel, PduInfoPtr->SduDataPtr);
            break;
    }
}

void CanTp_TxConfirmation(PduIdType TxPduId) {
    /* Transmission confirmed */
}

void CanTp_MainFunction(void) {
    uint8 i;
    
    if (!CanTp_Initialized) {
        return;
    }
    
    for (i = 0; i < CANTP_MAX_CHANNELS; i++) {
        /* Handle timers */
        if (CanTp_Channels[i].Timer > 0) {
            CanTp_Channels[i].Timer--;
            
            if (CanTp_Channels[i].Timer == 0) {
                /* Timeout - abort */
                CanTp_Channels[i].State = CANTP_IDLE;
            }
        }
        
        /* Send consecutive frames */
        if (CanTp_Channels[i].State == CANTP_TX_SENDING_CF) {
            CanTp_SendConsecutiveFrame(i);
        }
    }
}
