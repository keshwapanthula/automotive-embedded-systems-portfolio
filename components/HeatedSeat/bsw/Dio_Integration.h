/**
 * @file Dio_Integration.h
 * @brief DIO Driver Integration Header for Heated Seat Component
 */

#ifndef DIO_INTEGRATION_H
#define DIO_INTEGRATION_H

#include "Std_Types.h"

/**
 * @brief Initialize DIO channels for heated seat LEDs
 */
void Dio_HeatedSeat_Init(void);

/**
 * @brief Set left LED state
 * @param level Heating level (0=OFF, 1=LOW, 2=MEDIUM, 3=HIGH)
 * @param blinking TRUE if LED should blink, FALSE for steady
 */
void Dio_SetLedLeft(uint8 level, boolean blinking);

/**
 * @brief Set right LED state
 * @param level Heating level (0=OFF, 1=LOW, 2=MEDIUM, 3=HIGH)
 * @param blinking TRUE if LED should blink, FALSE for steady
 */
void Dio_SetLedRight(uint8 level, boolean blinking);

/**
 * @brief Get left LED state
 * @return TRUE if LED is ON, FALSE if OFF
 */
boolean Dio_GetLedLeft(void);

/**
 * @brief Get right LED state
 * @return TRUE if LED is ON, FALSE if OFF
 */
boolean Dio_GetLedRight(void);

/**
 * @brief Turn off all LEDs
 */
void Dio_HeatedSeat_Shutdown(void);

#endif /* DIO_INTEGRATION_H */
