/**
 * @file CDD_InverterControl.c
 * @brief Inverter Control CDD Implementation
 */

#include "CDD_InverterControl.h"
#include "../mcal/gpio/Gpio.h"
#include "../mcal/pwm/Pwm.h"
#include <math.h>
#include <string.h>

#define SQRT3           (1.732050808f)
#define ONE_BY_SQRT3    (0.577350269f)
#define TWO_BY_3        (0.666666667f)

static CDD_InverterStatus CDD_InverterState;
static boolean CDD_InverterInitialized = FALSE;

void CDD_InverterControl_Init(void) {
    Pwm_ConfigType pwmConfig;
    
    /* Initialize PWM for 3-phase inverter */
    pwmConfig.Channel = PWM_CHANNEL_PHASE_U_HIGH;
    pwmConfig.Frequency = 20000;  /* 20kHz switching frequency */
    pwmConfig.InitialDuty = 5000;  /* 50% (centered) */
    Pwm_Init(&pwmConfig);
    
    /* Configure inverter enable pin */
    Gpio_WriteChannel(GPIO_PORT_B, 0, GPIO_PIN_LOW);  /* Disabled */
    
    /* Initialize state */
    memset(&CDD_InverterState, 0, sizeof(CDD_InverterState));
    CDD_InverterState.SwitchingFrequency = 20000;
    CDD_InverterState.InverterEnabled = FALSE;
    
    CDD_InverterInitialized = TRUE;
}

void CDD_InverterControl_MainFunction(void) {
    /* Cyclic health check */
    if (!CDD_InverterInitialized) {
        return;
    }
    
    /* Monitor for faults */
    /* In real system: Check gate driver faults, overcurrent, overtemp */
}

void CDD_InverterControl_Enable(void) {
    if (!CDD_InverterInitialized) {
        return;
    }
    
    /* Enable gate driver supply */
    Gpio_WriteChannel(GPIO_PORT_B, 0, GPIO_PIN_HIGH);
    CDD_InverterState.InverterEnabled = TRUE;
}

void CDD_InverterControl_Disable(void) {
    if (!CDD_InverterInitialized) {
        return;
    }
    
    /* Set all PWM to 50% (all off in center-aligned mode) */
    Pwm_Set3PhaseOutput(5000, 5000, 5000);
    
    /* Disable gate driver supply */
    Gpio_WriteChannel(GPIO_PORT_B, 0, GPIO_PIN_LOW);
    CDD_InverterState.InverterEnabled = FALSE;
}

Std_ReturnType CDD_InverterControl_SetVoltageVector(const CDD_InverterCommand* Command) {
    float32 Valpha, Vbeta;
    float32 DutyA, DutyB, DutyC;
    float32 cosTheta, sinTheta;
    
    if (!CDD_InverterInitialized || Command == NULL) {
        return E_NOT_OK;
    }
    
    if (!CDD_InverterState.InverterEnabled) {
        return E_NOT_OK;
    }
    
    /* Park to Clarke transformation (dq to alpha-beta) */
    cosTheta = cosf(Command->ElectricalAngle);
    sinTheta = sinf(Command->ElectricalAngle);
    
    Valpha = Command->Vd * cosTheta - Command->Vq * sinTheta;
    Vbeta  = Command->Vd * sinTheta + Command->Vq * cosTheta;
    
    /* Space Vector PWM */
    CDD_InverterControl_SVPWM(Valpha, Vbeta, &DutyA, &DutyB, &DutyC);
    
    /* Apply PWM */
    Pwm_Set3PhaseOutput(
        (uint16)(DutyA * 10000.0f),
        (uint16)(DutyB * 10000.0f),
        (uint16)(DutyC * 10000.0f)
    );
    
    /* Update status */
    CDD_InverterState.DutyCycle_U = DutyA;
    CDD_InverterState.DutyCycle_V = DutyB;
    CDD_InverterState.DutyCycle_W = DutyC;
    
    return E_OK;
}

void CDD_InverterControl_SVPWM(float32 Valpha, float32 Vbeta, 
                                float32* DutyA, float32* DutyB, float32* DutyC) {
    float32 Vref1, Vref2, Vref3;
    float32 t1, t2, t0;
    uint8_t sector;
    float32 Ts = 1.0f / 20000.0f;  /* Switching period */
    float32 Vdc = 400.0f;  /* DC bus voltage */
    
    /* Determine sector (1-6) */
    Vref1 = Vbeta;
    Vref2 = -0.5f * Vbeta + SQRT3 / 2.0f * Valpha;
    Vref3 = -0.5f * Vbeta - SQRT3 / 2.0f * Valpha;
    
    if (Vref1 > 0) {
        if (Vref2 > 0) sector = 1;
        else if (Vref3 > 0) sector = 2;
        else sector = 3;
    } else {
        if (Vref2 > 0) sector = 6;
        else if (Vref3 > 0) sector = 5;
        else sector = 4;
    }
    
    /* Calculate switching times */
    switch(sector) {
        case 1:
            t1 = (SQRT3 * Ts / Vdc) * (Valpha - ONE_BY_SQRT3 * Vbeta);
            t2 = (SQRT3 * Ts / Vdc) * (TWO_BY_3 * Vbeta);
            break;
        case 2:
            t1 = (SQRT3 * Ts / Vdc) * (Valpha + ONE_BY_SQRT3 * Vbeta);
            t2 = (SQRT3 * Ts / Vdc) * (-Valpha + ONE_BY_SQRT3 * Vbeta);
            break;
        default:
            t1 = 0; t2 = 0;
            break;
    }
    
    t0 = Ts - t1 - t2;
    
    /* Calculate duty cycles */
    switch(sector) {
        case 1:
            *DutyA = (t1 + t2 + t0/2.0f) / Ts;
            *DutyB = (t2 + t0/2.0f) / Ts;
            *DutyC = t0/2.0f / Ts;
            break;
        case 2:
            *DutyA = (t1 + t0/2.0f) / Ts;
            *DutyB = (t1 + t2 + t0/2.0f) / Ts;
            *DutyC = t0/2.0f / Ts;
            break;
        default:
            *DutyA = 0.5f;
            *DutyB = 0.5f;
            *DutyC = 0.5f;
            break;
    }
    
    CDD_InverterState.CurrentSector = (CDD_SVPWM_Sector)(sector - 1);
}

void CDD_InverterControl_GetStatus(CDD_InverterStatus* Status) {
    if (Status != NULL) {
        memcpy(Status, &CDD_InverterState, sizeof(CDD_InverterStatus));
    }
}
