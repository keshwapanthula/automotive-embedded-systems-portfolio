/**
 * @file battery_management_system.h
 * @brief Battery Management System Header
 * @version 3.0
 * @date 2025
 * 
 * Ford Motor Corporation Battery Management System
 */

#ifndef BATTERY_MANAGEMENT_SYSTEM_H
#define BATTERY_MANAGEMENT_SYSTEM_H

#include "Std_Types.h"

/* BMS return codes */
typedef enum {
    BMS_OK = 0,
    BMS_ERROR_INIT,
    BMS_ERROR_CELL_VOLTAGE,
    BMS_ERROR_TEMPERATURE,
    BMS_ERROR_CURRENT,
    BMS_ERROR_BALANCING,
    BMS_ERROR_COMMUNICATION
} bms_result_t;

/* BMS states */
typedef enum {
    BMS_STATE_INIT = 0,
    BMS_STATE_STANDBY,
    BMS_STATE_ACTIVE,
    BMS_STATE_CHARGING,
    BMS_STATE_BALANCING,
    BMS_STATE_FAULT,
    BMS_STATE_EMERGENCY
} bms_state_t;

/* Battery data structure */
typedef struct {
    uint16 pack_voltage_mv;
    sint16 pack_current_ma;
    sint8 pack_temperature_c;
    uint8 state_of_charge_percent;
    uint8 state_of_health_percent;
    boolean safety_status;
} battery_data_t;

/* Cell data structure */
typedef struct {
    uint16 voltage_mv;
    sint8 temperature_c;
    boolean balancing_active;
    boolean fault_detected;
} cell_data_t;

/* Function prototypes */
bms_result_t BMS_Initialize(void);
void BMS_Main(void);
bms_state_t BMS_GetState(void);
bms_result_t BMS_GetBatteryData(battery_data_t* data);
bms_result_t BMS_GetCellData(uint8 cell_id, cell_data_t* data);
bms_result_t BMS_StartBalancing(void);
bms_result_t BMS_StopBalancing(void);
boolean BMS_IsChargeAllowed(void);
boolean BMS_IsDischargeAllowed(void);
void BMS_EmergencyShutdown(void);
uint16 BMS_CalculateSOC(void);

#endif /* BATTERY_MANAGEMENT_SYSTEM_H */