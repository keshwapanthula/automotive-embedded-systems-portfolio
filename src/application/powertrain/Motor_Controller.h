/**
 * @file Motor_Controller.h
 * @brief PMSM Motor Controller for EV
 */

#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include "../../autosar/Std_Types.h"

#define MOTOR_MAX_TORQUE        (400.0f)  /* Nm */
#define MOTOR_MAX_SPEED         (12000U)  /* RPM */
#define MOTOR_POLE_PAIRS        (4U)

#define MOTOR_FAULT_NONE                (0x0000U)
#define MOTOR_FAULT_OVERCURRENT         (0x0001U)
#define MOTOR_FAULT_OVERSPEED           (0x0002U)
#define MOTOR_FAULT_OVERTEMP            (0x0004U)
#define MOTOR_FAULT_INVERTER_FAULT      (0x0008U)
#define MOTOR_FAULT_RESOLVER_FAULT      (0x0010U)

typedef struct {
    float32 TorqueRequest;      /* Nm */
    uint16 SpeedLimit;          /* RPM */
    boolean EnableMotor;
} Motor_CommandType;

typedef struct {
    uint16 ActualSpeed;         /* RPM */
    float32 ActualTorque;       /* Nm */
    float32 Iq_Current;         /* A */
    float32 Id_Current;         /* A */
    sint8 Temperature;          /* °C */
    sint8 InverterTemp;         /* °C */
    uint16 FaultFlags;
} Motor_StatusType;

void Motor_Init(void);
void Motor_MainFunction(void);
void Motor_SetCommand(const Motor_CommandType* Command);
void Motor_GetStatus(Motor_StatusType* Status);
void Motor_FOC_Control(float32 TorqueCmd);

#endif /* MOTOR_CONTROLLER_H */
