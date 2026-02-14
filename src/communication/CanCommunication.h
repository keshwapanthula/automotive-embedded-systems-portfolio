/**
 * @file CanCommunication.h
 * @brief CAN Communication Interface
 * @version 1.0
 */

#ifndef CANCOMMUNICATION_H
#define CANCOMMUNICATION_H

#include "Std_Types.h"
#include "can.h"

void CanCom_Init(void);
void CanCom_MainFunction(void);
void CanIf_RxIndication(Can_HwHandleType Hrh, Can_IdType CanId, uint8 CanDlc, const uint8* CanSduPtr);
void CanIf_TxConfirmation(PduIdType CanTxPduId);

#endif /* CANCOMMUNICATION_H */