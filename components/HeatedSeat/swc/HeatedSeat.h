/**
 * @file HeatedSeat.h
 * @brief AUTOSAR Heated Seat Controller - Header File
 * @details Application software component for dual-zone heated seat control
 * 
 * Generated from: heatedseat.arxml
 * AUTOSAR Version: 4.0
 * Safety: ASIL-B (Heated seat control)
 * 
 * Architecture:
 * - HeatingControllerType: Application SWC for seat heating logic
 * - CoilType: Sensor/Actuator SWC for heating element control
 * - LedDialType: Sensor/Actuator SWC for user interface feedback
 * 
 * @author Auto-generated from ARXML
 * @date 2026-01-25
 */

#ifndef HEATEDSEAT_H
#define HEATEDSEAT_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/** Heated seat temperature levels */
#define HEATEDSEAT_LEVEL_OFF        0u
#define HEATEDSEAT_LEVEL_LOW        1u
#define HEATEDSEAT_LEVEL_MEDIUM     2u
#define HEATEDSEAT_LEVEL_HIGH       3u

/** Seat position identifiers */
#define HEATEDSEAT_LEFT_SEAT        0u
#define HEATEDSEAT_RIGHT_SEAT       1u

/** LED states */
#define HEATEDSEAT_LED_OFF          0u
#define HEATEDSEAT_LED_LOW          1u
#define HEATEDSEAT_LED_MEDIUM       2u
#define HEATEDSEAT_LED_HIGH         3u

/** Heating coil PWM duty cycles (0-100%) */
#define HEATEDSEAT_PWM_OFF          0u
#define HEATEDSEAT_PWM_LOW          33u
#define HEATEDSEAT_PWM_MEDIUM       66u
#define HEATEDSEAT_PWM_HIGH         100u

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/** Seat heating level enumeration */
typedef enum
{
    HEATEDSEAT_OFF = 0,
    HEATEDSEAT_LOW,
    HEATEDSEAT_MEDIUM,
    HEATEDSEAT_HIGH
} HeatedSeat_LevelType;

/** Seat switch status */
typedef enum
{
    HEATEDSEAT_SWITCH_OFF = 0,
    HEATEDSEAT_SWITCH_LEVEL_1,
    HEATEDSEAT_SWITCH_LEVEL_2,
    HEATEDSEAT_SWITCH_LEVEL_3
} HeatedSeat_SwitchStatusType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/** Seat status data (maps to SeatStatusIf) */
typedef struct
{
    HeatedSeat_SwitchStatusType switchPosition;
    boolean                     occupied;
    uint8                       temperature;  /* Current seat temperature in °C */
} HeatedSeat_SeatStatusDataType;

/** LED dial data (maps to LedDialIf) */
typedef struct
{
    uint8 ledLevel;      /* LED brightness level */
    boolean blinking;    /* Blink state for error indication */
} HeatedSeat_LedDataType;

/** Coil control arguments (maps to CoilIf) */
typedef struct
{
    uint8 dutyCycle;     /* PWM duty cycle 0-100% */
    boolean enabled;     /* Coil enable/disable */
} HeatedSeat_CoilArgumentType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
/* None - all data exchanged via RTE */

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/*--------------------------------------------------------------------------------------------------
 * Runnable Entities - HeatingControllerType
 *--------------------------------------------------------------------------------------------------*/

/**
 * @brief Runnable for left seat switch processing
 * @details Reads left seat switch status and determines heating level
 * Triggered by: RTE event on SeatSwitchLeft port
 */
void Runnable_seatswitchLeft(void);

/**
 * @brief Runnable for right seat switch processing  
 * @details Reads right seat switch status and determines heating level
 * Triggered by: RTE event on SeatSwitchRight port
 */
void Runnable_SeatSwitchRight(void);

/**
 * @brief Runnable for left heating element control operation
 * @details Calls server operation to control left heating coil
 * Triggered by: Periodic or event-based
 */
void Runnable_HeatingElementLeftOp(void);

/**
 * @brief Runnable for right heating element control operation
 * @details Calls server operation to control right heating coil
 * Triggered by: Periodic or event-based
 */
void Runnable_HeatingElementRightOp(void);

/**
 * @brief Runnable for left LED dial update
 * @details Updates left LED display based on heating level
 * Triggered by: Heating level change
 */
void Runnable_DialLedLeft(void);

/**
 * @brief Runnable for right LED dial update
 * @details Updates right LED display based on heating level
 * Triggered by: Heating level change
 */
void Runnable_DialLedRight(void);

/*--------------------------------------------------------------------------------------------------
 * Runnable Entities - CoilType (Heating Element Driver)
 *--------------------------------------------------------------------------------------------------*/

/**
 * @brief Server operation: Turn on/control heating coil
 * @details Controls heating coil via PWM output
 * @param[out] CoilOnArgument - Coil control parameters
 * @return Std_ReturnType - E_OK if successful
 */
Std_ReturnType TurnOnCoilOperation(HeatedSeat_CoilArgumentType* CoilOnArgument);

/**
 * @brief Runnable for coil actuation
 * @details Applies PWM signal to heating element
 * Triggered by: Server call from HeatingController
 */
void Runnable_SetCoil(void);

/*--------------------------------------------------------------------------------------------------
 * Runnable Entities - LedDialType (User Interface)
 *--------------------------------------------------------------------------------------------------*/

/**
 * @brief Runnable for LED display update
 * @details Updates LED indicator based on heating level
 * Triggered by: RTE event on Led port
 */
void Runnable_SetLED(void);

/*--------------------------------------------------------------------------------------------------
 * Helper Functions
 *--------------------------------------------------------------------------------------------------*/

/**
 * @brief Convert switch position to heating level
 * @param switchStatus - Current switch status
 * @return HeatedSeat_LevelType - Corresponding heating level
 */
HeatedSeat_LevelType HeatedSeat_ConvertSwitchToLevel(HeatedSeat_SwitchStatusType switchStatus);

/**
 * @brief Convert heating level to PWM duty cycle
 * @param level - Heating level
 * @return uint8 - PWM duty cycle (0-100%)
 */
uint8 HeatedSeat_LevelToPwm(HeatedSeat_LevelType level);

/**
 * @brief Convert heating level to LED state
 * @param level - Heating level
 * @return uint8 - LED display value
 */
uint8 HeatedSeat_LevelToLed(HeatedSeat_LevelType level);

/*==================================================================================================
*                                   RTE INTERFACE INCLUDE
==================================================================================================*/
#include "Rte_HeatedSeat.h"

#endif /* HEATEDSEAT_H */
