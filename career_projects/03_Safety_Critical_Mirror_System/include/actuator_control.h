/**
 * @file actuator_control.h
 * @brief Actuator Control Module Header
 * @version 4.0
 * @date 2025
 * 
 * Gentex Corporation - Actuator Control Interface
 */

#ifndef ACTUATOR_CONTROL_H
#define ACTUATOR_CONTROL_H

#include "Std_Types.h"
#include "safety_critical_mirror.h"

/* Function prototypes */
mirror_result_t ActuatorControl_Initialize(void);
mirror_result_t ActuatorControl_SetDimming(dimming_level_t level);
mirror_result_t ActuatorControl_SetPosition(mirror_position_t position);
boolean ActuatorControl_TestDimmingActuator(void);
boolean ActuatorControl_TestPositionActuator(void);
void ActuatorControl_DisableAll(void);
void ActuatorControl_SetSafeState(void);

#endif /* ACTUATOR_CONTROL_H */