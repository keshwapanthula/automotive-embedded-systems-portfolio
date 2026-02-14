/**
 * @file Can_Cfg.h
 * @brief AUTOSAR CAN Configuration Header
 * @version 4.3.1
 * @date 2025
 * 
 * Vector DaVinci generated CAN configuration
 */

#ifndef CAN_CFG_H
#define CAN_CFG_H

#include "Std_Types.h"
#include "Can.h"

/* CAN Configuration Constants */
#define CAN_DEV_ERROR_DETECT        STD_ON
#define CAN_VERSION_INFO_API        STD_ON
#define CAN_MULTIPLEXED_TRANSMISSION STD_OFF
#define CAN_TIMEOUT_DETECTION       STD_ON
#define CAN_HW_TRANSMIT_CANCELLATION STD_ON

/* CAN Controller Configuration */
#define CAN_CONTROLLER_0            0U
#define CAN_CONTROLLER_1            1U
#define CAN_MAX_CONTROLLERS         2U

/* External configuration data */
extern const Can_HwObjectConfigType Can_HwObjectConfig[];

#endif /* CAN_CFG_H */