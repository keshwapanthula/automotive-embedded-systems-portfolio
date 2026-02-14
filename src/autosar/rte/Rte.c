
















/**
 * @file Rte.c
 * @brief RTE Implementation
 */

#include "Rte.h"
#include <string.h>

static Rte_BMS_Status Rte_BMS_Data;
static Rte_Motor_Status Rte_Motor_Data;
static boolean Rte_Initialized = FALSE;

void Rte_Start(void) {
    memset(&Rte_BMS_Data, 0, sizeof(Rte_BMS_Data));
    memset(&Rte_Motor_Data, 0, sizeof(Rte_Motor_Data));
    Rte_Initialized = TRUE;
}

Std_ReturnType Rte_Write_BMS_PackVoltage(float32 voltage) {
    if (!Rte_Initialized) return E_NOT_OK;
    Rte_BMS_Data.PackVoltage = voltage;
    return E_OK;
}

Std_ReturnType Rte_Write_BMS_PackCurrent(float32 current) {
    if (!Rte_Initialized) return E_NOT_OK;
    Rte_BMS_Data.PackCurrent = current;
    return E_OK;
}

Std_ReturnType Rte_Write_BMS_StateOfCharge(float32 soc) {
    if (!Rte_Initialized) return E_NOT_OK;
    Rte_BMS_Data.StateOfCharge = soc;
    return E_OK;
}

Std_ReturnType Rte_Read_BMS_Status(Rte_BMS_Status* status) {
    if (!Rte_Initialized || status == NULL) return E_NOT_OK;
    memcpy(status, &Rte_BMS_Data, sizeof(Rte_BMS_Status));
    return E_OK;
}

Std_ReturnType Rte_Write_Motor_TorqueRequest(float32 torque) {
    if (!Rte_Initialized) return E_NOT_OK;
    Rte_Motor_Data.TorqueRequest = torque;
    return E_OK;
}

Std_ReturnType Rte_Write_Motor_Speed(float32 speed) {
    if (!Rte_Initialized) return E_NOT_OK;
    Rte_Motor_Data.ActualSpeed = speed;
    return E_OK;
}

Std_ReturnType Rte_Read_Motor_Status(Rte_Motor_Status* status) {
    if (!Rte_Initialized || status == NULL) return E_NOT_OK;
    memcpy(status, &Rte_Motor_Data, sizeof(Rte_Motor_Status));
    return E_OK;
}
