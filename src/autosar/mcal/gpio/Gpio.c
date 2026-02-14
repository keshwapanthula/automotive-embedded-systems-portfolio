/**
 * @file Gpio.c
 * @brief GPIO Driver Implementation
 */

#include "Gpio.h"
#include <string.h>

/* Simulated GPIO Registers (In real HW: memory-mapped registers) */
typedef struct {
    volatile uint32_t MODER;    /* Mode register */
    volatile uint32_t OTYPER;   /* Output type register */
    volatile uint32_t OSPEEDR;  /* Speed register */
    volatile uint32_t PUPDR;    /* Pull-up/down register */
    volatile uint32_t IDR;      /* Input data register */
    volatile uint32_t ODR;      /* Output data register */
    volatile uint32_t BSRR;     /* Bit set/reset register */
} GPIO_TypeDef;

/* Simulated GPIO Port Base Addresses */
static GPIO_TypeDef GPIO_Ports[GPIO_PORT_MAX];
static boolean Gpio_Initialized = FALSE;

void Gpio_Init(const Gpio_ConfigType* ConfigPtr) {
    uint8_t i;
    
    /* Initialize all ports */
    for (i = 0; i < GPIO_PORT_MAX; i++) {
        memset(&GPIO_Ports[i], 0, sizeof(GPIO_TypeDef));
    }
    
    /* Apply configuration */
    if (ConfigPtr != NULL) {
        Gpio_SetPinMode(ConfigPtr->Port, ConfigPtr->Pin, ConfigPtr->Mode);
        Gpio_SetPinPull(ConfigPtr->Port, ConfigPtr->Pin, ConfigPtr->Pull);
        
        if (ConfigPtr->Mode == GPIO_MODE_OUTPUT) {
            Gpio_WriteChannel(ConfigPtr->Port, ConfigPtr->Pin, ConfigPtr->InitialLevel);
        }
    }
    
    Gpio_Initialized = TRUE;
}

Std_ReturnType Gpio_WriteChannel(Gpio_PortType Port, Gpio_PinType Pin, Gpio_LevelType Level) {
    if (!Gpio_Initialized || Port >= GPIO_PORT_MAX || Pin > 15) {
        return E_NOT_OK;
    }
    
    if (Level == GPIO_PIN_HIGH) {
        GPIO_Ports[Port].ODR |= (1U << Pin);
        GPIO_Ports[Port].BSRR = (1U << Pin);  /* Set bit */
    } else {
        GPIO_Ports[Port].ODR &= ~(1U << Pin);
        GPIO_Ports[Port].BSRR = (1U << (Pin + 16));  /* Reset bit */
    }
    
    return E_OK;
}

Gpio_LevelType Gpio_ReadChannel(Gpio_PortType Port, Gpio_PinType Pin) {
    if (!Gpio_Initialized || Port >= GPIO_PORT_MAX || Pin > 15) {
        return GPIO_PIN_LOW;
    }
    
    return (GPIO_Ports[Port].IDR & (1U << Pin)) ? GPIO_PIN_HIGH : GPIO_PIN_LOW;
}

Std_ReturnType Gpio_FlipChannel(Gpio_PortType Port, Gpio_PinType Pin) {
    Gpio_LevelType current = Gpio_ReadChannel(Port, Pin);
    return Gpio_WriteChannel(Port, Pin, current == GPIO_PIN_HIGH ? GPIO_PIN_LOW : GPIO_PIN_HIGH);
}

void Gpio_SetPinMode(Gpio_PortType Port, Gpio_PinType Pin, Gpio_ModeType Mode) {
    if (Port >= GPIO_PORT_MAX || Pin > 15) {
        return;
    }
    
    /* Clear mode bits */
    GPIO_Ports[Port].MODER &= ~(0x3U << (Pin * 2));
    /* Set new mode */
    GPIO_Ports[Port].MODER |= ((uint32_t)Mode << (Pin * 2));
}

void Gpio_SetPinPull(Gpio_PortType Port, Gpio_PinType Pin, Gpio_PullType Pull) {
    if (Port >= GPIO_PORT_MAX || Pin > 15) {
        return;
    }
    
    /* Clear pull bits */
    GPIO_Ports[Port].PUPDR &= ~(0x3U << (Pin * 2));
    /* Set new pull configuration */
    GPIO_Ports[Port].PUPDR |= ((uint32_t)Pull << (Pin * 2));
}
