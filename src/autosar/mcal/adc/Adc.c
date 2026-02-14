/**
 * @file Adc.c
 * @brief ADC Driver Implementation
 */

#include "Adc.h"
#include <stdlib.h>

/* Simulated ADC values */
static Adc_ValueType Adc_ChannelValues[ADC_CHANNEL_MAX];
static boolean Adc_Initialized = FALSE;

void Adc_Init(const Adc_ConfigType* ConfigPtr) {
    uint8_t i;
    
    /* Initialize simulated values */
    Adc_ChannelValues[ADC_CHANNEL_BATTERY_VOLTAGE] = 3300;  /* ~400V */
    Adc_ChannelValues[ADC_CHANNEL_BATTERY_CURRENT] = 2048;  /* 0A (midpoint) */
    Adc_ChannelValues[ADC_CHANNEL_BATTERY_TEMP_1] = 1650;   /* ~25°C */
    Adc_ChannelValues[ADC_CHANNEL_BATTERY_TEMP_2] = 1650;
    Adc_ChannelValues[ADC_CHANNEL_MOTOR_TEMP] = 1650;
    Adc_ChannelValues[ADC_CHANNEL_INVERTER_TEMP] = 1800;
    Adc_ChannelValues[ADC_CHANNEL_ACCEL_PEDAL] = 0;
    Adc_ChannelValues[ADC_CHANNEL_BRAKE_PEDAL] = 0;
    
    Adc_Initialized = TRUE;
}

Std_ReturnType Adc_StartGroupConversion(void) {
    if (!Adc_Initialized) {
        return E_NOT_OK;
    }
    
    /* In real HW: Trigger ADC conversion */
    /* For simulation: Add small random variation */
    Adc_ChannelValues[ADC_CHANNEL_BATTERY_VOLTAGE] += (rand() % 10) - 5;
    Adc_ChannelValues[ADC_CHANNEL_BATTERY_TEMP_1] += (rand() % 6) - 3;
    
    return E_OK;
}

Std_ReturnType Adc_ReadChannel(Adc_ChannelType Channel, Adc_ValueType* Value) {
    if (!Adc_Initialized || Channel >= ADC_CHANNEL_MAX || Value == NULL) {
        return E_NOT_OK;
    }
    
    *Value = Adc_ChannelValues[Channel];
    return E_OK;
}

float32 Adc_ConvertToVoltage(Adc_ValueType RawValue) {
    /* 12-bit ADC, 0-4095 maps to 0-500V range */
    return (float32)RawValue * 500.0f / 4095.0f;
}

sint16 Adc_ConvertToCurrent(Adc_ValueType RawValue) {
    /* Bidirectional current sensor: 2048 = 0A, ±400A range */
    return (sint16)((float32)(RawValue - 2048) * 400.0f / 2048.0f);
}

sint8 Adc_ConvertToTemperature(Adc_ValueType RawValue) {
    /* NTC thermistor: 0-4095 maps to -40 to +150°C */
    return (sint8)((float32)RawValue * 190.0f / 4095.0f - 40.0f);
}
