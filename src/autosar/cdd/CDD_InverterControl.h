/**
 * @file CDD_InverterControl.h
 * @brief Complex Device Driver for 3-Phase Motor Inverter
 * @details Low-level PWM control for IGBT gate drivers
 */

#ifndef CDD_INVERTER_CONTROL_H
#define CDD_INVERTER_CONTROL_H

#include "../../Std_Types.h"

/* SVPWM Sector */
typedef enum {
    SVPWM_SECTOR_1 = 0,
    SVPWM_SECTOR_2,
    SVPWM_SECTOR_3,
    SVPWM_SECTOR_4,
    SVPWM_SECTOR_5,
    SVPWM_SECTOR_6
} CDD_SVPWM_Sector;

/* Inverter Command */
typedef struct {
    float32 Vd;  /* d-axis voltage */
    float32 Vq;  /* q-axis voltage */
    float32 ElectricalAngle;  /* Rotor position */
} CDD_InverterCommand;

/* Inverter Status */
typedef struct {
    float32 DutyCycle_U;
    float32 DutyCycle_V;
    float32 DutyCycle_W;
    float32 ModulationIndex;
    CDD_SVPWM_Sector CurrentSector;
    boolean InverterEnabled;
    uint32 SwitchingFrequency;
} CDD_InverterStatus;

/* Public Functions */
void CDD_InverterControl_Init(void);
void CDD_InverterControl_MainFunction(void);
void CDD_InverterControl_Enable(void);
void CDD_InverterControl_Disable(void);
Std_ReturnType CDD_InverterControl_SetVoltageVector(const CDD_InverterCommand* Command);
void CDD_InverterControl_GetStatus(CDD_InverterStatus* Status);

/* SVPWM Algorithm */
void CDD_InverterControl_SVPWM(float32 Valpha, float32 Vbeta, 
                                float32* DutyA, float32* DutyB, float32* DutyC);

#endif /* CDD_INVERTER_CONTROL_H */
