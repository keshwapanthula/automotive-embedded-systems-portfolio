/*
 * KL25Z Body Control Module (BCM) - Simplified Version
 * Part of Multi-ECU Automotive Development System
 * 
 * This simplified version demonstrates automotive concepts
 * without requiring full CMSIS headers
 * 
 * Features:
 * - CAN communication simulation
 * - Door lock/unlock control 
 * - Security system interface
 * - Vehicle status monitoring
 * 
 * Board: Freedom KL25Z (MKL25Z128VLK4)
 */

#include <stdint.h>
#include <stdbool.h>

// Simplified register definitions for demonstration
#define __IO volatile

// Basic memory map for KL25Z
typedef struct {
    __IO uint32_t PDOR;         // Port Data Output Register
    __IO uint32_t PSOR;         // Port Set Output Register  
    __IO uint32_t PCOR;         // Port Clear Output Register
    __IO uint32_t PTOR;         // Port Toggle Output Register
    __IO uint32_t PDIR;         // Port Data Input Register
    __IO uint32_t PDDR;         // Port Data Direction Register
} GPIO_Type;

typedef struct {
    __IO uint32_t PCR[32];      // Pin Control Register
} PORT_Type;

typedef struct {
    __IO uint32_t SCGC5;        // System Clock Gating Control Register 5
    __IO uint32_t SCGC6;        // System Clock Gating Control Register 6
} SIM_Type;

// Memory mapped peripheral base addresses
#define GPIOB_BASE              (0x400FF040UL)
#define GPIOD_BASE              (0x400FF0C0UL)
#define PORTB_BASE              (0x4004A000UL)
#define PORTD_BASE              (0x4004C000UL)
#define SIM_BASE                (0x40047000UL)

// Peripheral access
#define GPIOB                   ((GPIO_Type *) GPIOB_BASE)
#define GPIOD                   ((GPIO_Type *) GPIOD_BASE)
#define PORTB                   ((PORT_Type *) PORTB_BASE)
#define PORTD                   ((PORT_Type *) PORTD_BASE)
#define SIM                     ((SIM_Type *) SIM_BASE)

// Clock gating masks
#define SIM_SCGC5_PORTB_MASK    (0x400UL)
#define SIM_SCGC5_PORTD_MASK    (0x1000UL)

// Port Control masks  
#define PORT_PCR_MUX(x)         (((uint32_t)(x) << 8) & 0x700UL)

// System configuration
#define SYSTEM_CLOCK_HZ         48000000UL
#define CAN_BAUDRATE            250000UL

// CAN Message IDs (automotive J1939 standard)
#define CAN_ID_ENGINE_RPM       0x0CF00400UL
#define CAN_ID_ENGINE_TEMP      0x0CFEE400UL
#define CAN_ID_VEHICLE_SPEED    0x0CFEF400UL
#define CAN_ID_DOOR_STATUS      0x18FF5001UL
#define CAN_ID_LIGHTING_CTRL    0x18FF5002UL
#define CAN_ID_SECURITY_STATUS  0x18FF5003UL

// GPIO Pin definitions (KL25Z RGB LED)
#define RED_LED_PIN             18   // PTB18 - Red LED
#define GREEN_LED_PIN           19   // PTB19 - Green LED
#define BLUE_LED_PIN            1    // PTD1  - Blue LED

// Vehicle state structure
typedef struct {
    uint16_t engine_rpm;
    uint8_t engine_temp;
    uint16_t vehicle_speed;
    uint8_t door_status;        // Bit field: [driver, passenger, rear_left, rear_right]
    uint8_t lighting_status;    // Bit field: [headlights, interior, brake]
    uint8_t security_status;    // 0=disarmed, 1=armed, 2=alarm
} vehicle_state_t;

// Global variables
volatile vehicle_state_t g_vehicle_state = {0};
volatile uint32_t g_system_tick = 0;

// External function from startup
extern void SystemInit(void);

// Function prototypes
void GPIO_Init(void);
void LED_Update(void);
void ProcessCANMessage(uint32_t id, uint8_t* data, uint8_t length);
void SendDoorStatus(void);
void SimulateCANMessages(void);
void Delay(uint32_t count);

/*
 * Printf implementation for debugging
 */
int printf(const char* format, ...) {
    // Simplified - could implement UART output here
    (void)format;
    return 0;
}

/*
 * Main application entry point
 */
int main(void) {
    // Initialize system (done in startup)
    GPIO_Init();
    
    // Startup sequence - indicate BCM ready
    for(int i = 0; i < 3; i++) {
        GPIOB->PSOR = (1 << RED_LED_PIN);   // Red ON
        Delay(500000);
        GPIOB->PCOR = (1 << RED_LED_PIN);   // Red OFF  
        Delay(250000);
    }
    
    printf("KL25Z Body Control Module Started\n");
    printf("System Clock: %d Hz\n", SYSTEM_CLOCK_HZ);
    printf("CAN Baudrate: %d bps\n", CAN_BAUDRATE);
    
    // Initialize vehicle state
    g_vehicle_state.door_status = 0x0F;     // All doors unlocked initially
    g_vehicle_state.security_status = 0;    // Security disarmed
    g_vehicle_state.lighting_status = 0x02; // Interior lights on
    
    // Main control loop
    while(1) {
        // Simulate receiving CAN messages from S32K312 Engine ECU
        SimulateCANMessages();
        
        // Update LED status based on vehicle state  
        LED_Update();
        
        // Send status to other ECUs (simulated)
        SendDoorStatus();
        
        // Simulate touch input every 5 seconds
        static uint32_t touch_counter = 0;
        if(++touch_counter >= 5000) {
            touch_counter = 0;
            
            // Simulate touch - toggle security state
            if(g_vehicle_state.security_status == 0) {
                g_vehicle_state.security_status = 1;  // Arm security
                g_vehicle_state.door_status = 0x00;   // Lock all doors
                printf("Security Armed - All doors locked\n");
            } else {
                g_vehicle_state.security_status = 0;  // Disarm security  
                g_vehicle_state.door_status = 0x0F;   // Unlock all doors
                printf("Security Disarmed - All doors unlocked\n");
            }
        }
        
        // System tick
        g_system_tick++;
        
        // Small delay (~1ms simulation)
        Delay(1000);
    }
}

/*
 * Initialize GPIO for LEDs
 */
void GPIO_Init(void) {
    // Enable clock gating for GPIO ports
    SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK | SIM_SCGC5_PORTD_MASK;
    
    // Configure RGB LED pins as GPIO
    PORTB->PCR[RED_LED_PIN] = PORT_PCR_MUX(1);    // RED LED (PTB18)  
    PORTB->PCR[GREEN_LED_PIN] = PORT_PCR_MUX(1);  // GREEN LED (PTB19)
    PORTD->PCR[BLUE_LED_PIN] = PORT_PCR_MUX(1);   // BLUE LED (PTD1)
    
    // Set as outputs
    GPIOB->PDDR |= (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    GPIOD->PDDR |= (1 << BLUE_LED_PIN);
    
    // Turn off all LEDs initially (LEDs are active low on KL25Z)
    GPIOB->PSOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    GPIOD->PSOR = (1 << BLUE_LED_PIN);
}

/*
 * Update RGB LED based on vehicle status
 */
void LED_Update(void) {
    // LED Color coding for automotive states:
    // GREEN: Normal operation, security disarmed, engine off
    // BLUE:  Security system armed
    // RED:   Engine running or security alarm
    // YELLOW: Doors unlocked + engine off (Red + Green)
    // PURPLE: Engine running + security armed (Red + Blue)
    
    // Turn off all LEDs first
    GPIOB->PSOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    GPIOD->PSOR = (1 << BLUE_LED_PIN);
    
    if(g_vehicle_state.security_status == 2) {
        // Security alarm - flash red
        if((g_system_tick % 1000) < 500) {
            GPIOB->PCOR = (1 << RED_LED_PIN);
        }
    }
    else if(g_vehicle_state.engine_rpm > 0) {
        // Engine running
        GPIOB->PCOR = (1 << RED_LED_PIN);  // Red
        if(g_vehicle_state.security_status == 1) {
            GPIOD->PCOR = (1 << BLUE_LED_PIN);  // + Blue = Purple
        }
    }
    else if(g_vehicle_state.security_status == 1) {
        // Security armed, engine off - blue
        GPIOD->PCOR = (1 << BLUE_LED_PIN);
    }
    else if(g_vehicle_state.door_status != 0) {
        // Doors unlocked, engine off, security disarmed - yellow  
        GPIOB->PCOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    }
    else {
        // Normal operation - green
        GPIOB->PCOR = (1 << GREEN_LED_PIN);
    }
}

/*
 * Process incoming CAN message (simulated)
 */
void ProcessCANMessage(uint32_t id, uint8_t* data, uint8_t length) {
    (void)length;  // Suppress unused parameter warning
    
    switch(id) {
        case CAN_ID_ENGINE_RPM:
            g_vehicle_state.engine_rpm = (data[3] << 8) | data[4];
            printf("Engine RPM: %d\n", g_vehicle_state.engine_rpm);
            break;
            
        case CAN_ID_ENGINE_TEMP:
            g_vehicle_state.engine_temp = data[0];
            printf("Engine Temp: %d°C\n", g_vehicle_state.engine_temp);
            break;
            
        case CAN_ID_VEHICLE_SPEED:
            g_vehicle_state.vehicle_speed = (data[1] << 8) | data[2];
            printf("Vehicle Speed: %d km/h\n", g_vehicle_state.vehicle_speed);
            break;
    }
}

/*
 * Send door status message (simulated)
 */
void SendDoorStatus(void) {
    static uint32_t last_send = 0;
    
    // Send every 100ms (100 ticks)
    if((g_system_tick - last_send) >= 100) {
        printf("TX: Door Status = 0x%02X\n", g_vehicle_state.door_status);
        printf("TX: Security Status = %d\n", g_vehicle_state.security_status);
        last_send = g_system_tick;
    }
}

/*
 * Simulate CAN messages from S32K312 Engine ECU
 */
void SimulateCANMessages(void) {
    static uint32_t last_sim = 0;
    static uint16_t sim_rpm = 0;
    static uint8_t sim_temp = 20;
    static uint16_t sim_speed = 0;
    static bool engine_running = false;
    
    // Simulate engine behavior every 2 seconds
    if((g_system_tick - last_sim) >= 2000) {
        // Toggle engine state for demonstration
        engine_running = !engine_running;
        
        if(engine_running) {
            sim_rpm = 800 + (g_system_tick % 1000);  // Variable RPM
            sim_temp = 85;                           // Operating temperature
            sim_speed = 50;                          // 50 km/h
        } else {
            sim_rpm = 0;                             // Engine off
            sim_temp = 25;                           // Ambient temperature  
            sim_speed = 0;                           // Stopped
        }
        
        // Simulate receiving CAN messages
        uint8_t rpm_data[8] = {0, 0, 0, (sim_rpm >> 8), (sim_rpm & 0xFF), 0, 0, 0};
        uint8_t temp_data[8] = {sim_temp, 0, 0, 0, 0, 0, 0, 0};
        uint8_t speed_data[8] = {0, (sim_speed >> 8), (sim_speed & 0xFF), 0, 0, 0, 0, 0};
        
        ProcessCANMessage(CAN_ID_ENGINE_RPM, rpm_data, 8);
        ProcessCANMessage(CAN_ID_ENGINE_TEMP, temp_data, 8);
        ProcessCANMessage(CAN_ID_VEHICLE_SPEED, speed_data, 8);
        
        last_sim = g_system_tick;
    }
}

/*
 * Simple delay function
 */
void Delay(uint32_t count) {
    volatile uint32_t i;
    for(i = 0; i < count; i++) {
        // Busy wait
    }
}