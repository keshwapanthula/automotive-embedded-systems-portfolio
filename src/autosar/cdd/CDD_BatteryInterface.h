/**
 * @file CDD_BatteryInterface.h
 * @brief Complex Device Driver for High-Voltage Battery Pack
 * @details Direct hardware interface for battery contactors, isolation monitoring
 *          Bypasses some AUTOSAR layers for time-critical safety functions
 */

#ifndef CDD_BATTERY_INTERFACE_H
#define CDD_BATTERY_INTERFACE_H

#include "../../Std_Types.h"

/* Contactor States */
typedef enum {
    CDD_CONTACTOR_OPEN = 0,
    CDD_CONTACTOR_CLOSED,
    CDD_CONTACTOR_PRECHARGE,
    CDD_CONTACTOR_WELDED
} CDD_ContactorState;

/* Isolation Resistance */
typedef struct {
    uint32 ResistancePositive_kOhm;
    uint32 ResistanceNegative_kOhm;
    boolean IsolationFault;
} CDD_IsolationStatus;

/* Battery Interface Status */
typedef struct {
    CDD_ContactorState PrechargeContactor;
    CDD_ContactorState PositiveContactor;
    CDD_ContactorState NegativeContactor;
    float32 PrechargeVoltage;
    boolean PrechargeComplete;
    CDD_IsolationStatus Isolation;
    uint32 ContactorSwitchCount;
} CDD_BatteryInterfaceStatus;

/* Public Functions */
void CDD_BatteryInterface_Init(void);
void CDD_BatteryInterface_MainFunction(void);

/* Contactor Control */
Std_ReturnType CDD_BatteryInterface_StartPrecharge(void);
Std_ReturnType CDD_BatteryInterface_CloseMainContactors(void);
Std_ReturnType CDD_BatteryInterface_OpenAllContactors(void);
Std_ReturnType CDD_BatteryInterface_EmergencyDisconnect(void);

/* Status & Diagnostics */
void CDD_BatteryInterface_GetStatus(CDD_BatteryInterfaceStatus* Status);
boolean CDD_BatteryInterface_CheckContactorWeld(void);
boolean CDD_BatteryInterface_CheckIsolation(void);

#endif /* CDD_BATTERY_INTERFACE_H */
