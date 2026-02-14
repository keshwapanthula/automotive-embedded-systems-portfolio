/**
 * @file Powertrain_ECU.h
 * @brief Main Powertrain ECU Application
 * @details Integrates BMS, Motor Control, Diagnostics, and Communication
 *          Production-quality EV powertrain control system
 */

#ifndef POWERTRAIN_ECU_H
#define POWERTRAIN_ECU_H

#include "../../autosar/Std_Types.h"

/* System Configuration */
#define POWERTRAIN_TASK_PERIOD_MS       (10U)   /* 10ms cycle time */
#define POWERTRAIN_MAX_MOTOR_TORQUE     (400.0f) /* Nm */
#define POWERTRAIN_MAX_MOTOR_SPEED      (12000U) /* RPM */
#define POWERTRAIN_MAX_BATTERY_POWER    (150000.0f) /* W */

/* Vehicle Operating Modes */
typedef enum {
    POWERTRAIN_MODE_OFF = 0,
    POWERTRAIN_MODE_READY,
    POWERTRAIN_MODE_DRIVE,
    POWERTRAIN_MODE_REGEN,
    POWERTRAIN_MODE_FAULT
} Powertrain_ModeType;

/* Powertrain Status */
typedef struct {
    Powertrain_ModeType Mode;
    float32 BatteryVoltage;     /* V */
    float32 BatteryCurrent;     /* A */
    float32 BatterySOC;         /* % */
    sint8 BatteryTemp;          /* °C */
    uint16 MotorSpeed;          /* RPM */
    float32 MotorTorque;        /* Nm */
    sint8 MotorTemp;            /* °C */
    sint8 InverterTemp;         /* °C */
    float32 VehicleSpeed;       /* km/h */
    float32 PowerConsumption;   /* kW */
    float32 RegenPower;         /* kW */
    uint32 FaultCode;
} Powertrain_StatusType;

/* Driver Inputs */
typedef struct {
    float32 AccelPedal;         /* 0-100% */
    float32 BrakePedal;         /* 0-100% */
    sint16 TorqueRequest;       /* Nm */
    uint8 GearPosition;         /* D=1, R=2, N=0 */
    Powertrain_ModeType RequestedMode;
} Powertrain_DriverInputType;

/* Public Functions */
void Powertrain_Init(void);
void Powertrain_MainFunction_10ms(void);
void Powertrain_MainFunction_100ms(void);
void Powertrain_SetDriverInput(const Powertrain_DriverInputType* Input);
const Powertrain_StatusType* Powertrain_GetStatus(void);
void Powertrain_SetMode(Powertrain_ModeType Mode);
void Powertrain_EmergencyShutdown(void);

#endif /* POWERTRAIN_ECU_H */
