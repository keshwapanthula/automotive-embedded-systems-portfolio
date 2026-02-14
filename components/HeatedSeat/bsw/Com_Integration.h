/**
 * @file Com_Integration.h
 * @brief COM Module Integration Header for Heated Seat Component
 */

#ifndef COM_INTEGRATION_H
#define COM_INTEGRATION_H

#include "Std_Types.h"

/**
 * @brief Initialize COM module for heated seat
 */
void Com_HeatedSeat_Init(void);

/**
 * @brief Transmit left seat status signals
 * @param heatingLevel Current heating level (0-3)
 * @param temperature Seat temperature (0=COLD, 1=WARM, 2=HOT)
 * @param occupied Seat occupancy status
 * @param active Heating is active
 */
void Com_SendSeatStatusLeft(uint8 heatingLevel, uint8 temperature, 
                            boolean occupied, boolean active);

/**
 * @brief Transmit right seat status signals
 * @param heatingLevel Current heating level (0-3)
 * @param temperature Seat temperature (0=COLD, 1=WARM, 2=HOT)
 * @param occupied Seat occupancy status
 * @param active Heating is active
 */
void Com_SendSeatStatusRight(uint8 heatingLevel, uint8 temperature, 
                             boolean occupied, boolean active);

/**
 * @brief Receive left seat command signals
 * @param enable Pointer to store enable command
 * @param level Pointer to store heating level command
 * @return E_OK if command received, E_NOT_OK otherwise
 */
Std_ReturnType Com_ReceiveSeatCmdLeft(boolean *enable, uint8 *level);

/**
 * @brief Receive right seat command signals
 * @param enable Pointer to store enable command
 * @param level Pointer to store heating level command
 * @return E_OK if command received, E_NOT_OK otherwise
 */
Std_ReturnType Com_ReceiveSeatCmdRight(boolean *enable, uint8 *level);

/**
 * @brief Shutdown COM communication
 */
void Com_HeatedSeat_Shutdown(void);

/* COM Callback Functions (called by COM module) */
void Com_CbkRxInd_HeatedSeatCmd(void);
void Com_CbkTxAck_HeatedSeatStatusLeft(void);
void Com_CbkTxAck_HeatedSeatStatusRight(void);

#endif /* COM_INTEGRATION_H */
