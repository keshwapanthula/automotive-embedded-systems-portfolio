/**
 * @file Dio_Integration.c
 * @brief DIO Driver Integration for Heated Seat Component
 * @details Implements hardware abstraction for LED control
 * 
 * AUTOSAR BSW Module: Dio
 * Port: PORTA
 * Pin 0: Left LED
 * Pin 1: Right LED
 */

#include "Dio.h"
#include "Dio_Integration.h"

/* DIO Channel IDs - must match EcuConfiguration.arxml */
#define DIO_CHANNEL_LED_LEFT    0U
#define DIO_CHANNEL_LED_RIGHT   1U

/* LED States */
#define LED_OFF                 STD_LOW
#define LED_ON                  STD_HIGH

/* Blinking control */
static uint8 blinkCounterLeft = 0U;
static uint8 blinkCounterRight = 0U;
static boolean blinkStateLeft = FALSE;
static boolean blinkStateRight = FALSE;

/**
 * @brief Initialize DIO channels for heated seat LEDs
 * @details Configures both left and right LED DIO channels
 *          Called during BSW initialization phase
 */
void Dio_HeatedSeat_Init(void)
{
    /* Initialize DIO driver with configuration from EcuConfiguration.arxml
     * In real implementation, this would be called by EcuM during startup */
    
    /* Set initial state to OFF for both LEDs */
    Dio_WriteChannel(DIO_CHANNEL_LED_LEFT, LED_OFF);
    Dio_WriteChannel(DIO_CHANNEL_LED_RIGHT, LED_OFF);
    
    /* Initialize blinking control */
    blinkCounterLeft = 0U;
    blinkCounterRight = 0U;
    blinkStateLeft = FALSE;
    blinkStateRight = FALSE;
}

/**
 * @brief Set left LED state
 * @param level Heating level (0=OFF, 1=LOW, 2=MEDIUM, 3=HIGH)
 * @param blinking TRUE if LED should blink, FALSE for steady
 */
void Dio_SetLedLeft(uint8 level, boolean blinking)
{
    Dio_LevelType ledState;
    
    if (level == 0U)
    {
        /* Heating OFF - turn off LED */
        ledState = LED_OFF;
        blinkStateLeft = FALSE;
    }
    else if (blinking)
    {
        /* Blinking mode - toggle on each call (called at 100ms rate) */
        blinkCounterLeft++;
        if (blinkCounterLeft >= 5U)  /* Toggle every 500ms */
        {
            blinkCounterLeft = 0U;
            blinkStateLeft = !blinkStateLeft;
        }
        ledState = blinkStateLeft ? LED_ON : LED_OFF;
    }
    else
    {
        /* Steady ON for active heating */
        ledState = LED_ON;
        blinkStateLeft = FALSE;
    }
    
    /* Write to DIO channel using AUTOSAR Dio API */
    Dio_WriteChannel(DIO_CHANNEL_LED_LEFT, ledState);
}

/**
 * @brief Set right LED state
 * @param level Heating level (0=OFF, 1=LOW, 2=MEDIUM, 3=HIGH)
 * @param blinking TRUE if LED should blink, FALSE for steady
 */
void Dio_SetLedRight(uint8 level, boolean blinking)
{
    Dio_LevelType ledState;
    
    if (level == 0U)
    {
        /* Heating OFF - turn off LED */
        ledState = LED_OFF;
        blinkStateRight = FALSE;
    }
    else if (blinking)
    {
        /* Blinking mode - toggle on each call (called at 100ms rate) */
        blinkCounterRight++;
        if (blinkCounterRight >= 5U)  /* Toggle every 500ms */
        {
            blinkCounterRight = 0U;
            blinkStateRight = !blinkStateRight;
        }
        ledState = blinkStateRight ? LED_ON : LED_OFF;
    }
    else
    {
        /* Steady ON for active heating */
        ledState = LED_ON;
        blinkStateRight = FALSE;
    }
    
    /* Write to DIO channel using AUTOSAR Dio API */
    Dio_WriteChannel(DIO_CHANNEL_LED_RIGHT, ledState);
}

/**
 * @brief Get left LED state
 * @return TRUE if LED is ON, FALSE if OFF
 */
boolean Dio_GetLedLeft(void)
{
    return (Dio_ReadChannel(DIO_CHANNEL_LED_LEFT) == LED_ON) ? TRUE : FALSE;
}

/**
 * @brief Get right LED state
 * @return TRUE if LED is ON, FALSE if OFF
 */
boolean Dio_GetLedRight(void)
{
    return (Dio_ReadChannel(DIO_CHANNEL_LED_RIGHT) == LED_ON) ? TRUE : FALSE;
}

/**
 * @brief Turn off all LEDs
 * @details Called during shutdown or fault conditions
 */
void Dio_HeatedSeat_Shutdown(void)
{
    /* Turn off both LEDs */
    Dio_WriteChannel(DIO_CHANNEL_LED_LEFT, LED_OFF);
    Dio_WriteChannel(DIO_CHANNEL_LED_RIGHT, LED_OFF);
    
    /* Reset blinking state */
    blinkCounterLeft = 0U;
    blinkCounterRight = 0U;
    blinkStateLeft = FALSE;
    blinkStateRight = FALSE;
}
