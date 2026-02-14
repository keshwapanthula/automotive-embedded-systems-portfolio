/**
 * @file epowertrain_cdd_battery.c
 * @brief Battery Safety Complex Device Driver - CDD Layer
 * @details Safety-critical functions that bypass normal AUTOSAR layers
 * 
 * INTERVIEW DEMONSTRATION:
 * - Why use CDD? Real-time safety requirements
 * - Direct GPIO access for emergency response
 * - ISO 26262 ASIL compliance considerations
 * - 10ms emergency response requirement
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>

/* AUTOSAR Standard Types */
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef float float32;
typedef bool boolean;
#define TRUE  true
#define FALSE false

/* Safety Thresholds for E-Powertrain Battery Pack */
#define PACK_VOLTAGE_MIN_V      280.0f    // 280V minimum (96S * 2.9V/cell)
#define PACK_VOLTAGE_MAX_V      420.0f    // 420V maximum (96S * 4.35V/cell)
#define PACK_CURRENT_MAX_A      400.0f    // 400A maximum discharge
#define PACK_CURRENT_CHARGE_MAX_A  200.0f // 200A maximum charge
#define CELL_TEMP_MAX_C         60.0f     // 60°C maximum temperature
#define CELL_TEMP_MIN_C        -20.0f     // -20°C minimum temperature
#define ISOLATION_MIN_KOHM      100.0f    // 100kΩ minimum isolation

/* Emergency Response Time Requirements */
#define EMERGENCY_RESPONSE_MS   10U       // Must respond within 10ms
#define FAULT_DEBOUNCE_MS       5U        // 5ms debounce for noise

/* Simulated GPIO Registers (Direct Hardware Access) */
#define GPIO_BASE_ADDR          0x40020000U
#define GPIO_ODR_OFFSET         0x14U
#define CONTACTOR_PRECHARGE_PIN 0
#define CONTACTOR_POSITIVE_PIN  1
#define CONTACTOR_NEGATIVE_PIN  2

/* Battery State Machine */
typedef enum {
    BATTERY_STATE_INIT = 0,
    BATTERY_STATE_PRECHARGE,
    BATTERY_STATE_READY,
    BATTERY_STATE_FAULT,
    BATTERY_STATE_EMERGENCY
} Battery_StateType;

/* Safety Monitoring Structure */
typedef struct {
    float32 packVoltage;
    float32 packCurrent;
    float32 maxCellTemp;
    float32 minCellTemp;
    float32 isolationResistance;
    uint32 faultFlags;
    uint32 lastUpdateTime;
} Battery_SafetyDataType;

/* Fault Flag Definitions */
#define FAULT_OVERVOLTAGE       (1U << 0)
#define FAULT_UNDERVOLTAGE      (1U << 1)
#define FAULT_OVERCURRENT       (1U << 2)
#define FAULT_OVERTEMPERATURE   (1U << 3)
#define FAULT_UNDERTEMPERATURE  (1U << 4)
#define FAULT_ISOLATION         (1U << 5)
#define FAULT_CAN_TIMEOUT       (1U << 6)
#define FAULT_CONTACTOR_WELD    (1U << 7)

static Battery_StateType batteryState = BATTERY_STATE_INIT;
static Battery_SafetyDataType safetyData;
static uint32 prechargeStartTime = 0;
static boolean cddInitialized = FALSE;

/* Function prototypes */
void CDD_BatterySafety_OpenAllContactors(void);

/* Simulated time function */
static uint32 GetCurrentTimeMs(void) {
    return (uint32)(clock() * 1000 / CLOCKS_PER_SEC);
}

/**
 * @brief Initialize Battery Safety CDD
 * @details Sets up safety monitoring and contactor control
 */
void CDD_BatterySafety_Init(void) {
    printf("=== CDD Battery Safety Initialization ===\n");
    
    /* Initialize safety data structure */
    safetyData.packVoltage = 0.0f;
    safetyData.packCurrent = 0.0f;
    safetyData.maxCellTemp = 25.0f;
    safetyData.minCellTemp = 25.0f;
    safetyData.isolationResistance = 500.0f;  // Good isolation
    safetyData.faultFlags = 0;
    safetyData.lastUpdateTime = GetCurrentTimeMs();
    
    /* Initialize contactor states (all open) */
    CDD_BatterySafety_OpenAllContactors();
    
    /* Set initial state */
    batteryState = BATTERY_STATE_INIT;
    cddInitialized = TRUE;
    
    printf("[CDD-BATTERY] ✓ Safety monitoring initialized\n");
    printf("[CDD-BATTERY] ✓ All contactors opened (safe state)\n\n");
}

/**
 * @brief Emergency battery disconnect - CRITICAL SAFETY FUNCTION
 * @details Must execute within 10ms for functional safety compliance
 * 
 * INTERVIEW TALKING POINTS:
 * - Bypasses all AUTOSAR abstraction layers
 * - Direct memory-mapped register access
 * - Deterministic execution time
 * - ASIL-C/D safety requirement
 */
void CDD_BatterySafety_EmergencyDisconnect(void) {
    uint32 startTime = GetCurrentTimeMs();
    
    /* CRITICAL: Direct GPIO register access - no function calls! */
    /* This bypasses all AUTOSAR layers for guaranteed response time */
    volatile uint32* gpio_odr = (volatile uint32*)(GPIO_BASE_ADDR + GPIO_ODR_OFFSET);
    
    /* Clear all contactor control pins simultaneously */
    *gpio_odr &= ~((1U << CONTACTOR_POSITIVE_PIN) | 
                   (1U << CONTACTOR_NEGATIVE_PIN) | 
                   (1U << CONTACTOR_PRECHARGE_PIN));
    
    /* Update state immediately */
    batteryState = BATTERY_STATE_EMERGENCY;
    safetyData.faultFlags |= FAULT_OVERCURRENT; // Mark the fault
    
    uint32 responseTime = GetCurrentTimeMs() - startTime;
    
    printf("[CDD-SAFETY] 🚨 EMERGENCY DISCONNECT EXECUTED! 🚨\n");
    printf("[CDD-SAFETY] Response time: %dms (req: <%dms)\n", 
           responseTime, EMERGENCY_RESPONSE_MS);
    printf("[CDD-SAFETY] All contactors opened immediately\n");
}

/**
 * @brief Open all contactors (safe state)
 */
void CDD_BatterySafety_OpenAllContactors(void) {
    printf("[CDD-BATTERY] Opening all contactors...\n");
    printf("  ✓ Precharge contactor: OPEN\n");
    printf("  ✓ Positive contactor:  OPEN\n");
    printf("  ✓ Negative contactor:  OPEN\n");
}

/**
 * @brief Monitor battery safety in real-time
 * @details Called every 1ms from high-priority safety task
 * 
 * INTERVIEW EXPLANATION:
 * "This function runs every 1ms to monitor critical safety parameters.
 * If any parameter exceeds safe limits, we trigger emergency disconnect
 * within 10ms to meet ISO 26262 requirements."
 */
void CDD_BatterySafety_Monitor(void) {
    if (!cddInitialized) return;
    
    boolean safetyFault = FALSE;
    uint32 currentTime = GetCurrentTimeMs();
    
    /* Simulate reading real ADC values (bypasses ECU abstraction) */
    /* In real hardware, this would be direct register access */
    safetyData.packVoltage = 350.0f + (rand() % 20) - 10;  // 340-360V
    safetyData.packCurrent = (rand() % 100) - 50;          // -50 to +50A
    safetyData.maxCellTemp = 25.0f + (rand() % 10);        // 25-35°C
    safetyData.isolationResistance = 200.0f + (rand() % 100); // 200-300kΩ
    
    /* Clear previous faults for this cycle */
    safetyData.faultFlags = 0;
    
    /* Critical Safety Check 1: Voltage Limits */
    if (safetyData.packVoltage > PACK_VOLTAGE_MAX_V) {
        safetyData.faultFlags |= FAULT_OVERVOLTAGE;
        safetyFault = TRUE;
        printf("[CDD-SAFETY] ⚠️  OVERVOLTAGE: %.1fV > %.1fV\n", 
               safetyData.packVoltage, PACK_VOLTAGE_MAX_V);
    }
    if (safetyData.packVoltage < PACK_VOLTAGE_MIN_V) {
        safetyData.faultFlags |= FAULT_UNDERVOLTAGE;
        safetyFault = TRUE;
        printf("[CDD-SAFETY] ⚠️  UNDERVOLTAGE: %.1fV < %.1fV\n", 
               safetyData.packVoltage, PACK_VOLTAGE_MIN_V);
    }
    
    /* Critical Safety Check 2: Current Limits */
    if (fabs(safetyData.packCurrent) > PACK_CURRENT_MAX_A) {
        safetyData.faultFlags |= FAULT_OVERCURRENT;
        safetyFault = TRUE;
        printf("[CDD-SAFETY] ⚠️  OVERCURRENT: %.1fA > %.1fA\n", 
               fabs(safetyData.packCurrent), PACK_CURRENT_MAX_A);
    }
    
    /* Critical Safety Check 3: Temperature Limits */
    if (safetyData.maxCellTemp > CELL_TEMP_MAX_C) {
        safetyData.faultFlags |= FAULT_OVERTEMPERATURE;
        safetyFault = TRUE;
        printf("[CDD-SAFETY] ⚠️  OVERTEMPERATURE: %.1f°C > %.1f°C\n", 
               safetyData.maxCellTemp, CELL_TEMP_MAX_C);
    }
    
    /* Critical Safety Check 4: Isolation */
    if (safetyData.isolationResistance < ISOLATION_MIN_KOHM) {
        safetyData.faultFlags |= FAULT_ISOLATION;
        safetyFault = TRUE;
        printf("[CDD-SAFETY] ⚠️  ISOLATION FAULT: %.1fkΩ < %.1fkΩ\n", 
               safetyData.isolationResistance, ISOLATION_MIN_KOHM);
    }
    
    /* IMMEDIATE RESPONSE TO SAFETY FAULT */
    if (safetyFault && (batteryState != BATTERY_STATE_EMERGENCY)) {
        CDD_BatterySafety_EmergencyDisconnect();
    }
    
    safetyData.lastUpdateTime = currentTime;
}

/**
 * @brief Get current safety status for diagnostics
 */
Battery_SafetyDataType* CDD_BatterySafety_GetStatus(void) {
    return &safetyData;
}

/**
 * @brief Get current battery state
 */
Battery_StateType CDD_BatterySafety_GetState(void) {
    return batteryState;
}

/**
 * @brief Demo function to show safety monitoring
 */
void CDD_BatterySafety_Demo(void) {
    printf("\n=== Battery Safety Monitoring Demo ===\n");
    
    /* Simulate normal operation */
    for (int i = 0; i < 5; i++) {
        printf("\n--- Monitoring Cycle %d ---\n", i+1);
        CDD_BatterySafety_Monitor();
        
        if (safetyData.faultFlags == 0) {
            printf("[CDD-SAFETY] ✅ All parameters within safe limits\n");
            printf("  Pack: %.1fV, %.1fA, %.1f°C, %.0fkΩ\n", 
                   safetyData.packVoltage, safetyData.packCurrent,
                   safetyData.maxCellTemp, safetyData.isolationResistance);
        }
    }
    
    /* Simulate fault condition */
    printf("\n--- Simulating Overvoltage Fault ---\n");
    safetyData.packVoltage = 450.0f;  // Force overvoltage
    CDD_BatterySafety_Monitor();
    
    printf("=== Demo Complete ===\n\n");
}
