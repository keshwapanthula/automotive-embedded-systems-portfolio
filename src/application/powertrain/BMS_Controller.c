/**
 * @file BMS_Controller.c
 * @brief BMS Implementation with SOC estimation and cell balancing
 */

#include "BMS_Controller.h"
#include <string.h>

static BMS_StatusType BMS_Status;
static BMS_CellDataType BMS_CellData;
static float32 BMS_TotalCapacity_Ah = 200.0f;
static float32 BMS_RemainingCapacity_Ah = 180.0f;

void BMS_Init(void) {
    uint8 i;
    
    memset(&BMS_Status, 0, sizeof(BMS_Status));
    memset(&BMS_CellData, 0, sizeof(BMS_CellData));
    
    /* Initialize cell voltages to nominal */
    for (i = 0; i < BMS_NUM_CELLS; i++) {
        BMS_CellData.CellVoltages[i] = BMS_NOMINAL_CELL_VOLTAGE;
    }
    
    /* Initialize temperatures */
    for (i = 0; i < BMS_NUM_TEMP_SENSORS; i++) {
        BMS_CellData.CellTemps[i] = 25; /* 25°C */
    }
    
    BMS_Status.PackVoltage = BMS_NOMINAL_CELL_VOLTAGE * BMS_NUM_CELLS;
    BMS_Status.StateOfCharge = 90.0f;
    BMS_Status.StateOfHealth = 98.0f;
    BMS_Status.ContactorsConnected = FALSE;
}

void BMS_MainFunction(void) {
    uint8 i;
    float32 totalVoltage = 0.0f;
    float32 maxVoltage = 0.0f;
    float32 minVoltage = 5.0f;
    sint8 maxTemp = -40;
    sint8 minTemp = 100;
    
    /* Read cell voltages (simulated) */
    for (i = 0; i < BMS_NUM_CELLS; i++) {
        totalVoltage += BMS_CellData.CellVoltages[i];
        
        if (BMS_CellData.CellVoltages[i] > maxVoltage) {
            maxVoltage = BMS_CellData.CellVoltages[i];
        }
        if (BMS_CellData.CellVoltages[i] < minVoltage) {
            minVoltage = BMS_CellData.CellVoltages[i];
        }
    }
    
    /* Read temperatures */
    for (i = 0; i < BMS_NUM_TEMP_SENSORS; i++) {
        if (BMS_CellData.CellTemps[i] > maxTemp) {
            maxTemp = BMS_CellData.CellTemps[i];
        }
        if (BMS_CellData.CellTemps[i] < minTemp) {
            minTemp = BMS_CellData.CellTemps[i];
        }
    }
    
    /* Update status */
    BMS_Status.PackVoltage = totalVoltage;
    BMS_Status.MaxCellVoltage = maxVoltage;
    BMS_Status.MinCellVoltage = minVoltage;
    BMS_Status.MaxCellTemp = maxTemp;
    BMS_Status.MinCellTemp = minTemp;
    
    /* Estimate SOC */
    BMS_Status.StateOfCharge = BMS_EstimateSOC();
    BMS_Status.AvailableEnergy = (BMS_Status.StateOfCharge / 100.0f) * BMS_PACK_CAPACITY;
    
    /* Check faults */
    BMS_Status.FaultFlags = BMS_FAULT_NONE;
    
    if (maxVoltage > BMS_MAX_CELL_VOLTAGE) {
        BMS_Status.FaultFlags |= BMS_FAULT_OVERVOLTAGE;
    }
    if (minVoltage < BMS_MIN_CELL_VOLTAGE) {
        BMS_Status.FaultFlags |= BMS_FAULT_UNDERVOLTAGE;
    }
    if (maxTemp > 60) {
        BMS_Status.FaultFlags |= BMS_FAULT_OVERTEMP;
    }
    if (minTemp < -20) {
        BMS_Status.FaultFlags |= BMS_FAULT_UNDERTEMP;
    }
    if ((maxVoltage - minVoltage) > 0.1f) {
        BMS_Status.FaultFlags |= BMS_FAULT_CELL_IMBALANCE;
        BMS_BalanceCells();
    }
    
    /* Disconnect contactors on fault */
    if (BMS_Status.FaultFlags != BMS_FAULT_NONE) {
        BMS_DisconnectContactors();
    }
}

void BMS_GetStatus(BMS_StatusType* Status) {
    if (Status != NULL) {
        memcpy(Status, &BMS_Status, sizeof(BMS_StatusType));
    }
}

void BMS_GetCellData(BMS_CellDataType* CellData) {
    if (CellData != NULL) {
        memcpy(CellData, &BMS_CellData, sizeof(BMS_CellDataType));
    }
}

float32 BMS_GetMaxDischargePower(void) {
    float32 maxCurrent = 400.0f; /* 400A max discharge */
    float32 tempDerate = 1.0f;
    float32 socDerate = 1.0f;
    
    /* Temperature derating */
    if (BMS_Status.MaxCellTemp > 45) {
        tempDerate = 0.8f;
    }
    if (BMS_Status.MaxCellTemp > 55) {
        tempDerate = 0.5f;
    }
    
    /* SOC derating */
    if (BMS_Status.StateOfCharge < 20.0f) {
        socDerate = 0.7f;
    }
    if (BMS_Status.StateOfCharge < 10.0f) {
        socDerate = 0.3f;
    }
    
    return BMS_Status.PackVoltage * maxCurrent * tempDerate * socDerate;
}

float32 BMS_GetMaxChargePower(void) {
    float32 maxCurrent = 200.0f; /* 200A max charge */
    float32 tempDerate = 1.0f;
    float32 socDerate = 1.0f;
    
    /* Temperature derating */
    if (BMS_Status.MaxCellTemp > 40) {
        tempDerate = 0.7f;
    }
    
    /* SOC derating */
    if (BMS_Status.StateOfCharge > 90.0f) {
        socDerate = 0.5f;
    }
    if (BMS_Status.StateOfCharge > 95.0f) {
        socDerate = 0.2f;
    }
    
    return BMS_Status.PackVoltage * maxCurrent * tempDerate * socDerate;
}

void BMS_ConnectContactors(void) {
    /* In production: Control physical contactors via GPIO */
    BMS_Status.ContactorsConnected = TRUE;
}

void BMS_DisconnectContactors(void) {
    BMS_Status.ContactorsConnected = FALSE;
}

float32 BMS_EstimateSOC(void) {
    /* Coulomb counting method */
    float32 soc = (BMS_RemainingCapacity_Ah / BMS_TotalCapacity_Ah) * 100.0f;
    
    /* Clamp to 0-100% */
    if (soc > 100.0f) soc = 100.0f;
    if (soc < 0.0f) soc = 0.0f;
    
    return soc;
}

void BMS_BalanceCells(void) {
    /* Active cell balancing logic */
    /* In production: Control balancing FETs */
}
