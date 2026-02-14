/**
 * @file BatteryManagement.h
 * @brief Battery Management System Interface
 * @details EV Battery Management Software Component Interface
 * @version 1.0
 * @author Senior Embedded Software Engineer
 * @date 2026
 */

#ifndef BATTERYMANAGEMENT_H
#define BATTERYMANAGEMENT_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Battery Management initialization runnable
 * @return None
 */
void BatteryManagement_Init(void);

/**
 * @brief 10ms periodic monitoring task
 * @return None
 */
void BatteryManagement_MonitoringTask(void);

/**
 * @brief 100ms periodic balancing task
 * @return None
 */
void BatteryManagement_BalancingTask(void);

/**
 * @brief Thermal request handler
 * @return None
 */
void BatteryManagement_ThermalRequestHandler(void);

/**
 * @brief Mode change handler
 * @return None
 */
void BatteryManagement_ModeChangeHandler(void);

/**
 * @brief Diagnostic handler
 * @return None
 */
void BatteryManagement_DiagnosticHandler(void);

#endif /* BATTERYMANAGEMENT_H */