/**
 * @file CanIf_Integration.h
 * @brief CAN Interface Integration Header for Heated Seat Component
 */

#ifndef CANIF_INTEGRATION_H
#define CANIF_INTEGRATION_H

#include "Std_Types.h"
#include "ComStack_Types.h"

/**
 * @brief Initialize CAN Interface for heated seat
 */
void CanIf_HeatedSeat_Init(void);

/**
 * @brief Set CAN communication mode
 * @param mode Communication mode (ONLINE, OFFLINE, TX_OFFLINE, RX_OFFLINE)
 */
void CanIf_SetCommunicationMode(CanIf_PduModeType mode);

/**
 * @brief Get CAN bus-off recovery count
 * @return Number of bus-off recoveries attempted
 */
uint8 CanIf_GetBusOffCount(void);

/**
 * @brief Reset CAN bus-off recovery count
 */
void CanIf_ResetBusOffCount(void);

/**
 * @brief Shutdown CAN Interface
 */
void CanIf_HeatedSeat_Shutdown(void);

/* CanIf Callback Functions (called by CAN driver) */
void CanIf_TxConfirmation(PduIdType CanTxPduId);
void CanIf_RxIndication(const Can_HwType *Mailbox, const PduInfoType *PduInfoPtr);
void CanIf_ControllerBusOff(uint8 Controller);
void CanIf_ControllerModeIndication(uint8 Controller, CanIf_ControllerModeType ControllerMode);

#endif /* CANIF_INTEGRATION_H */
