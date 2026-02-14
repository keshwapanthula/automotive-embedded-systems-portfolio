/**
 * @file Rte.h
 * @brief AUTOSAR Runtime Environment - Interface Layer
 * @details Provides inter-component communication for Software Components
 */

#ifndef RTE_H
#define RTE_H

#include "../Std_Types.h"

/* BMS Interface */
typedef struct {
    float32 PackVoltage;
    float32 PackCurrent;
    float32 StateOfCharge;
    float32 MaxTemperature;
    boolean SafetyFault;
} Rte_BMS_Status;

/* Motor Interface */
typedef struct {
    float32 TorqueRequest;
    float32 SpeedRequest;
    float32 ActualSpeed;
    float32 Temperature;
} Rte_Motor_Status;

/* Initialize RTE */
void Rte_Start(void);

/* BMS Sender-Receiver Interfaces */
Std_ReturnType Rte_Write_BMS_PackVoltage(float32 voltage);
Std_ReturnType Rte_Write_BMS_PackCurrent(float32 current);
Std_ReturnType Rte_Write_BMS_StateOfCharge(float32 soc);
Std_ReturnType Rte_Read_BMS_Status(Rte_BMS_Status* status);

/* Motor Sender-Receiver Interfaces */
Std_ReturnType Rte_Write_Motor_TorqueRequest(float32 torque);
Std_ReturnType Rte_Write_Motor_Speed(float32 speed);
Std_ReturnType Rte_Read_Motor_Status(Rte_Motor_Status* status);

#endif /* RTE_H */
