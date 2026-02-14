/**
 * @file HeatedSeat.c
 * @brief AUTOSAR Heated Seat Controller - Implementation
 * @details Application software component for dual-zone heated seat control
 * 
 * Generated from: heatedseat.arxml
 * AUTOSAR Version: 4.0
 * Safety: ASIL-B
 * 
 * @author Auto-generated from ARXML
 * @date 2026-01-25
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "HeatedSeat.h"
#include "Rte_HeatedSeat.h"

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/** Internal state for each seat */
typedef struct
{
    HeatedSeat_LevelType        currentLevel;
    HeatedSeat_SwitchStatusType lastSwitchStatus;
    uint8                       targetPwm;
    boolean                     active;
} HeatedSeat_InternalStateType;

/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/
/** Left seat state */
static HeatedSeat_InternalStateType LeftSeatState = 
{
    .currentLevel = HEATEDSEAT_OFF,
    .lastSwitchStatus = HEATEDSEAT_SWITCH_OFF,
    .targetPwm = 0,
    .active = FALSE
};

/** Right seat state */
static HeatedSeat_InternalStateType RightSeatState = 
{
    .currentLevel = HEATEDSEAT_OFF,
    .lastSwitchStatus = HEATEDSEAT_SWITCH_OFF,
    .targetPwm = 0,
    .active = FALSE
};

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static void HeatedSeat_ProcessSeatSwitch(
    HeatedSeat_InternalStateType* state,
    const HeatedSeat_SeatStatusDataType* seatStatus
);

static void HeatedSeat_UpdateHeatingElement(
    HeatedSeat_InternalStateType* state,
    uint8 seatPosition
);

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/*--------------------------------------------------------------------------------------------------
 * Runnable: Runnable_seatswitchLeft
 * Description: Process left seat switch input
 *--------------------------------------------------------------------------------------------------*/
void Runnable_seatswitchLeft(void)
{
    Std_ReturnType status;
    HeatedSeat_SeatStatusDataType seatStatus;
    
    /* Read seat switch status via RTE */
    status = Rte_Read_SeatSwitchLeft_SeatStatusData(&seatStatus);
    
    if (E_OK == status)
    {
        /* Process switch input */
        HeatedSeat_ProcessSeatSwitch(&LeftSeatState, &seatStatus);
    }
}

/*--------------------------------------------------------------------------------------------------
 * Runnable: Runnable_SeatSwitchRight
 * Description: Process right seat switch input
 *--------------------------------------------------------------------------------------------------*/
void Runnable_SeatSwitchRight(void)
{
    Std_ReturnType status;
    HeatedSeat_SeatStatusDataType seatStatus;
    
    /* Read seat switch status via RTE */
    status = Rte_Read_SeatSwitchRight_SeatStatusData(&seatStatus);
    
    if (E_OK == status)
    {
        /* Process switch input */
        HeatedSeat_ProcessSeatSwitch(&RightSeatState, &seatStatus);
    }
}

/*--------------------------------------------------------------------------------------------------
 * Runnable: Runnable_HeatingElementLeftOp
 * Description: Control left heating element via server call
 *--------------------------------------------------------------------------------------------------*/
void Runnable_HeatingElementLeftOp(void)
{
    HeatedSeat_UpdateHeatingElement(&LeftSeatState, HEATEDSEAT_LEFT_SEAT);
}

/*--------------------------------------------------------------------------------------------------
 * Runnable: Runnable_HeatingElementRightOp
 * Description: Control right heating element via server call
 *--------------------------------------------------------------------------------------------------*/
void Runnable_HeatingElementRightOp(void)
{
    HeatedSeat_UpdateHeatingElement(&RightSeatState, HEATEDSEAT_RIGHT_SEAT);
}

/*--------------------------------------------------------------------------------------------------
 * Runnable: Runnable_DialLedLeft
 * Description: Update left LED dial display
 *--------------------------------------------------------------------------------------------------*/
void Runnable_DialLedLeft(void)
{
    HeatedSeat_LedDataType ledData;
    
    /* Convert heating level to LED display */
    ledData.ledLevel = HeatedSeat_LevelToLed(LeftSeatState.currentLevel);
    ledData.blinking = FALSE;
    
    /* Write to RTE */
    (void)Rte_Write_DialLedLeft_LedData(&ledData);
}

/*--------------------------------------------------------------------------------------------------
 * Runnable: Runnable_DialLedRight
 * Description: Update right LED dial display
 *--------------------------------------------------------------------------------------------------*/
void Runnable_DialLedRight(void)
{
    HeatedSeat_LedDataType ledData;
    
    /* Convert heating level to LED display */
    ledData.ledLevel = HeatedSeat_LevelToLed(RightSeatState.currentLevel);
    ledData.blinking = FALSE;
    
    /* Write to RTE */
    (void)Rte_Write_DialLedRight_LedData(&ledData);
}

/*--------------------------------------------------------------------------------------------------
 * Server Operation: TurnOnCoilOperation
 * Description: Server operation to control heating coil
 *--------------------------------------------------------------------------------------------------*/
Std_ReturnType TurnOnCoilOperation(HeatedSeat_CoilArgumentType* CoilOnArgument)
{
    Std_ReturnType retVal = E_OK;
    
    if (NULL_PTR != CoilOnArgument)
    {
        /* Validate duty cycle range */
        if (CoilOnArgument->dutyCycle > 100u)
        {
            CoilOnArgument->dutyCycle = 100u;
        }
        
        /* Apply PWM to heating element hardware */
        /* This would interface with MCAL PWM driver */
        /* Example: Pwm_SetDutyCycle(PWM_HEATSEAT_CHANNEL, CoilOnArgument->dutyCycle); */
        
        retVal = E_OK;
    }
    else
    {
        retVal = E_NOT_OK;
    }
    
    return retVal;
}

/*--------------------------------------------------------------------------------------------------
 * Runnable: Runnable_SetCoil
 * Description: Actuate heating coil based on server call
 *--------------------------------------------------------------------------------------------------*/
void Runnable_SetCoil(void)
{
    /* This runnable is triggered by TurnOnCoilOperation server call */
    /* Actual hardware control happens in TurnOnCoilOperation */
}

/*--------------------------------------------------------------------------------------------------
 * Runnable: Runnable_SetLED
 * Description: Update LED hardware based on RTE data
 *--------------------------------------------------------------------------------------------------*/
void Runnable_SetLED(void)
{
    Std_ReturnType status;
    HeatedSeat_LedDataType ledData;
    
    /* Read LED data from RTE */
    status = Rte_Read_Led_LedData(&ledData);
    
    if (E_OK == status)
    {
        /* Update physical LED hardware */
        /* This would interface with DIO or PWM driver */
        /* Example: Dio_WriteChannel(DIO_LED_CHANNEL, ledData.ledLevel > 0 ? STD_HIGH : STD_LOW); */
    }
}

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*--------------------------------------------------------------------------------------------------
 * Function: HeatedSeat_ProcessSeatSwitch
 * Description: Process seat switch input and update heating level
 *--------------------------------------------------------------------------------------------------*/
static void HeatedSeat_ProcessSeatSwitch(
    HeatedSeat_InternalStateType* state,
    const HeatedSeat_SeatStatusDataType* seatStatus
)
{
    if ((NULL_PTR != state) && (NULL_PTR != seatStatus))
    {
        /* Check if switch position changed */
        if (state->lastSwitchStatus != seatStatus->switchPosition)
        {
            /* Update heating level based on switch */
            state->currentLevel = HeatedSeat_ConvertSwitchToLevel(seatStatus->switchPosition);
            
            /* Update target PWM */
            state->targetPwm = HeatedSeat_LevelToPwm(state->currentLevel);
            
            /* Update state */
            state->active = (state->currentLevel != HEATEDSEAT_OFF) && seatStatus->occupied;
            state->lastSwitchStatus = seatStatus->switchPosition;
        }
    }
}

/*--------------------------------------------------------------------------------------------------
 * Function: HeatedSeat_UpdateHeatingElement
 * Description: Call server operation to update heating element
 *--------------------------------------------------------------------------------------------------*/
static void HeatedSeat_UpdateHeatingElement(
    HeatedSeat_InternalStateType* state,
    uint8 seatPosition
)
{
    HeatedSeat_CoilArgumentType coilArg;
    Std_ReturnType status;
    
    if (NULL_PTR != state)
    {
        /* Prepare coil control arguments */
        coilArg.dutyCycle = state->active ? state->targetPwm : 0u;
        coilArg.enabled = state->active;
        
        /* Call appropriate server operation via RTE */
        if (HEATEDSEAT_LEFT_SEAT == seatPosition)
        {
            status = Rte_Call_HeatingElementLeft_TurnOnCoilOperation(&coilArg);
        }
        else
        {
            status = Rte_Call_HeatingElementRight_TurnOnCoilOperation(&coilArg);
        }
        
        /* Error handling */
        if (E_OK != status)
        {
            /* Report DET error or handle gracefully */
            state->active = FALSE;
        }
    }
}

/*==================================================================================================
*                                       HELPER FUNCTIONS
==================================================================================================*/

/*--------------------------------------------------------------------------------------------------
 * Function: HeatedSeat_ConvertSwitchToLevel
 * Description: Convert switch position to heating level
 *--------------------------------------------------------------------------------------------------*/
HeatedSeat_LevelType HeatedSeat_ConvertSwitchToLevel(HeatedSeat_SwitchStatusType switchStatus)
{
    HeatedSeat_LevelType level;
    
    switch (switchStatus)
    {
        case HEATEDSEAT_SWITCH_LEVEL_1:
            level = HEATEDSEAT_LOW;
            break;
            
        case HEATEDSEAT_SWITCH_LEVEL_2:
            level = HEATEDSEAT_MEDIUM;
            break;
            
        case HEATEDSEAT_SWITCH_LEVEL_3:
            level = HEATEDSEAT_HIGH;
            break;
            
        case HEATEDSEAT_SWITCH_OFF:
        default:
            level = HEATEDSEAT_OFF;
            break;
    }
    
    return level;
}

/*--------------------------------------------------------------------------------------------------
 * Function: HeatedSeat_LevelToPwm
 * Description: Convert heating level to PWM duty cycle
 *--------------------------------------------------------------------------------------------------*/
uint8 HeatedSeat_LevelToPwm(HeatedSeat_LevelType level)
{
    uint8 pwm;
    
    switch (level)
    {
        case HEATEDSEAT_LOW:
            pwm = HEATEDSEAT_PWM_LOW;
            break;
            
        case HEATEDSEAT_MEDIUM:
            pwm = HEATEDSEAT_PWM_MEDIUM;
            break;
            
        case HEATEDSEAT_HIGH:
            pwm = HEATEDSEAT_PWM_HIGH;
            break;
            
        case HEATEDSEAT_OFF:
        default:
            pwm = HEATEDSEAT_PWM_OFF;
            break;
    }
    
    return pwm;
}

/*--------------------------------------------------------------------------------------------------
 * Function: HeatedSeat_LevelToLed
 * Description: Convert heating level to LED display value
 *--------------------------------------------------------------------------------------------------*/
uint8 HeatedSeat_LevelToLed(HeatedSeat_LevelType level)
{
    uint8 led;
    
    switch (level)
    {
        case HEATEDSEAT_LOW:
            led = HEATEDSEAT_LED_LOW;
            break;
            
        case HEATEDSEAT_MEDIUM:
            led = HEATEDSEAT_LED_MEDIUM;
            break;
            
        case HEATEDSEAT_HIGH:
            led = HEATEDSEAT_LED_HIGH;
            break;
            
        case HEATEDSEAT_OFF:
        default:
            led = HEATEDSEAT_LED_OFF;
            break;
    }
    
    return led;
}
