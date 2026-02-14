/**
 * @file CanIf.h
 * @brief CAN Interface - ECU Abstraction Layer
 * @details Interface between CAN driver and upper AUTOSAR layers
 */

#ifndef CANIF_H
#define CANIF_H

#include "../../Std_Types.h"

/* CAN Controller */
typedef enum {
    CANIF_CONTROLLER_0 = 0,
    CANIF_CONTROLLER_1
} CanIf_ControllerIdType;

/* CAN Message ID */
typedef uint32 CanIf_CanIdType;

/* PDU Information */
typedef struct {
    PduIdType id;
    PduLengthType length;
    uint8* sduDataPtr;
} CanIf_PduInfoType;

/* Public Functions */
void CanIf_Init(const void* ConfigPtr);
Std_ReturnType CanIf_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr);
void CanIf_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);
void CanIf_TxConfirmation(PduIdType TxPduId);

#endif /* CANIF_H */
