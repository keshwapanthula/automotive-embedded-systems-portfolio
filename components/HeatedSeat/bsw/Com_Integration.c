/**
 * @file Com_Integration.c
 * @brief COM Module Integration for Heated Seat Component
 * @details Implements signal-based communication for heated seat status/control
 * 
 * AUTOSAR COM Stack:
 * - Transmit: Seat status signals (heating level, temperature, occupancy)
 * - Receive: Seat control commands from comfort control ECU
 * 
 * CAN Network: Body CAN (500 kbps)
 * TX Messages:
 *   - 0x2A0 HeatedSeat_Status_Left  (100ms)
 *   - 0x2A1 HeatedSeat_Status_Right (100ms)
 * RX Messages:
 *   - 0x1F0 HeatedSeat_Cmd (event-based)
 */

#include "Com.h"
#include "Com_Integration.h"

/* COM Signal IDs - must match COM configuration */
/* TX Signals - Heated Seat Status */
#define COM_SIG_HEATING_LEVEL_LEFT          0U
#define COM_SIG_HEATING_LEVEL_RIGHT         1U
#define COM_SIG_SEAT_TEMP_LEFT              2U
#define COM_SIG_SEAT_TEMP_RIGHT             3U
#define COM_SIG_SEAT_OCCUPIED_LEFT          4U
#define COM_SIG_SEAT_OCCUPIED_RIGHT         5U
#define COM_SIG_HEATING_ACTIVE_LEFT         6U
#define COM_SIG_HEATING_ACTIVE_RIGHT        7U

/* RX Signals - Heated Seat Commands */
#define COM_SIG_CMD_HEATING_ENABLE_LEFT     10U
#define COM_SIG_CMD_HEATING_ENABLE_RIGHT    11U
#define COM_SIG_CMD_HEATING_LEVEL_LEFT      12U
#define COM_SIG_CMD_HEATING_LEVEL_RIGHT     13U

/* I-PDU IDs */
#define COM_IPDU_HEATEDSEAT_STATUS_LEFT     0U
#define COM_IPDU_HEATEDSEAT_STATUS_RIGHT    1U
#define COM_IPDU_HEATEDSEAT_CMD             2U

/* Signal value buffers */
static uint8 txHeatingLevelLeft = 0U;
static uint8 txHeatingLevelRight = 0U;
static uint8 txSeatTempLeft = 0U;
static uint8 txSeatTempRight = 0U;
static boolean txSeatOccupiedLeft = FALSE;
static boolean txSeatOccupiedRight = FALSE;

static uint8 rxCmdHeatingLevelLeft = 0U;
static uint8 rxCmdHeatingLevelRight = 0U;
static boolean rxCmdEnableLeft = FALSE;
static boolean rxCmdEnableRight = FALSE;

/**
 * @brief Initialize COM module for heated seat
 */
void Com_HeatedSeat_Init(void)
{
    /* Initialize COM module - called by EcuM during startup */
    Com_Init(&Com_Config);
    
    /* Start I-PDUs for transmission */
    Com_IpduGroupStart(COM_IPDU_HEATEDSEAT_STATUS_LEFT, TRUE);
    Com_IpduGroupStart(COM_IPDU_HEATEDSEAT_STATUS_RIGHT, TRUE);
    
    /* Enable reception for command messages */
    Com_IpduGroupStart(COM_IPDU_HEATEDSEAT_CMD, TRUE);
    
    /* Initialize signal values */
    txHeatingLevelLeft = 0U;
    txHeatingLevelRight = 0U;
    txSeatTempLeft = 0U;
    txSeatTempRight = 0U;
    txSeatOccupiedLeft = FALSE;
    txSeatOccupiedRight = FALSE;
}

/**
 * @brief Transmit left seat status signals
 * @param heatingLevel Current heating level (0-3)
 * @param temperature Seat temperature (0=COLD, 1=WARM, 2=HOT)
 * @param occupied Seat occupancy status
 * @param active Heating is active
 */
void Com_SendSeatStatusLeft(uint8 heatingLevel, uint8 temperature, 
                            boolean occupied, boolean active)
{
    /* Update signal buffers */
    txHeatingLevelLeft = heatingLevel;
    txSeatTempLeft = temperature;
    txSeatOccupiedLeft = occupied;
    
    /* Send signals using COM API */
    Com_SendSignal(COM_SIG_HEATING_LEVEL_LEFT, &txHeatingLevelLeft);
    Com_SendSignal(COM_SIG_SEAT_TEMP_LEFT, &txSeatTempLeft);
    Com_SendSignal(COM_SIG_SEAT_OCCUPIED_LEFT, &txSeatOccupiedLeft);
    Com_SendSignal(COM_SIG_HEATING_ACTIVE_LEFT, &active);
    
    /* Trigger transmission of status message */
    Com_TriggerIPDUSend(COM_IPDU_HEATEDSEAT_STATUS_LEFT);
}

/**
 * @brief Transmit right seat status signals
 * @param heatingLevel Current heating level (0-3)
 * @param temperature Seat temperature (0=COLD, 1=WARM, 2=HOT)
 * @param occupied Seat occupancy status
 * @param active Heating is active
 */
void Com_SendSeatStatusRight(uint8 heatingLevel, uint8 temperature, 
                             boolean occupied, boolean active)
{
    /* Update signal buffers */
    txHeatingLevelRight = heatingLevel;
    txSeatTempRight = temperature;
    txSeatOccupiedRight = occupied;
    
    /* Send signals using COM API */
    Com_SendSignal(COM_SIG_HEATING_LEVEL_RIGHT, &txHeatingLevelRight);
    Com_SendSignal(COM_SIG_SEAT_TEMP_RIGHT, &txSeatTempRight);
    Com_SendSignal(COM_SIG_SEAT_OCCUPIED_RIGHT, &txSeatOccupiedRight);
    Com_SendSignal(COM_SIG_HEATING_ACTIVE_RIGHT, &active);
    
    /* Trigger transmission of status message */
    Com_TriggerIPDUSend(COM_IPDU_HEATEDSEAT_STATUS_RIGHT);
}

/**
 * @brief Receive left seat command signals
 * @param enable Pointer to store enable command
 * @param level Pointer to store heating level command
 * @return E_OK if command received, E_NOT_OK otherwise
 */
Std_ReturnType Com_ReceiveSeatCmdLeft(boolean *enable, uint8 *level)
{
    uint8 tempEnable;
    Std_ReturnType ret;
    
    /* Receive enable signal */
    ret = Com_ReceiveSignal(COM_SIG_CMD_HEATING_ENABLE_LEFT, &tempEnable);
    if (ret == E_OK)
    {
        rxCmdEnableLeft = (tempEnable != 0U) ? TRUE : FALSE;
        *enable = rxCmdEnableLeft;
        
        /* Receive level signal */
        ret = Com_ReceiveSignal(COM_SIG_CMD_HEATING_LEVEL_LEFT, &rxCmdHeatingLevelLeft);
        if (ret == E_OK)
        {
            *level = rxCmdHeatingLevelLeft;
        }
    }
    
    return ret;
}

/**
 * @brief Receive right seat command signals
 * @param enable Pointer to store enable command
 * @param level Pointer to store heating level command
 * @return E_OK if command received, E_NOT_OK otherwise
 */
Std_ReturnType Com_ReceiveSeatCmdRight(boolean *enable, uint8 *level)
{
    uint8 tempEnable;
    Std_ReturnType ret;
    
    /* Receive enable signal */
    ret = Com_ReceiveSignal(COM_SIG_CMD_HEATING_ENABLE_RIGHT, &tempEnable);
    if (ret == E_OK)
    {
        rxCmdEnableRight = (tempEnable != 0U) ? TRUE : FALSE;
        *enable = rxCmdEnableRight;
        
        /* Receive level signal */
        ret = Com_ReceiveSignal(COM_SIG_CMD_HEATING_LEVEL_RIGHT, &rxCmdHeatingLevelRight);
        if (ret == E_OK)
        {
            *level = rxCmdHeatingLevelRight;
        }
    }
    
    return ret;
}

/**
 * @brief COM RX indication callback for seat command message
 * @details Called by COM module when HeatedSeat_Cmd message is received
 */
void Com_CbkRxInd_HeatedSeatCmd(void)
{
    /* Notification that new command message received
     * Application can read signals in next runnable cycle */
}

/**
 * @brief COM TX confirmation callback for left status message
 * @details Called by COM module when HeatedSeat_Status_Left is transmitted
 */
void Com_CbkTxAck_HeatedSeatStatusLeft(void)
{
    /* Transmission confirmation - can be used for diagnostics/monitoring */
}

/**
 * @brief COM TX confirmation callback for right status message
 * @details Called by COM module when HeatedSeat_Status_Right is transmitted
 */
void Com_CbkTxAck_HeatedSeatStatusRight(void)
{
    /* Transmission confirmation - can be used for diagnostics/monitoring */
}

/**
 * @brief Shutdown COM communication
 */
void Com_HeatedSeat_Shutdown(void)
{
    /* Stop all I-PDU groups */
    Com_IpduGroupStop(COM_IPDU_HEATEDSEAT_STATUS_LEFT);
    Com_IpduGroupStop(COM_IPDU_HEATEDSEAT_STATUS_RIGHT);
    Com_IpduGroupStop(COM_IPDU_HEATEDSEAT_CMD);
    
    /* De-initialize COM module */
    Com_DeInit();
}
