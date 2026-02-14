/**
 * COPY THIS CODE TO S32DS PROJECT main.c
 * Optimized for immediate S32K312 EVB programming
 */

#include "S32K312.h"
#include "Std_Types.h"

// Basic AUTOSAR types for S32DS
typedef unsigned char boolean;
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int uint32;
typedef uint8 Std_ReturnType;

#define TRUE    ((boolean)1U)
#define FALSE   ((boolean)0U)
#define E_OK    ((Std_ReturnType)0U)

// S32K312 EVB LED pins
#define LED0_PIN    29U  // PTC29
#define LED1_PIN    30U  // PTC30

// System tick counter
static volatile uint32 system_tick_count = 0;

// GPIO Driver
void MCAL_GPIO_Init(void) {
    // Enable PORTC clock
    PCC->PCCn[PCC_PORTC_INDEX] = PCC_PCCn_CGC(1);
    
    // Configure LEDs as GPIO outputs
    PORTC->PCR[LED0_PIN] = PORT_PCR_MUX(1);  // GPIO
    PTC->PDDR |= (1UL << LED0_PIN);          // Output
    PTC->PCOR |= (1UL << LED0_PIN);          // OFF
    
    PORTC->PCR[LED1_PIN] = PORT_PCR_MUX(1);  // GPIO  
    PTC->PDDR |= (1UL << LED1_PIN);          // Output
    PTC->PCOR |= (1UL << LED1_PIN);          // OFF
}

void MCAL_GPIO_SetLED(uint8 led_num, boolean state) {
    if (led_num == 0) {
        if (state == TRUE) {
            PTC->PSOR |= (1UL << LED0_PIN);  // LED0 ON
        } else {
            PTC->PCOR |= (1UL << LED0_PIN);  // LED0 OFF
        }
    } else if (led_num == 1) {
        if (state == TRUE) {
            PTC->PSOR |= (1UL << LED1_PIN);  // LED1 ON
        } else {
            PTC->PCOR |= (1UL << LED1_PIN);  // LED1 OFF
        }
    }
}

// System Timer
void MCAL_SYSTICK_Init(void) {
    // Configure SysTick for 1ms @ 160MHz
    S32_SysTick->RVR = 160000U - 1U;  // 1ms reload
    S32_SysTick->CVR = 0U;            // Clear current
    S32_SysTick->CSR = S32_SysTick_CSR_CLKSOURCE(1) | // Processor clock
                       S32_SysTick_CSR_TICKINT(1) |   // Enable interrupt
                       S32_SysTick_CSR_ENABLE(1);     // Enable counter
}

// SysTick interrupt handler
void SysTick_Handler(void) {
    system_tick_count++;
}

// Main application function
void App_MainFunction(void) {
    static uint32 last_heartbeat = 0;
    static boolean led1_state = FALSE;
    
    // Heartbeat every 500ms
    if ((system_tick_count - last_heartbeat) >= 500U) {
        last_heartbeat = system_tick_count;
        
        // Toggle LED1 for heartbeat
        led1_state = !led1_state;
        MCAL_GPIO_SetLED(1, led1_state);
    }
}

// BSW Initialization
void BSW_Init(void) {
    // Initialize system clock (S32K312 SDK)
    SystemInit();
    
    // Initialize MCAL components
    MCAL_GPIO_Init();      // GPIO first
    MCAL_SYSTICK_Init();   // System timer
    
    // Signal initialization complete
    MCAL_GPIO_SetLED(0, TRUE);  // LED0 ON = Init OK
}

// Main function
int main(void) {
    // Initialize BSW
    BSW_Init();
    
    // Main loop
    while (1) {
        App_MainFunction();
        
        // Small delay for debug visibility
        for (volatile uint32 i = 0; i < 10000U; i++) {
            // Delay loop
        }
    }
    
    return 0;
}