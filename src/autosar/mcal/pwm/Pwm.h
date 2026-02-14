/**
 * @file Pwm.h
 * @brief MCAL PWM Driver for Motor Control
 * @details Timer-based PWM generation for 3-phase inverter
 */

#ifndef PWM_H
#define PWM_H

#include "../../Std_Types.h"

typedef uint8 Pwm_ChannelType;

/* PWM Channels for 3-Phase Inverter */
#define PWM_CHANNEL_PHASE_U_HIGH    0
#define PWM_CHANNEL_PHASE_U_LOW     1
#define PWM_CHANNEL_PHASE_V_HIGH    2
#define PWM_CHANNEL_PHASE_V_LOW     3
#define PWM_CHANNEL_PHASE_W_HIGH    4
#define PWM_CHANNEL_PHASE_W_LOW     5
#define PWM_CHANNEL_COOLING_FAN     6

typedef uint16 Pwm_DutyCycleType;  /* 0-10000 = 0-100.00% */

typedef struct {
    Pwm_ChannelType Channel;
    uint32 Frequency;           /* Hz */
    Pwm_DutyCycleType InitialDuty;
} Pwm_ConfigType;

/* Public Functions */
void Pwm_Init(const Pwm_ConfigType* ConfigPtr);
Std_ReturnType Pwm_SetDutyCycle(Pwm_ChannelType Channel, Pwm_DutyCycleType DutyCycle);
Std_ReturnType Pwm_SetPeriodAndDuty(Pwm_ChannelType Channel, uint32 Period, Pwm_DutyCycleType DutyCycle);
void Pwm_DisableNotification(Pwm_ChannelType Channel);
void Pwm_EnableNotification(Pwm_ChannelType Channel);

/* Inverter Control */
void Pwm_Set3PhaseOutput(Pwm_DutyCycleType DutyU, Pwm_DutyCycleType DutyV, Pwm_DutyCycleType DutyW);

#endif /* PWM_H */
