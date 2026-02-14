/**
 * @file ev_powertrain_control.h
 * @brief Electric Vehicle Powertrain Control Header
 * @version 3.0
 * @date 2025
 * 
 * Ford Motor Corporation EV Powertrain Control System
 */

#ifndef EV_POWERTRAIN_CONTROL_H
#define EV_POWERTRAIN_CONTROL_H

#include "Std_Types.h"

/* System states */
typedef enum {
    EV_STATE_INIT = 0,
    EV_STATE_READY,
    EV_STATE_DRIVE,
    EV_STATE_REGENERATIVE_BRAKING,
    EV_STATE_CHARGING,
    EV_STATE_FAULT,
    EV_STATE_SHUTDOWN
} ev_system_state_t;

/* Function return codes */
typedef enum {
    EV_OK = 0,
    EV_ERROR_INIT,
    EV_ERROR_BMS,
    EV_ERROR_MOTOR,
    EV_ERROR_THERMAL,
    EV_ERROR_CAN_COMM
} ev_result_t;

/* Function prototypes */
ev_result_t EVPowertrain_Initialize(void);
void EVPowertrain_Main(void);
ev_system_state_t EVPowertrain_GetState(void);
ev_result_t EVPowertrain_SetTorqueRequest(sint16 torque_nm);
ev_result_t EVPowertrain_SetRegenerativeBraking(uint8 regen_level);
void EVPowertrain_EmergencyShutdown(void);
boolean EVPowertrain_IsChargingAllowed(void);

#endif /* EV_POWERTRAIN_CONTROL_H */