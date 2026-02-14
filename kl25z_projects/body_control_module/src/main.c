/*
 * KL25Z Body Control Module (BCM)
 * Part of Multi-ECU Automotive Development System
 * 
 * Features:
 * - CAN communication with S32K312 Engine ECU
 * - Door lock/unlock control 
 * - Interior lighting control
 * - Security system interface
 * - Vehicle status monitoring
 * 
 * Board: Freedom KL25Z (MKL25Z128VLK4)
 */

#include "MKL25Z4.h"
#include <stdint.h>
#include <stdbool.h>

// System configuration
#define SYSTEM_CLOCK_HZ     48000000UL
#define CAN_BAUDRATE        250000UL    // 250 kbps CAN

// CAN Message IDs (matching automotive standards)
#define CAN_ID_ENGINE_RPM       0x0CF00400UL    // Engine RPM (J1939 PGN 61444)
#define CAN_ID_ENGINE_TEMP      0x0CFEE400UL    // Engine Temperature  
#define CAN_ID_VEHICLE_SPEED    0x0CFEF400UL    // Vehicle Speed
#define CAN_ID_DOOR_STATUS      0x18FF5001UL    // Door status (custom)
#define CAN_ID_LIGHTING_CTRL    0x18FF5002UL    // Lighting control
#define CAN_ID_SECURITY_STATUS  0x18FF5003UL    // Security status

// GPIO Pin definitions
#define RED_LED_PIN     18   // PTB18 - Red LED
#define GREEN_LED_PIN   19   // PTB19 - Green LED  
#define BLUE_LED_PIN    1    // PTD1  - Blue LED

// Touch Slider
#define TOUCH_THRESHOLD 1000

// Vehicle state structure
typedef struct {
    uint16_t engine_rpm;
    uint8_t engine_temp;
    uint16_t vehicle_speed;
    uint8_t door_status;        // Bit field: [bit0=driver, bit1=passenger, bit2=rear_left, bit3=rear_right]
    uint8_t lighting_status;    // Bit field: [bit0=headlights, bit1=interior, bit2=brake]
    uint8_t security_status;    // 0=disarmed, 1=armed, 2=alarm
} vehicle_state_t;

volatile vehicle_state_t g_vehicle_state = {0};
volatile uint32_t g_system_tick = 0;

// Function prototypes
void SystemInit(void);
void GPIO_Init(void);
void CAN_Init(void);
void Timer_Init(void);
void Touch_Init(void);
void LED_Update(void);
void CAN_ProcessMessages(void);
void Send_DoorStatus(void);
void Send_SecurityStatus(void);
uint16_t Touch_Read(void);

/*
 * Main application entry point
 */
int main(void) {
    // Initialize system
    SystemInit();
    GPIO_Init();
    CAN_Init();
    Timer_Init();
    Touch_Init();
    
    // Startup sequence - indicate BCM ready
    for(int i = 0; i < 3; i++) {
        GPIOB->PSOR = (1 << RED_LED_PIN);   // Red ON
        for(volatile int j = 0; j < 1000000; j++);
        GPIOB->PCOR = (1 << RED_LED_PIN);   // Red OFF
        for(volatile int j = 0; j < 500000; j++);
    }
    
    printf("KL25Z Body Control Module Started\n");
    printf("System Clock: %d Hz\n", SYSTEM_CLOCK_HZ);
    printf("CAN Baudrate: %d bps\n", CAN_BAUDRATE);
    
    // Main control loop
    while(1) {
        // Process CAN messages from S32K312 Engine ECU
        CAN_ProcessMessages();
        
        // Update LED status based on vehicle state
        LED_Update();
        
        // Read touch slider for user input
        uint16_t touch_value = Touch_Read();
        if(touch_value > TOUCH_THRESHOLD) {
            // Touch detected - simulate door unlock
            g_vehicle_state.door_status = 0x0F;  // All doors unlocked
            g_vehicle_state.security_status = 0; // Disarm security
            Send_DoorStatus();
            Send_SecurityStatus();
        }
        
        // Periodic status transmission (every 100ms)
        static uint32_t last_tx_time = 0;
        if((g_system_tick - last_tx_time) >= 100) {
            Send_DoorStatus();
            Send_SecurityStatus();
            last_tx_time = g_system_tick;
        }
        
        // Small delay
        for(volatile int i = 0; i < 10000; i++);
    }
}

/*
 * Initialize system clocks and peripherals
 */
void SystemInit(void) {
    // Enable clock gating for all required modules
    SIM->SCGC5 |= (SIM_SCGC5_PORTB_MASK | SIM_SCGC5_PORTC_MASK | 
                   SIM_SCGC5_PORTD_MASK | SIM_SCGC5_PORTE_MASK);
    SIM->SCGC6 |= SIM_SCGC6_CAN0_MASK;
    SIM->SCGC6 |= SIM_SCGC6_PIT_MASK;
    
    // Configure clock for 48MHz operation
    // (Simplified - in production use proper clock configuration)
}

/*
 * Initialize GPIO for LEDs and other I/O
 */
void GPIO_Init(void) {
    // Configure RGB LED pins
    PORTB->PCR[RED_LED_PIN] = PORT_PCR_MUX(1);    // RED LED (PTB18)
    PORTB->PCR[GREEN_LED_PIN] = PORT_PCR_MUX(1);  // GREEN LED (PTB19)
    PORTD->PCR[BLUE_LED_PIN] = PORT_PCR_MUX(1);   // BLUE LED (PTD1)
    
    // Set as outputs
    GPIOB->PDDR |= (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    GPIOD->PDDR |= (1 << BLUE_LED_PIN);
    
    // Turn off all LEDs initially (LEDs are active low)
    GPIOB->PSOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    GPIOD->PSOR = (1 << BLUE_LED_PIN);
}

/*
 * Initialize CAN0 module for communication with S32K312
 */
void CAN_Init(void) {
    // Enable CAN0 clock
    SIM->SCGC6 |= SIM_SCGC6_CAN0_MASK;
    
    // Configure CAN pins (assume CAN0: PTE24=RX, PTE25=TX)
    PORTE->PCR[24] = PORT_PCR_MUX(2);  // CAN0_RX
    PORTE->PCR[25] = PORT_PCR_MUX(2);  // CAN0_TX
    
    // Enter freeze mode to configure
    CAN0->MCR |= CAN_MCR_FRZ_MASK;
    CAN0->MCR |= CAN_MCR_HALT_MASK;
    while(!(CAN0->MCR & CAN_MCR_FRZACK_MASK));
    
    // Configure timing for 250kbps @ 48MHz
    CAN0->CTRL1 = CAN_CTRL1_PROPSEG(2) | CAN_CTRL1_RJW(0) | 
                  CAN_CTRL1_PSEG1(3) | CAN_CTRL1_PSEG2(3) | 
                  CAN_CTRL1_PRESDIV(19);  // 48MHz/(20*12) = 200kHz time quantum
    
    // Configure receive filters for engine data
    CAN0->RXIMR[0] = 0x1FFFFFFF;  // Exact match filter
    
    // Exit freeze mode
    CAN0->MCR &= ~(CAN_MCR_FRZ_MASK | CAN_MCR_HALT_MASK);
    while(CAN0->MCR & CAN_MCR_FRZACK_MASK);
    
    printf("CAN0 Initialized for 250kbps communication\n");
}

/*
 * Initialize periodic timer for system tick
 */
void Timer_Init(void) {
    // Enable PIT clock
    SIM->SCGC6 |= SIM_SCGC6_PIT_MASK;
    
    // Enable PIT module
    PIT->MCR = 0;
    
    // Configure PIT0 for 1ms interrupt
    PIT->CHANNEL[0].LDVAL = (SYSTEM_CLOCK_HZ / 1000) - 1;  // 1ms period
    PIT->CHANNEL[0].TCTRL = PIT_TCTRL_TIE_MASK | PIT_TCTRL_TEN_MASK;
    
    // Enable PIT0 interrupt
    NVIC_EnableIRQ(PIT_IRQn);
}

/*
 * Initialize capacitive touch sensor
 */
void Touch_Init(void) {
    // Enable TSI clock
    SIM->SCGC5 |= SIM_SCGC5_TSI_MASK;
    
    // Configure TSI for electrode scanning
    TSI0->GENCS = TSI_GENCS_MODE(0) | TSI_GENCS_REFCHRG(3) | 
                  TSI_GENCS_DVOLT(0) | TSI_GENCS_EXTCHRG(3) | 
                  TSI_GENCS_PS(3) | TSI_GENCS_NSCN(10) | 
                  TSI_GENCS_TSIEN_MASK;
}

/*
 * Update RGB LED based on vehicle status
 */
void LED_Update(void) {
    // LED Color coding:
    // GREEN: Normal operation, security disarmed
    // BLUE:  Security armed  
    // RED:   Engine running or security alarm
    // YELLOW: Doors unlocked
    
    // Turn off all LEDs first
    GPIOB->PSOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    GPIOD->PSOR = (1 << BLUE_LED_PIN);
    
    if(g_vehicle_state.security_status == 2) {
        // Security alarm - flash red
        if((g_system_tick % 500) < 250) {
            GPIOB->PCOR = (1 << RED_LED_PIN);  // Red ON
        }
    }
    else if(g_vehicle_state.engine_rpm > 0) {
        // Engine running - steady red
        GPIOB->PCOR = (1 << RED_LED_PIN);
    }
    else if(g_vehicle_state.security_status == 1) {
        // Security armed - blue
        GPIOD->PCOR = (1 << BLUE_LED_PIN);
    }
    else if(g_vehicle_state.door_status != 0) {
        // Doors unlocked - yellow (red + green)
        GPIOB->PCOR = (1 << RED_LED_PIN) | (1 << GREEN_LED_PIN);
    }
    else {
        // Normal operation - green
        GPIOB->PCOR = (1 << GREEN_LED_PIN);
    }
}

/*
 * Process incoming CAN messages from S32K312 Engine ECU
 */
void CAN_ProcessMessages(void) {
    // Check for received messages
    if(CAN0->IFLAG1 & (1 << 0)) {  // Message buffer 0
        uint32_t can_id = CAN0->MB[0].ID >> 18;  // Extract 29-bit ID
        uint32_t dlc = (CAN0->MB[0].CS >> 16) & 0xF;
        uint8_t data[8];
        
        // Extract data bytes
        data[0] = (CAN0->MB[0].WORD0 >> 24) & 0xFF;
        data[1] = (CAN0->MB[0].WORD0 >> 16) & 0xFF;
        data[2] = (CAN0->MB[0].WORD0 >> 8) & 0xFF;
        data[3] = (CAN0->MB[0].WORD0) & 0xFF;
        data[4] = (CAN0->MB[0].WORD1 >> 24) & 0xFF;
        data[5] = (CAN0->MB[0].WORD1 >> 16) & 0xFF;
        data[6] = (CAN0->MB[0].WORD1 >> 8) & 0xFF;
        data[7] = (CAN0->MB[0].WORD1) & 0xFF;
        
        // Process based on message ID
        switch(can_id) {
            case CAN_ID_ENGINE_RPM:
                g_vehicle_state.engine_rpm = (data[3] << 8) | data[4];
                break;
                
            case CAN_ID_ENGINE_TEMP:
                g_vehicle_state.engine_temp = data[0];
                break;
                
            case CAN_ID_VEHICLE_SPEED:
                g_vehicle_state.vehicle_speed = (data[1] << 8) | data[2];
                break;
        }
        
        // Clear interrupt flag
        CAN0->IFLAG1 |= (1 << 0);
    }
}

/*
 * Send door status message to S32K312
 */
void Send_DoorStatus(void) {
    // Find available message buffer
    if(CAN0->ESR1 & CAN_ESR1_TX1_MASK) {
        return;  // Transmit buffer busy
    }
    
    // Configure message buffer for transmission
    CAN0->MB[1].CS = CAN_CS_CODE(0x8);  // TX inactive
    CAN0->MB[1].ID = CAN_ID_DOOR_STATUS << 18;
    CAN0->MB[1].WORD0 = (g_vehicle_state.door_status << 24);
    CAN0->MB[1].WORD1 = 0;
    CAN0->MB[1].CS = CAN_CS_CODE(0xC) | CAN_CS_DLC(1);  // TX once
}

/*
 * Send security status message to S32K312  
 */
void Send_SecurityStatus(void) {
    if(CAN0->ESR1 & CAN_ESR1_TX2_MASK) {
        return;  // Transmit buffer busy
    }
    
    CAN0->MB[2].CS = CAN_CS_CODE(0x8);  // TX inactive
    CAN0->MB[2].ID = CAN_ID_SECURITY_STATUS << 18;
    CAN0->MB[2].WORD0 = (g_vehicle_state.security_status << 24);
    CAN0->MB[2].WORD1 = 0;
    CAN0->MB[2].CS = CAN_CS_CODE(0xC) | CAN_CS_DLC(1);  // TX once
}

/*
 * Read capacitive touch slider value
 */
uint16_t Touch_Read(void) {
    // Start scan on electrode 10 (slider)
    TSI0->DATA = TSI_DATA_TSICH(10) | TSI_DATA_SWTS_MASK;
    
    // Wait for scan completion
    while(!(TSI0->GENCS & TSI_GENCS_EOSF_MASK));
    
    // Clear end of scan flag
    TSI0->GENCS |= TSI_GENCS_EOSF_MASK;
    
    // Return scan count
    return TSI0->DATA & TSI_DATA_TSICNT_MASK;
}

/*
 * PIT0 interrupt handler - 1ms system tick
 */
void PIT_IRQHandler(void) {
    // Clear interrupt flag
    PIT->CHANNEL[0].TFLG = PIT_TFLG_TIF_MASK;
    
    // Increment system tick counter
    g_system_tick++;
}

/*
 * CAN0 interrupt handler
 */
void CAN0_ORed_Message_buffer_IRQHandler(void) {
    // Handle CAN interrupts if needed
    // For this demo, polling is sufficient
}

// Low-level printf support (optional)
void _putchar(char character) {
    // Could implement UART output here for debugging
    (void)character;
}