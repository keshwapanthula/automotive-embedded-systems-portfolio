/**
 * @file Adc_Integration.h
 * @brief ADC Driver Integration Header for Heated Seat Component
 */

#ifndef ADC_INTEGRATION_H
#define ADC_INTEGRATION_H

#include "Std_Types.h"

/**
 * @brief Initialize ADC channels for heated seat sensors
 */
void Adc_HeatedSeat_Init(void);

/**
 * @brief Read left seat switch position
 * @return Switch position (0=OFF, 1=LOW, 2=MEDIUM, 3=HIGH)
 */
uint8 Adc_ReadSwitchLeft(void);

/**
 * @brief Read right seat switch position
 * @return Switch position (0=OFF, 1=LOW, 2=MEDIUM, 3=HIGH)
 */
uint8 Adc_ReadSwitchRight(void);

/**
 * @brief Read left seat occupancy status
 * @return TRUE if seat is occupied, FALSE otherwise
 */
boolean Adc_ReadOccupancyLeft(void);

/**
 * @brief Read right seat occupancy status
 * @return TRUE if seat is occupied, FALSE otherwise
 */
boolean Adc_ReadOccupancyRight(void);

/**
 * @brief Read left seat temperature
 * @return Temperature level (0=COLD, 1=WARM, 2=HOT)
 */
uint8 Adc_ReadTemperatureLeft(void);

/**
 * @brief Read right seat temperature
 * @return Temperature level (0=COLD, 1=WARM, 2=HOT)
 */
uint8 Adc_ReadTemperatureRight(void);

/**
 * @brief Stop ADC conversions
 */
void Adc_HeatedSeat_Shutdown(void);

#endif /* ADC_INTEGRATION_H */
