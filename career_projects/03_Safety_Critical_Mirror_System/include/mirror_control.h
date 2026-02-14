/**
 * @file mirror_control.h
 * @brief Mirror Control Module Header
 * @version 4.0
 * @date 2025
 * 
 * Gentex Corporation - Mirror Control Interface
 */

#ifndef MIRROR_CONTROL_H
#define MIRROR_CONTROL_H

#include "Std_Types.h"
#include "safety_critical_mirror.h"

/* Function prototypes */
mirror_result_t MirrorControl_Initialize(void);
dimming_level_t MirrorControl_CalculateDimming(uint32 ambient_light_lux, boolean headlight_detected);
mirror_position_t MirrorControl_CalculatePosition(boolean* driver_settings, uint8 vehicle_state);
boolean MirrorControl_ValidateCommand_ChannelA(dimming_level_t dimming, mirror_position_t position);
boolean MirrorControl_ValidateCommand_ChannelB(dimming_level_t dimming, mirror_position_t position);
mirror_result_t MirrorControl_SetDimmingLevel(dimming_level_t level);
mirror_result_t MirrorControl_SetPosition(mirror_position_t position);
void MirrorControl_VerifyCommandExecution(dimming_level_t dimming, mirror_position_t position);
dimming_level_t MirrorControl_CalculateSafeDimming(uint32 ambient_light_lux);
void MirrorControl_LockPosition(void);
void MirrorControl_SetEmergencyDimming(dimming_level_t level);
void MirrorControl_DisableActuators(void);
void MirrorControl_SetSafeConfiguration(void);
boolean MirrorControl_TestDimmingActuator(void);
boolean MirrorControl_TestPositionActuator(void);
uint16 MirrorControl_GetAverageResponseTime(void);

#endif /* MIRROR_CONTROL_H */