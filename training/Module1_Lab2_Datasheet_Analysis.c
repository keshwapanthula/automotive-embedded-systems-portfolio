/**
 * @file Module1_Lab2_Datasheet_Analysis.c
 * @brief Lab 1.2 - Advanced Datasheet Analysis and Pin Configuration
 * @version 1.0
 * @date 2026-02-03
 * 
 * AUTOSAR Training Module 1 - Week 1
 * Lab Exercise: Deep Datasheet Analysis and Practical Pin Configuration
 * 
 * Learning Objectives:
 * - Master S32K312 reference manual navigation
 * - Understand pin multiplexing and configuration
 * - Practice electrical characteristics interpretation
 * - Implement complex peripheral configurations
 * - Develop professional datasheet reading skills
 */

/* S32K312 SDK includes */
#include "S32K312.h"
#include <stdint.h>
#include <stdbool.h>

/*==================================================================================================
*                                    DATASHEET ANALYSIS TRAINING
==================================================================================================*/

/*
 * TRAINING SECTION 2.1: PIN MULTIPLEXING MASTERY
 * 
 * S32K312 Pin Multiplexing Features:
 * - Each pin supports up to 8 alternative functions (ALT0-ALT7)
 * - ALT0: Always GPIO functionality
 * - ALT1-ALT7: Peripheral-specific functions
 * - Pin Control Register (PCR) configures multiplexing
 * - Drive strength, pull-up/down, and slew rate control
 */

/* Pin configuration structure based on datasheet analysis */
typedef struct {
    uint8_t port;                  /* Port identifier (A, B, C, D, E) */
    uint8_t pin;                   /* Pin number (0-31) */
    uint8_t mux_alt;              /* Alternative function (0-7) */
    uint8_t pull_config;          /* Pull resistor configuration */
    uint8_t drive_strength;       /* Output drive strength */
    uint8_t slew_rate;            /* Slew rate control */
    uint32_t electrical_params;   /* Electrical characteristics */
} DatasheetPinConfig_t;

/* Example pin configurations based on datasheet analysis */
static const DatasheetPinConfig_t lab2_pin_configs[] = {
    /* PTA0 - JTAG_TMS/SWD_DIO */
    {
        .port = 0,                /* Port A */
        .pin = 0,
        .mux_alt = 7,            /* ALT7: JTAG/SWD function */
        .pull_config = 1,        /* Pull-up enabled */
        .drive_strength = 0,     /* Low drive strength */
        .slew_rate = 0,          /* Slow slew rate */
        .electrical_params = 0x00010000UL /* Debug interface params */
    },
    
    /* PTC29 - LED0 (Red LED) */
    {
        .port = 2,                /* Port C */
        .pin = 29,
        .mux_alt = 1,            /* ALT1: GPIO function */
        .pull_config = 0,        /* No pull resistor */
        .drive_strength = 1,     /* High drive strength for LED */
        .slew_rate = 0,          /* Slow slew rate */
        .electrical_params = 0x00020000UL /* LED drive params */
    },
    
    /* PTB16 - LPUART0_TX */
    {
        .port = 1,                /* Port B */
        .pin = 16,
        .mux_alt = 3,            /* ALT3: LPUART0_TX */
        .pull_config = 0,        /* No pull resistor */
        .drive_strength = 1,     /* High drive strength */
        .slew_rate = 1,          /* Fast slew rate for UART */
        .electrical_params = 0x00030000UL /* UART electrical params */
    }
};

#define LAB2_PIN_CONFIG_COUNT (sizeof(lab2_pin_configs) / sizeof(lab2_pin_configs[0]))

/**
 * @brief Analyze pin multiplexing from datasheet
 */
void Lab2_AnalyzePinMultiplexing(void)
{
    /*
     * DATASHEET EXERCISE: Pin Multiplexing Table Analysis
     * 
     * Students must use S32K312 reference manual:
     * - Chapter 5: Signal Multiplexing and Pin Assignment
     * - Table 5-1: S32K312 Signal Multiplexing (Part 1)
     * - Table 5-2: S32K312 Signal Multiplexing (Part 2)
     */
    
    for (uint8_t i = 0; i < LAB2_PIN_CONFIG_COUNT; i++) {
        const DatasheetPinConfig_t* config = &lab2_pin_configs[i];
        
        /* Students analyze: Why was this ALT function chosen? */
        /* Students document: What other functions are available? */
        /* Students verify: Electrical compatibility with application */
        
        (void)config; /* Prevent compiler warning */
    }
}

/*
 * TRAINING SECTION 2.2: ELECTRICAL CHARACTERISTICS ANALYSIS
 * 
 * Key Electrical Parameters from Datasheet:
 * - Operating voltage range: 1.71V to 5.5V
 * - GPIO output current: ±10mA typical, ±20mA maximum
 * - Input voltage levels: VIL = 0.3*VDD, VIH = 0.7*VDD
 * - Power consumption: Various modes from µA to mA range
 */

typedef struct {
    float vdd_min;                /* Minimum operating voltage */
    float vdd_max;                /* Maximum operating voltage */
    float vil_threshold;          /* Input low voltage threshold */
    float vih_threshold;          /* Input high voltage threshold */
    float iol_max;               /* Maximum output low current */
    float ioh_max;               /* Maximum output high current */
    float temp_min;              /* Minimum operating temperature */
    float temp_max;              /* Maximum operating temperature */
} ElectricalCharacteristics_t;

static const ElectricalCharacteristics_t lab2_electrical_specs = {
    .vdd_min = 1.71f,           /* Volts */
    .vdd_max = 5.5f,            /* Volts */
    .vil_threshold = 0.3f,      /* Fraction of VDD */
    .vih_threshold = 0.7f,      /* Fraction of VDD */
    .iol_max = 20.0f,          /* mA (sink current) */
    .ioh_max = -20.0f,         /* mA (source current) */
    .temp_min = -40.0f,        /* Celsius */
    .temp_max = 150.0f         /* Celsius (junction temperature) */
};

/**
 * @brief Analyze electrical characteristics for design verification
 */
void Lab2_AnalyzeElectricalCharacteristics(void)
{
    /*
     * DATASHEET EXERCISE: Electrical Characteristics Analysis
     * 
     * Students must use S32K312 reference manual:
     * - Chapter 30: Electrical Characteristics
     * - Table 30-1: Absolute Maximum Ratings
     * - Table 30-15: GPIO Characteristics
     * - Table 30-16: GPIO AC Characteristics
     */
    
    /* Calculate actual voltage thresholds for 3.3V operation */
    const float operating_voltage = 3.3f;
    float vil_actual = lab2_electrical_specs.vil_threshold * operating_voltage;
    float vih_actual = lab2_electrical_specs.vih_threshold * operating_voltage;
    
    /* LED current calculation for PTC29 */
    const float led_forward_voltage = 2.0f;  /* Typical red LED */
    const float led_series_resistance = 330.0f; /* Ohms */
    float led_current = (operating_voltage - led_forward_voltage) / led_series_resistance;
    
    /* Verify GPIO current capability */
    bool current_within_limits = (led_current <= lab2_electrical_specs.iol_max / 1000.0f);
    
    /* Students must verify these calculations match datasheet values */
    (void)vil_actual;
    (void)vih_actual;
    (void)led_current;
    (void)current_within_limits;
}

/*
 * TRAINING SECTION 2.3: REGISTER CONFIGURATION FROM DATASHEET
 * 
 * Port Control Register (PCR) Bit Fields:
 * - Bits 10-8: MUX (Pin Multiplexing)
 * - Bit 2: PE (Pull Enable)  
 * - Bit 1: PS (Pull Select)
 * - Bit 6: DSE (Drive Strength Enable)
 * - Bit 5: PFE (Passive Filter Enable)
 * - Bit 4: SRE (Slew Rate Enable)
 */

/* PCR bit field definitions based on datasheet */
#define PCR_MUX_SHIFT    (8U)
#define PCR_MUX_MASK     (0x07U << PCR_MUX_SHIFT)
#define PCR_DSE_SHIFT    (6U)
#define PCR_DSE_MASK     (0x01U << PCR_DSE_SHIFT)
#define PCR_SRE_SHIFT    (2U)
#define PCR_SRE_MASK     (0x01U << PCR_SRE_SHIFT)
#define PCR_PE_SHIFT     (1U)
#define PCR_PE_MASK      (0x01U << PCR_PE_SHIFT)
#define PCR_PS_SHIFT     (0U)
#define PCR_PS_MASK      (0x01U << PCR_PS_SHIFT)

typedef struct {
    volatile uint32_t* pcr_address;    /* PCR register address */
    uint32_t current_value;            /* Current register value */
    uint32_t configured_value;         /* Desired configuration value */
    bool configuration_valid;          /* Configuration validity check */
} RegisterAnalysis_t;

/**
 * @brief Configure registers based on datasheet analysis
 */
void Lab2_ConfigureRegistersFromDatasheet(void)
{
    /*
     * DATASHEET EXERCISE: Register Configuration
     * 
     * Students must use S32K312 reference manual:
     * - Chapter 14: Port Control and Interrupts (PORT)
     * - Register description: Port Pin Control Register (PCR)
     * - Bit field definitions and allowed values
     */
    
    /* Example: Configure PTC29 for GPIO output (LED control) */
    RegisterAnalysis_t ptc29_analysis = {0};
    
    /* Calculate PCR value from datasheet specifications */
    uint32_t ptc29_pcr_value = 0;
    ptc29_pcr_value |= (1U << PCR_MUX_SHIFT);    /* MUX = 1 (GPIO) */
    ptc29_pcr_value |= (1U << PCR_DSE_SHIFT);    /* DSE = 1 (High drive) */
    ptc29_pcr_value &= ~(1U << PCR_PE_SHIFT);    /* PE = 0 (No pull) */
    ptc29_pcr_value &= ~(1U << PCR_SRE_SHIFT);   /* SRE = 0 (Slow slew) */
    
    ptc29_analysis.configured_value = ptc29_pcr_value;
    ptc29_analysis.configuration_valid = true;
    
    /* Students implement actual register writes */
    /* ptc29_analysis.pcr_address = &PORTC->PCR[29]; */
    /* *ptc29_analysis.pcr_address = ptc29_analysis.configured_value; */
    
    (void)ptc29_analysis; /* For debugger inspection */
}

/*
 * TRAINING SECTION 2.4: POWER MANAGEMENT DATASHEET ANALYSIS
 * 
 * S32K312 Power Modes from Datasheet:
 * - RUN: Full performance mode
 * - WAIT: CPU stopped, peripherals active
 * - STOP: Most clocks stopped, SRAM retained
 * - STANDBY: Lowest power, minimal wake sources
 */

typedef struct {
    uint32_t run_mode_current;         /* µA */
    uint32_t wait_mode_current;        /* µA */
    uint32_t stop_mode_current;        /* µA */
    uint32_t standby_mode_current;     /* µA */
    uint32_t wake_up_time_us;          /* Wake-up time in microseconds */
} PowerAnalysis_t;

static const PowerAnalysis_t lab2_power_analysis = {
    .run_mode_current = 15000UL,       /* 15 mA typical @ 160MHz */
    .wait_mode_current = 8000UL,       /* 8 mA typical */
    .stop_mode_current = 150UL,        /* 150 µA typical */
    .standby_mode_current = 5UL,       /* 5 µA typical */
    .wake_up_time_us = 100UL           /* 100 µs typical from STOP */
};

/**
 * @brief Analyze power consumption characteristics
 */
void Lab2_AnalyzePowerCharacteristics(void)
{
    /*
     * DATASHEET EXERCISE: Power Management Analysis
     * 
     * Students must use S32K312 reference manual:
     * - Chapter 9: Power Management
     * - Table 30-8: Power Consumption Characteristics
     * - Figure 9-1: Power Mode Transition Diagram
     */
    
    /* Calculate battery life for different scenarios */
    const uint32_t battery_capacity_mah = 2000UL; /* 2000 mAh battery */
    
    /* Scenario 1: Always RUN mode */
    uint32_t run_mode_hours = (battery_capacity_mah * 1000UL) / lab2_power_analysis.run_mode_current;
    
    /* Scenario 2: 90% STOP, 10% RUN */
    uint32_t average_current = (lab2_power_analysis.stop_mode_current * 90UL + 
                               lab2_power_analysis.run_mode_current * 10UL) / 100UL;
    uint32_t mixed_mode_hours = (battery_capacity_mah * 1000UL) / average_current;
    
    /* Students calculate optimal power management strategy */
    (void)run_mode_hours;
    (void)mixed_mode_hours;
}

/*==================================================================================================
*                                    PRACTICAL EXERCISES
==================================================================================================*/

/**
 * @brief Exercise 1: Pin Configuration Challenge
 */
void Lab2_Exercise_PinConfigurationChallenge(void)
{
    /*
     * CHALLENGE: Configure LPUART0 for serial communication
     * 
     * Requirements from datasheet analysis:
     * - PTB16: LPUART0_TX (ALT3)
     * - PTB17: LPUART0_RX (ALT3)  
     * - High drive strength for reliable communication
     * - Fast slew rate for clean signal edges
     * - Pull-up on RX for idle state
     */
    
    typedef struct {
        uint8_t pin_number;
        uint8_t alt_function;
        uint8_t pull_config;
        uint8_t drive_strength;
        uint8_t slew_rate;
        uint32_t calculated_pcr_value;
    } UartPinConfig_t;
    
    /* Students fill in based on datasheet analysis */
    UartPinConfig_t lpuart_tx_config = {
        .pin_number = 16,
        .alt_function = 3,          /* From mux table */
        .pull_config = 0,           /* No pull on TX */
        .drive_strength = 1,        /* High drive */
        .slew_rate = 1,            /* Fast slew */
        .calculated_pcr_value = 0   /* Student calculates */
    };
    
    UartPinConfig_t lpuart_rx_config = {
        .pin_number = 17,
        .alt_function = 3,          /* From mux table */
        .pull_config = 1,           /* Pull-up on RX */
        .drive_strength = 0,        /* Standard drive */
        .slew_rate = 1,            /* Fast slew */
        .calculated_pcr_value = 0   /* Student calculates */
    };
    
    /* Students calculate PCR values manually */
    lpuart_tx_config.calculated_pcr_value = (3U << 8) | (1U << 6) | (1U << 2);
    lpuart_rx_config.calculated_pcr_value = (3U << 8) | (1U << 1) | (1U << 2);
    
    (void)lpuart_tx_config;
    (void)lpuart_rx_config;
}

/**
 * @brief Exercise 2: CAN Bus Pin Analysis
 */
void Lab2_Exercise_CANBusAnalysis(void)
{
    /*
     * AUTOMOTIVE CHALLENGE: Configure CAN0 interface
     * 
     * CAN Bus requirements:
     * - Differential signaling (CAN_H, CAN_L)
     * - 5V tolerance for automotive applications
     * - EMC considerations for noise immunity
     */
    
    typedef struct {
        const char* signal_name;
        uint8_t port;
        uint8_t pin;
        uint8_t alt_function;
        bool five_volt_tolerant;
        bool emc_compliant;
    } CANPinAnalysis_t;
    
    /* Students research CAN pins from datasheet */
    CANPinAnalysis_t can0_pins[] = {
        /* CAN0_TX */
        {
            .signal_name = "CAN0_TX",
            .port = 1,              /* Port B */
            .pin = 13,              /* PTB13 */
            .alt_function = 3,       /* ALT3 - from datasheet */
            .five_volt_tolerant = true,  /* Automotive requirement */
            .emc_compliant = true        /* EMC design verified */
        },
        /* CAN0_RX */
        {
            .signal_name = "CAN0_RX",
            .port = 1,              /* Port B */
            .pin = 12,              /* PTB12 */
            .alt_function = 3,       /* ALT3 - from datasheet */
            .five_volt_tolerant = true,  /* Automotive requirement */
            .emc_compliant = true        /* EMC design verified */
        }
    };
    
    /* Students verify automotive electrical requirements */
    for (uint8_t i = 0; i < 2; i++) {
        const CANPinAnalysis_t* pin = &can0_pins[i];
        
        /* Check: Does this pin meet automotive voltage requirements? */
        /* Check: Is EMC filtering adequate for automotive environment? */
        /* Check: Are pull-up/down resistors needed? */
        
        (void)pin; /* For debugger inspection */
    }
}

/**
 * @brief Exercise 3: Real-time System Pin Planning
 */
void Lab2_Exercise_RealtimeSystemPlanning(void)
{
    /*
     * SYSTEM DESIGN CHALLENGE: Plan complete automotive ECU pin assignment
     * 
     * ECU Requirements:
     * - CAN communication (2 channels)
     * - UART debug interface  
     * - SPI sensor interface
     * - PWM outputs for actuators (4 channels)
     * - Digital inputs for sensors (8 channels)
     * - Analog inputs for measurements (4 channels)
     */
    
    typedef struct {
        const char* function_name;
        const char* signal_name;
        uint8_t port;
        uint8_t pin;
        uint8_t alt_function;
        bool assigned;
        const char* conflict_note;
    } ECUPinAssignment_t;
    
    /* Students create complete pin assignment table */
    static ECUPinAssignment_t ecu_pin_plan[] = {
        {"CAN0_TX", "CAN0_TX", 1, 13, 3, true, "No conflicts"},
        {"CAN0_RX", "CAN0_RX", 1, 12, 3, true, "No conflicts"},
        {"DEBUG_TX", "LPUART0_TX", 1, 16, 3, true, "No conflicts"},
        {"DEBUG_RX", "LPUART0_RX", 1, 17, 3, true, "No conflicts"},
        {"SPI_CLK", "LPSPI0_SCK", 0, 16, 2, false, "Check availability"},
        {"SPI_MOSI", "LPSPI0_SOUT", 0, 17, 2, false, "Check availability"},
        {"SPI_MISO", "LPSPI0_SIN", 0, 18, 2, false, "Check availability"},
        {"PWM_CH1", "FTM0_CH0", 2, 24, 4, false, "Student assigns"},
        /* Students complete remaining assignments */
    };
    
    /* Pin assignment validation */
    uint8_t total_pins = sizeof(ecu_pin_plan) / sizeof(ecu_pin_plan[0]);
    uint8_t assigned_pins = 0;
    
    for (uint8_t i = 0; i < total_pins; i++) {
        if (ecu_pin_plan[i].assigned) {
            assigned_pins++;
        }
    }
    
    /* Students must achieve 100% assignment without conflicts */
    (void)assigned_pins;
}

/*==================================================================================================
*                                    MAIN LAB FUNCTION  
==================================================================================================*/

/**
 * @brief Main function for Lab 1.2 - Advanced Datasheet Analysis
 */
int main(void)
{
    /* Section 1: Pin Multiplexing Analysis */
    Lab2_AnalyzePinMultiplexing();
    
    /* Section 2: Electrical Characteristics Study */
    Lab2_AnalyzeElectricalCharacteristics();
    
    /* Section 3: Register Configuration Practice */
    Lab2_ConfigureRegistersFromDatasheet();
    
    /* Section 4: Power Management Analysis */
    Lab2_AnalyzePowerCharacteristics();
    
    /* Practical Exercises */
    Lab2_Exercise_PinConfigurationChallenge();
    Lab2_Exercise_CANBusAnalysis();
    Lab2_Exercise_RealtimeSystemPlanning();
    
    /* Main loop for continuous operation and debugging */
    while (1) {
        /* Students use this time to:
         * 1. Practice datasheet navigation
         * 2. Verify pin configurations  
         * 3. Calculate electrical parameters
         * 4. Document design decisions
         */
        
        /* Delay for observation */
        for (volatile uint32_t i = 0; i < 200000UL; i++) {
            /* Delay loop allows time for analysis */
        }
    }
    
    return 0;
}

/*==================================================================================================
*                                    LAB COMPLETION CHECKLIST
==================================================================================================*/

/*
 * LAB 1.2 LEARNING OUTCOMES VERIFICATION:
 * 
 * ✅ Datasheet Navigation Mastery
 *    □ Can quickly locate pin multiplexing tables
 *    □ Understands electrical characteristics tables
 *    □ Familiar with register bit field descriptions
 *    □ Comfortable with timing diagrams interpretation
 * 
 * ✅ Pin Configuration Expertise  
 *    □ Can calculate PCR values manually
 *    □ Understands alternative function selection
 *    □ Knows when to use pull-up/down resistors
 *    □ Considers drive strength requirements
 * 
 * ✅ Electrical Design Validation
 *    □ Can verify voltage level compatibility
 *    □ Understands current sourcing/sinking limits
 *    □ Considers EMC and automotive requirements
 *    □ Calculates power consumption accurately
 * 
 * ✅ System Design Integration
 *    □ Can plan complete ECU pin assignments
 *    □ Identifies potential pin conflicts
 *    □ Balances electrical and functional requirements
 *    □ Documents design decisions professionally
 * 
 * NEXT LAB: Lab 1.3 - Embedded C Programming Foundations
 * Focus: MISRA-C compliance, safety-critical programming practices
 */