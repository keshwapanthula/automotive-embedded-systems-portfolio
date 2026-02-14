/**
 * @file Pwm_Integration.h
 * @brief PWM Driver Integration Header for Heated Seat Component
 */

#ifndef PWM_INTEGRATION_H
#define PWM_INTEGRATION_H

#include "Std_Types.h"

/**
 * @brief Initialize PWM channels for heated seat
 */
void Pwm_HeatedSeat_Init(void);

/**
 * @brief Set PWM duty cycle for left heating coil
 * @param dutyCycle Duty cycle in percentage (0-100)
 * @param enable Enable/disable heating
 */
void Pwm_SetHeatingCoilLeft(uint8 dutyCycle, boolean enable);

/**
 * @brief Set PWM duty cycle for right heating coil
 * @param dutyCycle Duty cycle in percentage (0-100)
 * @param enable Enable/disable heating
 */
void Pwm_SetHeatingCoilRight(uint8 dutyCycle, boolean enable);

/**
 * @brief Get current PWM duty cycle for left heating coil
 * @return Duty cycle percentage (0-100)
 */
uint8 Pwm_GetHeatingCoilLeft(void);

/**
 * @brief Get current PWM duty cycle for right heating coil
 * @return Duty cycle percentage (0-100)
 */
uint8 Pwm_GetHeatingCoilRight(void);

/**
 * @brief Emergency shutdown of all heating coils
 */
void Pwm_HeatedSeat_Shutdown(void);

#endif /* PWM_INTEGRATION_H */
