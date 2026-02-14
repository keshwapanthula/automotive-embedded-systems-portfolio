/**
 * @file CanIf_Cbk.h
 * @brief AUTOSAR CAN Interface Callback Header
 * @version 4.3.1
 * @date 2025
 * 
 * CAN Interface callback function declarations
 */

#ifndef CANIF_CBK_H
#define CANIF_CBK_H

#include "Std_Types.h"
#include "Can.h"

/* Callback function prototypes */
void CanIf_TxConfirmation(Can_HwObjectType CanTxPduId);
void CanIf_RxIndication(Can_HwObjectType Hrh, const Can_PduType* CanSduPtr);
void CanIf_ControllerBusOff(uint8 ControllerId);
void CanIf_ControllerModeIndication(uint8 ControllerId, Can_ControllerStateType ControllerMode);

#endif /* CANIF_CBK_H */