/**
 * @file Motor_Controller.c
 * @brief Field-Oriented Control (FOC) for PMSM
 */

#include "Motor_Controller.h"
#include <string.h>
#include <math.h>

static Motor_CommandType Motor_Command;
static Motor_StatusType Motor_Status;

void Motor_Init(void) {
    memset(&Motor_Command, 0, sizeof(Motor_Command));
    memset(&Motor_Status, 0, sizeof(Motor_Status));
    Motor_Status.Temperature = 25;
    Motor_Status.InverterTemp = 30;
}

void Motor_MainFunction(void) {
    /* Safety checks */
    Motor_Status.FaultFlags = MOTOR_FAULT_NONE;
    
    if (Motor_Status.ActualSpeed > MOTOR_MAX_SPEED) {
        Motor_Status.FaultFlags |= MOTOR_FAULT_OVERSPEED;
        Motor_Command.EnableMotor = FALSE;
    }
    
    if (Motor_Status.Temperature > 150) {
        Motor_Status.FaultFlags |= MOTOR_FAULT_OVERTEMP;
        Motor_Command.EnableMotor = FALSE;
    }
    
    if (Motor_Status.InverterTemp > 90) {
        Motor_Status.FaultFlags |= MOTOR_FAULT_INVERTER_FAULT;
        Motor_Command.EnableMotor = FALSE;
    }
    
    /* Execute motor control */
    if (Motor_Command.EnableMotor && Motor_Status.FaultFlags == MOTOR_FAULT_NONE) {
        Motor_FOC_Control(Motor_Command.TorqueRequest);
    } else {
        Motor_Status.ActualTorque = 0.0f;
        Motor_Status.Iq_Current = 0.0f;
        Motor_Status.Id_Current = 0.0f;
    }
}

void Motor_SetCommand(const Motor_CommandType* Command) {
    if (Command != NULL) {
        memcpy(&Motor_Command, Command, sizeof(Motor_CommandType));
    }
}

void Motor_GetStatus(Motor_StatusType* Status) {
    if (Status != NULL) {
        memcpy(Status, &Motor_Status, sizeof(Motor_StatusType));
    }
}

void Motor_FOC_Control(float32 TorqueCmd) {
    /* Simplified Field-Oriented Control */
    float32 Kt = 0.8f; /* Torque constant Nm/A */
    
    /* Torque to Iq current conversion */
    Motor_Status.Iq_Current = TorqueCmd / Kt;
    Motor_Status.Id_Current = 0.0f; /* Zero d-axis for MTPA */
    
    /* Simulate motor response */
    Motor_Status.ActualTorque = TorqueCmd * 0.95f; /* 95% efficiency */
    
    /* Simulate speed increase based on torque */
    if (Motor_Status.ActualTorque > 0.0f) {
        Motor_Status.ActualSpeed += (uint16)(Motor_Status.ActualTorque * 0.5f);
        if (Motor_Status.ActualSpeed > Motor_Command.SpeedLimit) {
            Motor_Status.ActualSpeed = Motor_Command.SpeedLimit;
        }
    }
    
    /* Check overcurrent */
    if (fabs(Motor_Status.Iq_Current) > 500.0f) {
        Motor_Status.FaultFlags |= MOTOR_FAULT_OVERCURRENT;
    }
}
