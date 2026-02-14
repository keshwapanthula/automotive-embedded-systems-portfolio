/**
 * @file Pwm.c
 * @brief PWM Driver Implementation
 */

#include "Pwm.h"

#define PWM_MAX_CHANNELS 8

typedef struct {
    uint32 Frequency;
    Pwm_DutyCycleType DutyCycle;
    boolean Enabled;
} Pwm_ChannelInfo;

static Pwm_ChannelInfo Pwm_Channels[PWM_MAX_CHANNELS];
static boolean Pwm_Initialized = FALSE;

void Pwm_Init(const Pwm_ConfigType* ConfigPtr) {
    uint8_t i;
    
    for (i = 0; i < PWM_MAX_CHANNELS; i++) {
        Pwm_Channels[i].Frequency = 20000;  /* 20kHz default */
        Pwm_Channels[i].DutyCycle = 0;
        Pwm_Channels[i].Enabled = FALSE;
    }
    
    if (ConfigPtr != NULL) {
        Pwm_Channels[ConfigPtr->Channel].Frequency = ConfigPtr->Frequency;
        Pwm_Channels[ConfigPtr->Channel].DutyCycle = ConfigPtr->InitialDuty;
        Pwm_Channels[ConfigPtr->Channel].Enabled = TRUE;
    }
    
    Pwm_Initialized = TRUE;
}

Std_ReturnType Pwm_SetDutyCycle(Pwm_ChannelType Channel, Pwm_DutyCycleType DutyCycle) {
    if (!Pwm_Initialized || Channel >= PWM_MAX_CHANNELS) {
        return E_NOT_OK;
    }
    
    if (DutyCycle > 10000) {
        DutyCycle = 10000;  /* Limit to 100% */
    }
    
    Pwm_Channels[Channel].DutyCycle = DutyCycle;
    
    /* In real HW: Update timer compare register */
    
    return E_OK;
}

Std_ReturnType Pwm_SetPeriodAndDuty(Pwm_ChannelType Channel, uint32 Period, Pwm_DutyCycleType DutyCycle) {
    if (!Pwm_Initialized || Channel >= PWM_MAX_CHANNELS) {
        return E_NOT_OK;
    }
    
    /* Calculate frequency from period */
    if (Period > 0) {
        Pwm_Channels[Channel].Frequency = 1000000 / Period;  /* Period in us */
    }
    
    return Pwm_SetDutyCycle(Channel, DutyCycle);
}

void Pwm_DisableNotification(Pwm_ChannelType Channel) {
    if (Channel < PWM_MAX_CHANNELS) {
        Pwm_Channels[Channel].Enabled = FALSE;
    }
}

void Pwm_EnableNotification(Pwm_ChannelType Channel) {
    if (Channel < PWM_MAX_CHANNELS) {
        Pwm_Channels[Channel].Enabled = TRUE;
    }
}

void Pwm_Set3PhaseOutput(Pwm_DutyCycleType DutyU, Pwm_DutyCycleType DutyV, Pwm_DutyCycleType DutyW) {
    /* Set complementary PWM for 3-phase inverter */
    Pwm_SetDutyCycle(PWM_CHANNEL_PHASE_U_HIGH, DutyU);
    Pwm_SetDutyCycle(PWM_CHANNEL_PHASE_U_LOW, 10000 - DutyU);
    
    Pwm_SetDutyCycle(PWM_CHANNEL_PHASE_V_HIGH, DutyV);
    Pwm_SetDutyCycle(PWM_CHANNEL_PHASE_V_LOW, 10000 - DutyV);
    
    Pwm_SetDutyCycle(PWM_CHANNEL_PHASE_W_HIGH, DutyW);
    Pwm_SetDutyCycle(PWM_CHANNEL_PHASE_W_LOW, 10000 - DutyW);
}
