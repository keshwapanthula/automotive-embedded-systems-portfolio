/**
 * @file Powertrain_ECU.c
 * @brief Powertrain ECU Implementation
 */

#include "Powertrain_ECU.h"
#include "BMS_Controller.h"
#include "Motor_Controller.h"
#include "../../autosar/bsw/com/Com.h"
#include "../../autosar/bsw/dcm/Dcm.h"
#include <string.h>

/* Module State */
static Powertrain_StatusType Powertrain_Status;
static Powertrain_DriverInputType Powertrain_DriverInput;
static boolean Powertrain_Initialized = FALSE;

void Powertrain_Init(void) {
    /* Initialize status */
    memset(&Powertrain_Status, 0, sizeof(Powertrain_Status));
    Powertrain_Status.Mode = POWERTRAIN_MODE_OFF;
    
    /* Initialize driver inputs */
    memset(&Powertrain_DriverInput, 0, sizeof(Powertrain_DriverInput));
    
    /* Initialize submodules */
    BMS_Init();
    Motor_Init();
    
    Powertrain_Initialized = TRUE;
}

void Powertrain_MainFunction_10ms(void) {
    BMS_StatusType bmsStatus;
    Motor_StatusType motorStatus;
    Motor_CommandType motorCommand;
    float32 requestedTorque;
    float32 maxAvailableTorque;
    
    if (!Powertrain_Initialized) {
        return;
    }
    
    /* Read BMS status */
    BMS_MainFunction();
    BMS_GetStatus(&bmsStatus);
    
    /* Update powertrain status from BMS */
    Powertrain_Status.BatteryVoltage = bmsStatus.PackVoltage;
    Powertrain_Status.BatteryCurrent = bmsStatus.PackCurrent;
    Powertrain_Status.BatterySOC = bmsStatus.StateOfCharge;
    Powertrain_Status.BatteryTemp = bmsStatus.MaxCellTemp;
    
    /* Check for BMS faults */
    if (bmsStatus.FaultFlags != 0) {
        Powertrain_Status.Mode = POWERTRAIN_MODE_FAULT;
        Powertrain_Status.FaultCode = bmsStatus.FaultFlags;
        Powertrain_EmergencyShutdown();
        return;
    }
    
    /* Mode-based control */
    switch (Powertrain_Status.Mode) {
        case POWERTRAIN_MODE_OFF:
            /* Motor disabled */
            motorCommand.TorqueRequest = 0.0f;
            motorCommand.SpeedLimit = 0;
            motorCommand.EnableMotor = FALSE;
            break;
            
        case POWERTRAIN_MODE_READY:
            /* Motor enabled but no torque */
            motorCommand.TorqueRequest = 0.0f;
            motorCommand.SpeedLimit = POWERTRAIN_MAX_MOTOR_SPEED;
            motorCommand.EnableMotor = TRUE;
            break;
            
        case POWERTRAIN_MODE_DRIVE:
            /* Calculate requested torque from pedal */
            requestedTorque = (Powertrain_DriverInput.AccelPedal / 100.0f) * POWERTRAIN_MAX_MOTOR_TORQUE;
            
            /* Apply brake if brake pedal pressed */
            if (Powertrain_DriverInput.BrakePedal > 5.0f) {
                requestedTorque = 0.0f;
            }
            
            /* Limit based on battery power */
            maxAvailableTorque = BMS_GetMaxDischargePower() / (Powertrain_Status.BatteryVoltage);
            if (requestedTorque > maxAvailableTorque) {
                requestedTorque = maxAvailableTorque;
            }
            
            motorCommand.TorqueRequest = requestedTorque;
            motorCommand.SpeedLimit = POWERTRAIN_MAX_MOTOR_SPEED;
            motorCommand.EnableMotor = TRUE;
            break;
            
        case POWERTRAIN_MODE_REGEN:
            /* Regenerative braking */
            requestedTorque = -(Powertrain_DriverInput.BrakePedal / 100.0f) * (POWERTRAIN_MAX_MOTOR_TORQUE * 0.3f);
            
            /* Limit based on battery charge power */
            maxAvailableTorque = BMS_GetMaxChargePower() / Powertrain_Status.BatteryVoltage;
            if (-requestedTorque > maxAvailableTorque) {
                requestedTorque = -maxAvailableTorque;
            }
            
            motorCommand.TorqueRequest = requestedTorque;
            motorCommand.SpeedLimit = POWERTRAIN_MAX_MOTOR_SPEED;
            motorCommand.EnableMotor = TRUE;
            
            Powertrain_Status.RegenPower = -requestedTorque * Powertrain_Status.MotorSpeed * 0.10472f / 1000.0f;
            break;
            
        case POWERTRAIN_MODE_FAULT:
        default:
            motorCommand.TorqueRequest = 0.0f;
            motorCommand.SpeedLimit = 0;
            motorCommand.EnableMotor = FALSE;
            break;
    }
    
    /* Send command to motor controller */
    Motor_SetCommand(&motorCommand);
    Motor_MainFunction();
    
    /* Read motor status */
    Motor_GetStatus(&motorStatus);
    Powertrain_Status.MotorSpeed = motorStatus.ActualSpeed;
    Powertrain_Status.MotorTorque = motorStatus.ActualTorque;
    Powertrain_Status.MotorTemp = motorStatus.Temperature;
    Powertrain_Status.InverterTemp = motorStatus.InverterTemp;
    
    /* Calculate vehicle speed (assuming final drive ratio) */
    Powertrain_Status.VehicleSpeed = (float32)Powertrain_Status.MotorSpeed * 0.035f;
    
    /* Calculate power consumption */
    Powertrain_Status.PowerConsumption = 
        Powertrain_Status.BatteryVoltage * Powertrain_Status.BatteryCurrent / 1000.0f;
    
    /* Check motor faults */
    if (motorStatus.FaultFlags != 0) {
        Powertrain_Status.Mode = POWERTRAIN_MODE_FAULT;
        Powertrain_Status.FaultCode |= (motorStatus.FaultFlags << 16);
    }
}

void Powertrain_MainFunction_100ms(void) {
    uint16 tempU16;
    sint16 tempS16;
    uint8 tempU8;
    
    if (!Powertrain_Initialized) {
        return;
    }
    
    /* Transmit status via COM */
    tempU16 = (uint16)(Powertrain_Status.BatteryVoltage * 100.0f);
    Com_SendSignal(COM_SIG_BATTERY_VOLTAGE, &tempU16);
    
    tempS16 = (sint16)(Powertrain_Status.BatteryCurrent * 10.0f);
    Com_SendSignal(COM_SIG_BATTERY_CURRENT, &tempS16);
    
    tempU8 = (uint8)(Powertrain_Status.BatterySOC * 2.0f);
    Com_SendSignal(COM_SIG_BATTERY_SOC, &tempU8);
    
    tempU16 = Powertrain_Status.MotorSpeed;
    Com_SendSignal(COM_SIG_MOTOR_SPEED, &tempU16);
    
    tempS16 = (sint16)(Powertrain_Status.MotorTorque * 10.0f);
    Com_SendSignal(COM_SIG_MOTOR_TORQUE, &tempS16);
    
    tempU16 = (uint16)(Powertrain_Status.VehicleSpeed * 100.0f);
    Com_SendSignal(COM_SIG_VEHICLE_SPEED, &tempU16);
    
    /* Receive commands */
    Com_ReceiveSignal(COM_SIG_ACCEL_PEDAL, &tempU8);
    Powertrain_DriverInput.AccelPedal = (float32)tempU8 * 0.5f;
    
    Com_ReceiveSignal(COM_SIG_BRAKE_PEDAL, &tempU8);
    Powertrain_DriverInput.BrakePedal = (float32)tempU8 * 0.5f;
}

void Powertrain_SetDriverInput(const Powertrain_DriverInputType* Input) {
    if (Input != NULL) {
        memcpy(&Powertrain_DriverInput, Input, sizeof(Powertrain_DriverInputType));
    }
}

const Powertrain_StatusType* Powertrain_GetStatus(void) {
    return &Powertrain_Status;
}

void Powertrain_SetMode(Powertrain_ModeType Mode) {
    Powertrain_StatusType prevMode = Powertrain_Status.Mode;
    
    /* Validate mode transition */
    switch (Mode) {
        case POWERTRAIN_MODE_READY:
            if (prevMode == POWERTRAIN_MODE_OFF || prevMode == POWERTRAIN_MODE_DRIVE) {
                Powertrain_Status.Mode = Mode;
            }
            break;
            
        case POWERTRAIN_MODE_DRIVE:
            if (prevMode == POWERTRAIN_MODE_READY) {
                Powertrain_Status.Mode = Mode;
            }
            break;
            
        case POWERTRAIN_MODE_OFF:
            Powertrain_Status.Mode = Mode;
            break;
            
        default:
            break;
    }
}

void Powertrain_EmergencyShutdown(void) {
    Motor_CommandType shutdownCmd;
    
    /* Disable motor immediately */
    shutdownCmd.TorqueRequest = 0.0f;
    shutdownCmd.SpeedLimit = 0;
    shutdownCmd.EnableMotor = FALSE;
    
    Motor_SetCommand(&shutdownCmd);
    
    /* Disconnect battery */
    BMS_DisconnectContactors();
    
    Powertrain_Status.Mode = POWERTRAIN_MODE_FAULT;
}
