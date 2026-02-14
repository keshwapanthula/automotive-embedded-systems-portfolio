/**
 * @file Adc.h
 * @brief MCAL ADC Driver
 * @details 12-bit ADC for analog sensor reading
 */

#ifndef ADC_H
#define ADC_H

#include "../../Std_Types.h"

/* ADC Channels for Powertrain ECU */
typedef enum {
    ADC_CHANNEL_BATTERY_VOLTAGE = 0,
    ADC_CHANNEL_BATTERY_CURRENT,
    ADC_CHANNEL_BATTERY_TEMP_1,
    ADC_CHANNEL_BATTERY_TEMP_2,
    ADC_CHANNEL_MOTOR_TEMP,
    ADC_CHANNEL_INVERTER_TEMP,
    ADC_CHANNEL_ACCEL_PEDAL,
    ADC_CHANNEL_BRAKE_PEDAL,
    ADC_CHANNEL_MAX
} Adc_ChannelType;

typedef uint16 Adc_ValueType;  /* 12-bit: 0-4095 */

typedef enum {
    ADC_CONV_MODE_SINGLE = 0,
    ADC_CONV_MODE_CONTINUOUS
} Adc_ConvModeType;

typedef struct {
    Adc_ChannelType Channel;
    Adc_ConvModeType ConvMode;
    uint16 SampleTime;
} Adc_ConfigType;

/* Public Functions */
void Adc_Init(const Adc_ConfigType* ConfigPtr);
Std_ReturnType Adc_StartGroupConversion(void);
Std_ReturnType Adc_ReadChannel(Adc_ChannelType Channel, Adc_ValueType* Value);
float32 Adc_ConvertToVoltage(Adc_ValueType RawValue);
sint16 Adc_ConvertToCurrent(Adc_ValueType RawValue);
sint8 Adc_ConvertToTemperature(Adc_ValueType RawValue);

#endif /* ADC_H */
