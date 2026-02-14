/**
 * @file BMS_Controller.h
 * @brief Battery Management System Controller
 * @details Production-grade BMS for EV powertrain
 */

#ifndef BMS_CONTROLLER_H
#define BMS_CONTROLLER_H

#include "../../autosar/Std_Types.h"

/* Configuration */
#define BMS_NUM_CELLS               (96U)    /* 96S battery pack */
#define BMS_NUM_TEMP_SENSORS        (24U)
#define BMS_NOMINAL_CELL_VOLTAGE    (3.7f)   /* V */
#define BMS_MAX_CELL_VOLTAGE        (4.2f)   /* V */
#define BMS_MIN_CELL_VOLTAGE        (2.5f)   /* V */
#define BMS_PACK_CAPACITY           (75.0f)  /* kWh */

/* Fault Flags */
#define BMS_FAULT_NONE                  (0x00000000U)
#define BMS_FAULT_OVERVOLTAGE           (0x00000001U)
#define BMS_FAULT_UNDERVOLTAGE          (0x00000002U)
#define BMS_FAULT_OVERCURRENT_CHARGE    (0x00000004U)
#define BMS_FAULT_OVERCURRENT_DISCHARGE (0x00000008U)
#define BMS_FAULT_OVERTEMP              (0x00000010U)
#define BMS_FAULT_UNDERTEMP             (0x00000020U)
#define BMS_FAULT_CELL_IMBALANCE        (0x00000040U)
#define BMS_FAULT_CONTACTOR_WELD        (0x00000080U)
#define BMS_FAULT_INSULATION            (0x00000100U)

typedef struct {
    float32 PackVoltage;        /* V */
    float32 PackCurrent;        /* A (+ discharge, - charge) */
    float32 StateOfCharge;      /* % */
    float32 StateOfHealth;      /* % */
    float32 MaxCellVoltage;     /* V */
    float32 MinCellVoltage;     /* V */
    sint8 MaxCellTemp;          /* °C */
    sint8 MinCellTemp;          /* °C */
    float32 AvailableEnergy;    /* kWh */
    boolean ContactorsConnected;
    uint32 FaultFlags;
} BMS_StatusType;

typedef struct {
    float32 CellVoltages[BMS_NUM_CELLS];
    sint8 CellTemps[BMS_NUM_TEMP_SENSORS];
} BMS_CellDataType;

/* Public Functions */
void BMS_Init(void);
void BMS_MainFunction(void);
void BMS_GetStatus(BMS_StatusType* Status);
void BMS_GetCellData(BMS_CellDataType* CellData);
float32 BMS_GetMaxDischargePower(void);
float32 BMS_GetMaxChargePower(void);
void BMS_ConnectContactors(void);
void BMS_DisconnectContactors(void);
float32 BMS_EstimateSOC(void);
void BMS_BalanceCells(void);

#endif /* BMS_CONTROLLER_H */
