/**
 * @file Dem_Integration.h
 * @brief DEM Integration Header for Heated Seat Component
 */

#ifndef DEM_INTEGRATION_H
#define DEM_INTEGRATION_H

#include "Std_Types.h"

/* Fault status structure */
typedef struct {
    boolean coilLeftFault;          /* Left coil open circuit */
    boolean coilRightFault;         /* Right coil open circuit */
    boolean tempSensorLeftFault;    /* Left temp sensor fault */
    boolean tempSensorRightFault;   /* Right temp sensor fault */
    boolean overheatLeft;           /* Left seat overheat */
    boolean overheatRight;          /* Right seat overheat */
} HeatedSeat_FaultStatus_t;

/**
 * @brief Initialize DEM for heated seat
 */
void Dem_HeatedSeat_Init(void);

/**
 * @brief Monitor left heating coil for faults
 * @param dutyCycle Current PWM duty cycle
 * @param current Measured coil current in mA
 */
void Dem_MonitorCoilLeft(uint8 dutyCycle, uint16 current);

/**
 * @brief Monitor right heating coil for faults
 * @param dutyCycle Current PWM duty cycle
 * @param current Measured coil current in mA
 */
void Dem_MonitorCoilRight(uint8 dutyCycle, uint16 current);

/**
 * @brief Monitor left temperature sensor for faults
 * @param temperature Temperature reading (0=COLD, 1=WARM, 2=HOT, 0xFF=INVALID)
 * @param heatingActive TRUE if heating is active
 */
void Dem_MonitorTempSensorLeft(uint8 temperature, boolean heatingActive);

/**
 * @brief Monitor right temperature sensor for faults
 * @param temperature Temperature reading (0=COLD, 1=WARM, 2=HOT, 0xFF=INVALID)
 * @param heatingActive TRUE if heating is active
 */
void Dem_MonitorTempSensorRight(uint8 temperature, boolean heatingActive);

/**
 * @brief Get fault status for diagnostics
 * @param faultStatus Pointer to fault status structure
 */
void Dem_GetFaultStatus(HeatedSeat_FaultStatus_t *faultStatus);

/**
 * @brief Clear all fault flags (after repair)
 */
void Dem_ClearAllFaults(void);

#endif /* DEM_INTEGRATION_H */
