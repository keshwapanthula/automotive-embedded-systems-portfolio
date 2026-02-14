/**
 * @file Pwm_Integration.c
 * @brief PWM Driver Integration for Heated Seat Component
 * @details Implements hardware abstraction for heating coil PWM control
 * 
 * AUTOSAR BSW Module: Pwm
 * Channel 0: Left Heating Coil
 * Channel 1: Right Heating Coil
 * Frequency: 1kHz (1ms period)
 */

#include "Pwm.h"
#include "Pwm_Integration.h"

/* PWM Channel IDs - must match EcuConfiguration.arxml */
#define PWM_CHANNEL_HEATING_COIL_LEFT   0U
#define PWM_CHANNEL_HEATING_COIL_RIGHT  1U

/* PWM Period in ticks (assuming 1MHz timer clock)
 * 1kHz PWM = 1000 ticks per period */
#define PWM_PERIOD_TICKS                1000U

/* PWM Duty Cycle Levels (0-100%) converted to 0x8000 scale */
#define PWM_DUTY_OFF                    0x0000U     /* 0% */
#define PWM_DUTY_LOW                    0x2AAA      /* 33% */
#define PWM_DUTY_MEDIUM                 0x5555      /* 66% */
#define PWM_DUTY_HIGH                   0x8000      /* 100% */

/**
 * @brief Initialize PWM channels for heated seat
 * @details Configures both left and right heating coil PWM channels
 *          Called during BSW initialization phase
 */
void Pwm_HeatedSeat_Init(void)
{
    /* Initialize PWM driver with configuration from EcuConfiguration.arxml
     * In real implementation, this would be called by EcuM during startup */
    Pwm_Init(&Pwm_Config);
    
    /* Set initial duty cycle to 0% (OFF) for both channels */
    Pwm_SetDutyCycle(PWM_CHANNEL_HEATING_COIL_LEFT, PWM_DUTY_OFF);
    Pwm_SetDutyCycle(PWM_CHANNEL_HEATING_COIL_RIGHT, PWM_DUTY_OFF);
    
    /* Set period and enable channels */
    Pwm_SetPeriodAndDuty(PWM_CHANNEL_HEATING_COIL_LEFT, PWM_PERIOD_TICKS, PWM_DUTY_OFF);
    Pwm_SetPeriodAndDuty(PWM_CHANNEL_HEATING_COIL_RIGHT, PWM_PERIOD_TICKS, PWM_DUTY_OFF);
}

/**
 * @brief Set PWM duty cycle for left heating coil
 * @param dutyCycle Duty cycle in percentage (0-100)
 * @param enable Enable/disable heating
 */
void Pwm_SetHeatingCoilLeft(uint8 dutyCycle, boolean enable)
{
    uint16 pwmValue;
    
    if (!enable || dutyCycle == 0U)
    {
        pwmValue = PWM_DUTY_OFF;
    }
    else if (dutyCycle <= 33U)
    {
        pwmValue = PWM_DUTY_LOW;
    }
    else if (dutyCycle <= 66U)
    {
        pwmValue = PWM_DUTY_MEDIUM;
    }
    else
    {
        pwmValue = PWM_DUTY_HIGH;
    }
    
    /* Set duty cycle using AUTOSAR Pwm API */
    Pwm_SetDutyCycle(PWM_CHANNEL_HEATING_COIL_LEFT, pwmValue);
    
    /* Enable or disable PWM output */
    if (enable)
    {
        Pwm_SetOutputToIdle(PWM_CHANNEL_HEATING_COIL_LEFT);
    }
    else
    {
        Pwm_DisableNotification(PWM_CHANNEL_HEATING_COIL_LEFT);
    }
}

/**
 * @brief Set PWM duty cycle for right heating coil
 * @param dutyCycle Duty cycle in percentage (0-100)
 * @param enable Enable/disable heating
 */
void Pwm_SetHeatingCoilRight(uint8 dutyCycle, boolean enable)
{
    uint16 pwmValue;
    
    if (!enable || dutyCycle == 0U)
    {
        pwmValue = PWM_DUTY_OFF;
    }
    else if (dutyCycle <= 33U)
    {
        pwmValue = PWM_DUTY_LOW;
    }
    else if (dutyCycle <= 66U)
    {
        pwmValue = PWM_DUTY_MEDIUM;
    }
    else
    {
        pwmValue = PWM_DUTY_HIGH;
    }
    
    /* Set duty cycle using AUTOSAR Pwm API */
    Pwm_SetDutyCycle(PWM_CHANNEL_HEATING_COIL_RIGHT, pwmValue);
    
    /* Enable or disable PWM output */
    if (enable)
    {
        Pwm_SetOutputToIdle(PWM_CHANNEL_HEATING_COIL_RIGHT);
    }
    else
    {
        Pwm_DisableNotification(PWM_CHANNEL_HEATING_COIL_RIGHT);
    }
}

/**
 * @brief Get current PWM duty cycle for left heating coil
 * @return Duty cycle percentage (0-100)
 */
uint8 Pwm_GetHeatingCoilLeft(void)
{
    uint16 dutyCycle = Pwm_GetDutyCycle(PWM_CHANNEL_HEATING_COIL_LEFT);
    
    /* Convert from 0x8000 scale to percentage */
    if (dutyCycle == PWM_DUTY_OFF)
        return 0U;
    else if (dutyCycle == PWM_DUTY_LOW)
        return 33U;
    else if (dutyCycle == PWM_DUTY_MEDIUM)
        return 66U;
    else
        return 100U;
}

/**
 * @brief Get current PWM duty cycle for right heating coil
 * @return Duty cycle percentage (0-100)
 */
uint8 Pwm_GetHeatingCoilRight(void)
{
    uint16 dutyCycle = Pwm_GetDutyCycle(PWM_CHANNEL_HEATING_COIL_RIGHT);
    
    /* Convert from 0x8000 scale to percentage */
    if (dutyCycle == PWM_DUTY_OFF)
        return 0U;
    else if (dutyCycle == PWM_DUTY_LOW)
        return 33U;
    else if (dutyCycle == PWM_DUTY_MEDIUM)
        return 66U;
    else
        return 100U;
}

/**
 * @brief Emergency shutdown of all heating coils
 * @details Called in fault conditions or during shutdown
 */
void Pwm_HeatedSeat_Shutdown(void)
{
    /* Immediately set both channels to 0% duty cycle */
    Pwm_SetDutyCycle(PWM_CHANNEL_HEATING_COIL_LEFT, PWM_DUTY_OFF);
    Pwm_SetDutyCycle(PWM_CHANNEL_HEATING_COIL_RIGHT, PWM_DUTY_OFF);
    
    /* Disable PWM outputs */
    Pwm_DisableNotification(PWM_CHANNEL_HEATING_COIL_LEFT);
    Pwm_DisableNotification(PWM_CHANNEL_HEATING_COIL_RIGHT);
}
