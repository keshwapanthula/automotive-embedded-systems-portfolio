/*
 * KL25Z Body Control Module - MBED Compatible Version
 * Simplified for reliable MBED interface flashing
 */

#include <stdint.h>
#include <stdbool.h>

// Simple GPIO register access
#define GPIOB_BASE              0x400FF040UL
#define GPIOD_BASE              0x400FF0C0UL
#define PORTB_BASE              0x4004A000UL
#define PORTD_BASE              0x4004C000UL
#define SIM_BASE                0x40047000UL

typedef struct {
    volatile uint32_t PDOR;     // Port Data Output
    volatile uint32_t PSOR;     // Port Set Output
    volatile uint32_t PCOR;     // Port Clear Output  
    volatile uint32_t PTOR;     // Port Toggle Output
    volatile uint32_t PDIR;     // Port Data Input
    volatile uint32_t PDDR;     // Port Data Direction
} GPIO_Type;

typedef struct {
    volatile uint32_t PCR[32];  // Pin Control Register
} PORT_Type;

typedef struct {
    volatile uint32_t SCGC5;    // System Clock Gating Control 5
} SIM_Type;

#define GPIOB                   ((GPIO_Type *) GPIOB_BASE)
#define GPIOD                   ((GPIO_Type *) GPIOD_BASE)
#define PORTB                   ((PORT_Type *) PORTB_BASE)
#define PORTD                   ((PORT_Type *) PORTD_BASE)
#define SIM                     ((SIM_Type *) SIM_BASE)

// Clock gating
#define SIM_SCGC5_PORTB_MASK    0x400UL
#define SIM_SCGC5_PORTD_MASK    0x1000UL

// Pin mux
#define PORT_PCR_MUX(x)         (((uint32_t)(x) << 8) & 0x700UL)

// LED pins (KL25Z Freedom Board)
#define RED_LED_PIN             18   // PTB18
#define GREEN_LED_PIN           19   // PTB19  
#define BLUE_LED_PIN            1    // PTD1

// Simple delay
#define DELAY_COUNT             500000UL

// Vehicle states for automotive demo
typedef enum {
    VEHICLE_OFF = 0,
    VEHICLE_NORMAL,
    VEHICLE_SECURITY_ARMED,
    VEHICLE_ENGINE_RUNNING,
    VEHICLE_DOORS_UNLOCKED
} vehicle_state_t;

volatile vehicle_state_t current_state = VEHICLE_OFF;
volatile uint32_t state_counter = 0;

// Function prototypes
void SystemInit(void);
void GPIO_Init(void);
void LED_SetState(vehicle_state_t state);
void Delay(uint32_t count);

/*
 * Main application
 */
int main(void) {
    // Initialize system
    SystemInit();
    GPIO_Init();
    
    // Startup sequence - show we're alive
    for(int i = 0; i < 3; i++) {
        // All LEDs on briefly
        GPIOB->PCOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
        GPIOD->PCOR = (1 << BLUE_LED_PIN);
        Delay(DELAY_COUNT/2);
        
        // All LEDs off
        GPIOB->PSOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
        GPIOD->PSOR = (1 << BLUE_LED_PIN);
        Delay(DELAY_COUNT/4);
    }
    
    // Main automotive demo loop
    while(1) {
        // Cycle through automotive states every ~2 seconds
        switch(current_state) {
            case VEHICLE_OFF:
                LED_SetState(VEHICLE_NORMAL);
                current_state = VEHICLE_NORMAL;
                break;
                
            case VEHICLE_NORMAL:
                LED_SetState(VEHICLE_SECURITY_ARMED);
                current_state = VEHICLE_SECURITY_ARMED;
                break;
                
            case VEHICLE_SECURITY_ARMED:
                LED_SetState(VEHICLE_ENGINE_RUNNING);
                current_state = VEHICLE_ENGINE_RUNNING;
                break;
                
            case VEHICLE_ENGINE_RUNNING:
                LED_SetState(VEHICLE_DOORS_UNLOCKED);
                current_state = VEHICLE_DOORS_UNLOCKED;
                break;
                
            case VEHICLE_DOORS_UNLOCKED:
                LED_SetState(VEHICLE_NORMAL);
                current_state = VEHICLE_NORMAL;
                break;
        }
        
        // Wait ~2 seconds between state changes
        for(int i = 0; i < 4; i++) {
            Delay(DELAY_COUNT);
        }
        
        state_counter++;
    }
}

/*
 * Simple system initialization
 */
void SystemInit(void) {
    // Enable port clocks
    SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK | SIM_SCGC5_PORTD_MASK;
}

/*
 * Initialize GPIO for RGB LED
 */
void GPIO_Init(void) {
    // Configure pins for GPIO
    PORTB->PCR[RED_LED_PIN] = PORT_PCR_MUX(1);
    PORTB->PCR[GREEN_LED_PIN] = PORT_PCR_MUX(1);
    PORTD->PCR[BLUE_LED_PIN] = PORT_PCR_MUX(1);
    
    // Set as outputs
    GPIOB->PDDR |= (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    GPIOD->PDDR |= (1 << BLUE_LED_PIN);
    
    // Turn off all LEDs (active low)
    GPIOB->PSOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    GPIOD->PSOR = (1 << BLUE_LED_PIN);
}

/*
 * Set LED color based on vehicle state
 */
void LED_SetState(vehicle_state_t state) {
    // Turn off all LEDs first
    GPIOB->PSOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    GPIOD->PSOR = (1 << BLUE_LED_PIN);
    
    switch(state) {
        case VEHICLE_NORMAL:
            // Green = Normal operation
            GPIOB->PCOR = (1 << GREEN_LED_PIN);
            break;
            
        case VEHICLE_SECURITY_ARMED:
            // Blue = Security armed
            GPIOD->PCOR = (1 << BLUE_LED_PIN);
            break;
            
        case VEHICLE_ENGINE_RUNNING:
            // Red = Engine running
            GPIOB->PCOR = (1 << RED_LED_PIN);
            break;
            
        case VEHICLE_DOORS_UNLOCKED:
            // Yellow = Doors unlocked (Red + Green)
            GPIOB->PCOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
            break;
            
        case VEHICLE_OFF:
        default:
            // All LEDs off
            break;
    }
}

/*
 * Simple delay function
 */
void Delay(uint32_t count) {
    volatile uint32_t i;
    for(i = 0; i < count; i++) {
        // Busy wait delay
    }
}