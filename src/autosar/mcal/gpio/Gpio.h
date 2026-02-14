/**
 * @file Gpio.h
 * @brief MCAL GPIO Driver for ARM Cortex-M4
 * @details Hardware abstraction for General Purpose I/O
 *          Target: STM32F4 / Similar ARM Cortex-M4 MCU
 */

#ifndef GPIO_H
#define GPIO_H

#include "../../Std_Types.h"

/* GPIO Port Configuration */
typedef enum {
    GPIO_PORT_A = 0,
    GPIO_PORT_B,
    GPIO_PORT_C,
    GPIO_PORT_D,
    GPIO_PORT_E,
    GPIO_PORT_F,
    GPIO_PORT_MAX
} Gpio_PortType;

typedef uint8 Gpio_PinType;  /* 0-15 */

typedef enum {
    GPIO_MODE_INPUT = 0,
    GPIO_MODE_OUTPUT,
    GPIO_MODE_ALTERNATE,
    GPIO_MODE_ANALOG
} Gpio_ModeType;

typedef enum {
    GPIO_PULL_NONE = 0,
    GPIO_PULL_UP,
    GPIO_PULL_DOWN
} Gpio_PullType;

typedef enum {
    GPIO_SPEED_LOW = 0,
    GPIO_SPEED_MEDIUM,
    GPIO_SPEED_HIGH,
    GPIO_SPEED_VERY_HIGH
} Gpio_SpeedType;

typedef enum {
    GPIO_PIN_LOW = 0,
    GPIO_PIN_HIGH = 1
} Gpio_LevelType;

/* Pin Configuration Structure */
typedef struct {
    Gpio_PortType Port;
    Gpio_PinType Pin;
    Gpio_ModeType Mode;
    Gpio_PullType Pull;
    Gpio_SpeedType Speed;
    Gpio_LevelType InitialLevel;
} Gpio_ConfigType;

/* Hardware Pin Mapping for Powertrain ECU */
#define GPIO_PIN_CONTACTOR_PRECHARGE    GPIO_PORT_A, 0
#define GPIO_PIN_CONTACTOR_POSITIVE     GPIO_PORT_A, 1
#define GPIO_PIN_CONTACTOR_NEGATIVE     GPIO_PORT_A, 2
#define GPIO_PIN_INVERTER_ENABLE        GPIO_PORT_B, 0
#define GPIO_PIN_COOLING_PUMP           GPIO_PORT_B, 1
#define GPIO_PIN_BRAKE_LIGHT            GPIO_PORT_C, 0
#define GPIO_PIN_STATUS_LED_GREEN       GPIO_PORT_C, 1
#define GPIO_PIN_STATUS_LED_RED         GPIO_PORT_C, 2
#define GPIO_PIN_CAN_STANDBY            GPIO_PORT_D, 0

/* Public Functions */
void Gpio_Init(const Gpio_ConfigType* ConfigPtr);
Std_ReturnType Gpio_WriteChannel(Gpio_PortType Port, Gpio_PinType Pin, Gpio_LevelType Level);
Gpio_LevelType Gpio_ReadChannel(Gpio_PortType Port, Gpio_PinType Pin);
Std_ReturnType Gpio_FlipChannel(Gpio_PortType Port, Gpio_PinType Pin);

/* Helper Functions */
void Gpio_SetPinMode(Gpio_PortType Port, Gpio_PinType Pin, Gpio_ModeType Mode);
void Gpio_SetPinPull(Gpio_PortType Port, Gpio_PinType Pin, Gpio_PullType Pull);

#endif /* GPIO_H */
