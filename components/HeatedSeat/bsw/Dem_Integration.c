/**
 * @file Dem_Integration.c
 * @brief DEM (Diagnostic Event Manager) Integration for Heated Seat
 * @details Fault detection and diagnostic trouble code (DTC) management
 * 
 * DTCs Implemented:
 * - 0xC10001: Left heating coil open circuit
 * - 0xC10002: Right heating coil open circuit
 * - 0xC10003: Left temperature sensor fault
 * - 0xC10004: Right temperature sensor fault
 * - 0xC10005: Overheat protection triggered
 */

#include "Dem.h"
#include "Dem_Integration.h"

/* DEM Event IDs */
#define DEM_EVENT_COIL_LEFT_FAULT           1U
#define DEM_EVENT_COIL_RIGHT_FAULT          2U
#define DEM_EVENT_TEMP_SENSOR_LEFT_FAULT    3U
#define DEM_EVENT_TEMP_SENSOR_RIGHT_FAULT   4U
#define DEM_EVENT_OVERHEAT_LEFT             5U
#define DEM_EVENT_OVERHEAT_RIGHT            6U

/* Fault detection thresholds */
#define TEMP_OVERHEAT_THRESHOLD             2U  /* HOT */
#define TEMP_SENSOR_INVALID_COUNT           5U  /* 5 consecutive invalid readings */
#define COIL_CURRENT_MIN                    100U /* mA */

/* Fault debounce counters */
static uint8 tempSensorLeftFaultCount = 0U;
static uint8 tempSensorRightFaultCount = 0U;
static uint8 overheatLeftCount = 0U;
static uint8 overheatRightCount = 0U;

/* Fault status flags */
static boolean coilLeftFault = FALSE;
static boolean coilRightFault = FALSE;
static boolean tempSensorLeftFault = FALSE;
static boolean tempSensorRightFault = FALSE;
static boolean overheatLeft = FALSE;
static boolean overheatRight = FALSE;

/**
 * @brief Initialize DEM for heated seat
 */
void Dem_HeatedSeat_Init(void)
{
    /* Clear all fault counters */
    tempSensorLeftFaultCount = 0U;
    tempSensorRightFaultCount = 0U;
    overheatLeftCount = 0U;
    overheatRightCount = 0U;
    
    /* Clear fault flags */
    coilLeftFault = FALSE;
    coilRightFault = FALSE;
    tempSensorLeftFault = FALSE;
    tempSensorRightFault = FALSE;
    overheatLeft = FALSE;
    overheatRight = FALSE;
}

/**
 * @brief Monitor left heating coil for faults
 * @param dutyCycle Current PWM duty cycle
 * @param current Measured coil current in mA
 */
void Dem_MonitorCoilLeft(uint8 dutyCycle, uint16 current)
{
    /* Check for open circuit (no current when coil should be on) */
    if (dutyCycle > 0U && current < COIL_CURRENT_MIN)
    {
        if (!coilLeftFault)
        {
            coilLeftFault = TRUE;
            Dem_SetEventStatus(DEM_EVENT_COIL_LEFT_FAULT, DEM_EVENT_STATUS_FAILED);
        }
    }
    else
    {
        if (coilLeftFault)
        {
            coilLeftFault = FALSE;
            Dem_SetEventStatus(DEM_EVENT_COIL_LEFT_FAULT, DEM_EVENT_STATUS_PASSED);
        }
    }
}

/**
 * @brief Monitor right heating coil for faults
 * @param dutyCycle Current PWM duty cycle
 * @param current Measured coil current in mA
 */
void Dem_MonitorCoilRight(uint8 dutyCycle, uint16 current)
{
    /* Check for open circuit */
    if (dutyCycle > 0U && current < COIL_CURRENT_MIN)
    {
        if (!coilRightFault)
        {
            coilRightFault = TRUE;
            Dem_SetEventStatus(DEM_EVENT_COIL_RIGHT_FAULT, DEM_EVENT_STATUS_FAILED);
        }
    }
    else
    {
        if (coilRightFault)
        {
            coilRightFault = FALSE;
            Dem_SetEventStatus(DEM_EVENT_COIL_RIGHT_FAULT, DEM_EVENT_STATUS_PASSED);
        }
    }
}

/**
 * @brief Monitor left temperature sensor for faults
 * @param temperature Temperature reading (0=COLD, 1=WARM, 2=HOT, 0xFF=INVALID)
 * @param heatingActive TRUE if heating is active
 */
void Dem_MonitorTempSensorLeft(uint8 temperature, boolean heatingActive)
{
    /* Check for invalid sensor reading */
    if (temperature == 0xFFU)
    {
        tempSensorLeftFaultCount++;
        if (tempSensorLeftFaultCount >= TEMP_SENSOR_INVALID_COUNT)
        {
            if (!tempSensorLeftFault)
            {
                tempSensorLeftFault = TRUE;
                Dem_SetEventStatus(DEM_EVENT_TEMP_SENSOR_LEFT_FAULT, DEM_EVENT_STATUS_FAILED);
            }
        }
    }
    else
    {
        tempSensorLeftFaultCount = 0U;
        if (tempSensorLeftFault)
        {
            tempSensorLeftFault = FALSE;
            Dem_SetEventStatus(DEM_EVENT_TEMP_SENSOR_LEFT_FAULT, DEM_EVENT_STATUS_PASSED);
        }
        
        /* Check for overheat condition */
        if (heatingActive && temperature >= TEMP_OVERHEAT_THRESHOLD)
        {
            overheatLeftCount++;
            if (overheatLeftCount >= 10U)  /* 10 consecutive hot readings */
            {
                if (!overheatLeft)
                {
                    overheatLeft = TRUE;
                    Dem_SetEventStatus(DEM_EVENT_OVERHEAT_LEFT, DEM_EVENT_STATUS_FAILED);
                }
            }
        }
        else
        {
            overheatLeftCount = 0U;
            if (overheatLeft)
            {
                overheatLeft = FALSE;
                Dem_SetEventStatus(DEM_EVENT_OVERHEAT_LEFT, DEM_EVENT_STATUS_PASSED);
            }
        }
    }
}

/**
 * @brief Monitor right temperature sensor for faults
 * @param temperature Temperature reading (0=COLD, 1=WARM, 2=HOT, 0xFF=INVALID)
 * @param heatingActive TRUE if heating is active
 */
void Dem_MonitorTempSensorRight(uint8 temperature, boolean heatingActive)
{
    /* Check for invalid sensor reading */
    if (temperature == 0xFFU)
    {
        tempSensorRightFaultCount++;
        if (tempSensorRightFaultCount >= TEMP_SENSOR_INVALID_COUNT)
        {
            if (!tempSensorRightFault)
            {
                tempSensorRightFault = TRUE;
                Dem_SetEventStatus(DEM_EVENT_TEMP_SENSOR_RIGHT_FAULT, DEM_EVENT_STATUS_FAILED);
            }
        }
    }
    else
    {
        tempSensorRightFaultCount = 0U;
        if (tempSensorRightFault)
        {
            tempSensorRightFault = FALSE;
            Dem_SetEventStatus(DEM_EVENT_TEMP_SENSOR_RIGHT_FAULT, DEM_EVENT_STATUS_PASSED);
        }
        
        /* Check for overheat condition */
        if (heatingActive && temperature >= TEMP_OVERHEAT_THRESHOLD)
        {
            overheatRightCount++;
            if (overheatRightCount >= 10U)
            {
                if (!overheatRight)
                {
                    overheatRight = TRUE;
                    Dem_SetEventStatus(DEM_EVENT_OVERHEAT_RIGHT, DEM_EVENT_STATUS_FAILED);
                }
            }
        }
        else
        {
            overheatRightCount = 0U;
            if (overheatRight)
            {
                overheatRight = FALSE;
                Dem_SetEventStatus(DEM_EVENT_OVERHEAT_RIGHT, DEM_EVENT_STATUS_PASSED);
            }
        }
    }
}

/**
 * @brief Get fault status for diagnostics
 * @param faultStatus Pointer to fault status structure
 */
void Dem_GetFaultStatus(HeatedSeat_FaultStatus_t *faultStatus)
{
    faultStatus->coilLeftFault = coilLeftFault;
    faultStatus->coilRightFault = coilRightFault;
    faultStatus->tempSensorLeftFault = tempSensorLeftFault;
    faultStatus->tempSensorRightFault = tempSensorRightFault;
    faultStatus->overheatLeft = overheatLeft;
    faultStatus->overheatRight = overheatRight;
}

/**
 * @brief Clear all fault flags (after repair)
 */
void Dem_ClearAllFaults(void)
{
    if (coilLeftFault)
        Dem_SetEventStatus(DEM_EVENT_COIL_LEFT_FAULT, DEM_EVENT_STATUS_PASSED);
    if (coilRightFault)
        Dem_SetEventStatus(DEM_EVENT_COIL_RIGHT_FAULT, DEM_EVENT_STATUS_PASSED);
    if (tempSensorLeftFault)
        Dem_SetEventStatus(DEM_EVENT_TEMP_SENSOR_LEFT_FAULT, DEM_EVENT_STATUS_PASSED);
    if (tempSensorRightFault)
        Dem_SetEventStatus(DEM_EVENT_TEMP_SENSOR_RIGHT_FAULT, DEM_EVENT_STATUS_PASSED);
    if (overheatLeft)
        Dem_SetEventStatus(DEM_EVENT_OVERHEAT_LEFT, DEM_EVENT_STATUS_PASSED);
    if (overheatRight)
        Dem_SetEventStatus(DEM_EVENT_OVERHEAT_RIGHT, DEM_EVENT_STATUS_PASSED);
    
    Dem_HeatedSeat_Init();
}
