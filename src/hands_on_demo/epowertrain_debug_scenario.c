/**
 * @file epowertrain_debug_scenario.c
 * @brief Real-Time Debugging Scenario for E-Powertrain Torque Loss
 * @details Demonstrates systematic debugging methodology for interview
 * 
 * INTERVIEW DEMONSTRATION:
 * - Systematic layer-by-layer debugging approach
 * - Hardware → Communication → Application debugging flow
 * - Use of Lauterbach TRACE32, CANoe, and DaVinci tools
 * - Root cause analysis methodology
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

/* AUTOSAR Standard Types */
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef float float32;
typedef bool boolean;
#define TRUE  true
#define FALSE false

/* Debugging Scenario State */
static uint32 debugTick = 0;
static boolean injectCANFault = FALSE;
static boolean injectThermalFault = FALSE;
static boolean injectADCFault = FALSE;
static boolean injectPWMFault = FALSE;

/* System Health Status */
typedef struct {
    float32 pedalPosition;      // 0-100%
    float32 torqueRequest;      // 0-400 Nm
    float32 actualTorque;       // Measured torque
    float32 motorTemp;          // Motor temperature
    boolean canBusOK;           // CAN communication status
    boolean thermalOK;          // Thermal status
    boolean adcOK;              // ADC status
    boolean pwmOK;              // PWM status
    uint32 canTimeoutCounter;   // CAN timeout counter
} Debug_SystemStateType;

static Debug_SystemStateType systemState;

/* Function prototypes */
void Debug_CheckHardwareLayer(void);
void Debug_CheckCommunicationLayer(void);
void Debug_CheckApplicationLayer(void);
void Debug_CheckIntegrationLayer(void);
float32 Debug_GetPedalPosition(void);
float32 Debug_GetActualTorque(void);

/**
 * @brief Initialize debugging scenario
 * @details Sets up normal operating conditions
 */
void Debug_InitScenario(void) {
    printf("=== E-Powertrain Debug Scenario Initialization ===\n");
    
    /* Initialize system to normal operating state */
    systemState.pedalPosition = 0.0f;
    systemState.torqueRequest = 0.0f;
    systemState.actualTorque = 0.0f;
    systemState.motorTemp = 25.0f;  // Room temperature
    systemState.canBusOK = TRUE;
    systemState.thermalOK = TRUE;
    systemState.adcOK = TRUE;
    systemState.pwmOK = TRUE;
    systemState.canTimeoutCounter = 0;
    
    /* Reset fault injection flags */
    injectCANFault = FALSE;
    injectThermalFault = FALSE;
    injectADCFault = FALSE;
    injectPWMFault = FALSE;
    debugTick = 0;
    
    srand(time(NULL));  // Initialize random seed
    
    printf("[DEBUG] System initialized to normal operating state\n");
    printf("[DEBUG] All subsystems: HEALTHY\n\n");
}

/**
 * @brief Simulate torque loss scenario with fault injection
 * @details Injects faults at different layers for debugging demo
 * 
 * INTERVIEW TALKING POINTS:
 * - Real scenarios: CAN timeout, thermal derating, sensor failure
 * - How faults propagate through AUTOSAR stack
 * - Importance of systematic debugging approach
 */
void Debug_SimulateTorqueLoss(void) {
    debugTick++;
    
    /* Scenario 1: CAN communication fault after 500ms */
    if (debugTick == 50) {
        injectCANFault = TRUE;
        systemState.canBusOK = FALSE;
        printf("[FAULT-INJECT] 🚨 CAN timeout fault injected at tick %d\n", debugTick);
    }
    
    /* Scenario 2: Motor thermal fault after 800ms */
    if (debugTick == 80) {
        injectThermalFault = TRUE;
        systemState.thermalOK = FALSE;
        systemState.motorTemp = 85.0f;  // Overtemperature
        printf("[FAULT-INJECT] 🔥 Motor thermal fault injected at tick %d\n", debugTick);
    }
    
    /* Scenario 3: ADC fault after 1200ms */
    if (debugTick == 120) {
        injectADCFault = TRUE;
        systemState.adcOK = FALSE;
        printf("[FAULT-INJECT] 📊 ADC sensor fault injected at tick %d\n", debugTick);
    }
    
    /* Scenario 4: PWM hardware fault after 1500ms */
    if (debugTick == 150) {
        injectPWMFault = TRUE;
        systemState.pwmOK = FALSE;
        printf("[FAULT-INJECT] ⚡ PWM hardware fault injected at tick %d\n", debugTick);
    }
}

/**
 * @brief Systematic debugging approach demonstration
 * @details Shows layer-by-layer debugging methodology
 * 
 * INTERVIEW EXPLANATION:
 * "When we have torque loss, I debug systematically:
 * 1. Hardware Layer (MCAL) - Check PWM, ADC signals with TRACE32
 * 2. Communication Layer (BSW) - Verify CAN messages with CANoe
 * 3. Application Layer - Check control algorithms and limits
 * 4. Integration - Verify RTE configuration and signal flow"
 */
void Debug_SystematicApproach(void) {
    printf("\n=== SYSTEMATIC DEBUGGING APPROACH ===\n");
    printf("[DEBUG] Starting systematic layer-by-layer analysis...\n\n");
    
    /* PHASE 1: Hardware Layer Debugging (MCAL) */
    printf("✅ PHASE 1: HARDWARE LAYER (MCAL) DEBUG\n");
    printf("Tool: Lauterbach TRACE32\n");
    Debug_CheckHardwareLayer();
    
    /* PHASE 2: Communication Layer Debugging (BSW) */
    printf("\n✅ PHASE 2: COMMUNICATION LAYER (BSW) DEBUG\n");
    printf("Tool: Vector CANoe\n");
    Debug_CheckCommunicationLayer();
    
    /* PHASE 3: Application Layer Debugging */
    printf("\n✅ PHASE 3: APPLICATION LAYER DEBUG\n");
    printf("Tool: Code analysis + TRACE32 breakpoints\n");
    Debug_CheckApplicationLayer();
    
    /* PHASE 4: Integration Debugging (RTE) */
    printf("\n✅ PHASE 4: INTEGRATION LAYER (RTE) DEBUG\n");
    printf("Tool: Vector DaVinci Configurator\n");
    Debug_CheckIntegrationLayer();
    
    printf("\n=== DEBUGGING ANALYSIS COMPLETE ===\n");
}

/**
 * @brief Phase 1: Check hardware layer (MCAL)
 * @details Verify PWM outputs, ADC inputs, GPIO states
 */
void Debug_CheckHardwareLayer(void) {
    printf("[TRACE32] Checking PWM timer registers...\n");
    
    /* Simulate reading PWM registers with TRACE32 */
    if (systemState.pwmOK) {
        printf("  ✓ PWM Timer: 20kHz, center-aligned mode\n");
        printf("  ✓ PWM Duty: U=%.3f V=%.3f W=%.3f\n", 0.456f, 0.523f, 0.321f);
        printf("  ✓ Dead-time: 500ns active\n");
    } else {
        printf("  ❌ PWM Timer: FAULT DETECTED\n");
        printf("  ❌ PWM outputs stuck at 50% duty cycle\n");
        printf("  🔍 Root Cause: PWM timer configuration error\n");
        return;
    }
    
    printf("[TRACE32] Checking ADC conversion results...\n");
    
    /* Simulate reading ADC registers */
    if (systemState.adcOK) {
        printf("  ✓ Pedal ADC: 0x%03X (%.1f%%)\n", 
               (uint16)(systemState.pedalPosition * 40.95f), systemState.pedalPosition);
        printf("  ✓ Current ADC: 0x%03X (%.1fA)\n", 2048, 0.0f);
        printf("  ✓ Temperature ADC: 0x%03X (%.1f°C)\n", 
               (uint16)(systemState.motorTemp * 20), systemState.motorTemp);
    } else {
        printf("  ❌ ADC Channel stuck at 0x7FF\n");
        printf("  ❌ Pedal position reading: INVALID\n");
        printf("  🔍 Root Cause: ADC reference voltage fault\n");
        return;
    }
    
    printf("✓ HARDWARE LAYER: All signals valid\n");
}

/**
 * @brief Phase 2: Check communication layer (BSW)
 * @details Verify CAN message transmission and reception
 */
void Debug_CheckCommunicationLayer(void) {
    printf("[CANoe] Analyzing CAN bus traffic...\n");
    
    /* Simulate CAN message analysis */
    if (systemState.canBusOK) {
        printf("  ✓ CAN Bus: 500 kbps, no errors\n");
        printf("  ✓ Torque Request (0x123): Rx every 10ms\n");
        printf("  ✓ Motor Status (0x234): Tx every 20ms\n");
        printf("  ✓ Battery Status (0x345): Rx every 100ms\n");
        systemState.canTimeoutCounter = 0;
    } else {
        systemState.canTimeoutCounter++;
        printf("  ❌ CAN Timeout: %d cycles\n", systemState.canTimeoutCounter);
        printf("  ❌ Last Torque Request: >50ms ago\n");
        printf("  ❌ BSW Error: CanIf_TxConfirmation timeout\n");
        printf("  🔍 Root Cause: CAN controller bus-off condition\n");
        return;
    }
    
    printf("✓ COMMUNICATION LAYER: Message flow normal\n");
}

/**
 * @brief Phase 3: Check application layer
 * @details Verify control algorithms and safety limits
 */
void Debug_CheckApplicationLayer(void) {
    /* Get current pedal input */
    systemState.pedalPosition = Debug_GetPedalPosition();
    
    printf("[APP-DEBUG] Pedal position: %.1f%%\n", systemState.pedalPosition);
    
    /* Calculate expected torque request */
    if (systemState.pedalPosition > 5.0f) {
        systemState.torqueRequest = systemState.pedalPosition * 4.0f;  // 400Nm at 100%
    } else {
        systemState.torqueRequest = 0.0f;  // Dead zone
    }
    
    printf("[APP-DEBUG] Calculated torque request: %.1f Nm\n", systemState.torqueRequest);
    
    /* Check thermal derating */
    if (!systemState.thermalOK) {
        float32 thermalDerate = 1.0f - ((systemState.motorTemp - 60.0f) / 25.0f);
        if (thermalDerate < 0) thermalDerate = 0;
        
        systemState.torqueRequest *= thermalDerate;
        
        printf("  ❌ THERMAL DERATING: Motor temp %.1f°C\n", systemState.motorTemp);
        printf("  ❌ Derated torque: %.1f Nm (%.0f%% of request)\n", 
               systemState.torqueRequest, thermalDerate * 100);
        printf("  🔍 Root Cause: Motor overtemperature protection\n");
        return;
    }
    
    /* Check CAN timeout impact */
    if (!systemState.canBusOK) {
        systemState.torqueRequest = 0.0f;  // Safety: no torque without communication
        printf("  ❌ CAN TIMEOUT: Torque request set to 0 Nm\n");
        printf("  🔍 Root Cause: Safe state due to communication loss\n");
        return;
    }
    
    printf("✓ APPLICATION LAYER: Control logic executing normally\n");
}

/**
 * @brief Phase 4: Check integration layer (RTE)
 * @details Verify RTE configuration and signal routing
 */
void Debug_CheckIntegrationLayer(void) {
    printf("[DaVinci] Checking RTE signal mapping...\n");
    
    /* Simulate RTE signal trace */
    printf("  ✓ Rte_Write_TorqueRequest: %.1f Nm\n", systemState.torqueRequest);
    printf("  ✓ Rte_Read_PedalPosition: %.1f%%\n", systemState.pedalPosition);
    printf("  ✓ Rte_Read_MotorTemp: %.1f°C\n", systemState.motorTemp);
    
    /* Check for configuration mismatches */
    if (systemState.torqueRequest > 0 && systemState.actualTorque == 0) {
        printf("  ❌ RTE Signal Mismatch Detected!\n");
        printf("  ❌ Motor Controller SWC not receiving torque request\n");
        printf("  🔍 Root Cause: RTE port mapping error in DaVinci\n");
        return;
    }
    
    printf("✓ INTEGRATION LAYER: RTE signal flow correct\n");
}

/**
 * @brief Get simulated pedal position
 * @return Pedal position percentage (0-100%)
 */
float32 Debug_GetPedalPosition(void) {
    if (!systemState.adcOK) {
        return 0.0f;  // ADC fault = no pedal signal
    }
    
    /* Simulate pedal input based on time */
    if (debugTick < 30) {
        return 0.0f;  // No pedal initially
    } else if (debugTick < 60) {
        return (debugTick - 30) * 2.0f;  // Ramp up
    } else if (debugTick < 100) {
        return 60.0f;  // Steady state
    } else {
        return 30.0f;  // Reduced demand
    }
}

/**
 * @brief Get simulated actual torque output
 * @return Measured torque in Nm
 */
float32 Debug_GetActualTorque(void) {
    /* Simulate torque based on system health */
    if (!systemState.pwmOK || !systemState.canBusOK || !systemState.thermalOK) {
        return 0.0f;  // No torque if any critical fault
    }
    
    /* Add some noise to the measurement */
    return systemState.torqueRequest * (0.95f + (rand() % 10) * 0.01f);
}

/**
 * @brief Print current system status for monitoring
 */
void Debug_PrintSystemStatus(void) {
    systemState.actualTorque = Debug_GetActualTorque();
    
    printf("[STATUS] Tick:%d | Pedal:%.1f%% | Req:%.1fNm | Act:%.1fNm | Temp:%.1f°C\n",
           debugTick, systemState.pedalPosition, systemState.torqueRequest, 
           systemState.actualTorque, systemState.motorTemp);
    
    /* Highlight any faults */
    if (!systemState.canBusOK) printf("         🚨 CAN_FAULT ");
    if (!systemState.thermalOK) printf("🔥 THERMAL_FAULT ");
    if (!systemState.adcOK) printf("📊 ADC_FAULT ");
    if (!systemState.pwmOK) printf("⚡ PWM_FAULT ");
    
    printf("\n");
}

/**
 * @brief Complete debugging demonstration
 * @details Shows full debugging workflow for interview
 */
void Debug_CompleteDemonstration(void) {
    printf("\n=== E-POWERTRAIN TORQUE LOSS DEBUG DEMO ===\n");
    printf("Demonstrating systematic debugging approach...\n\n");
    
    Debug_InitScenario();
    
    /* Run simulation with fault injection */
    for (int cycle = 0; cycle < 200; cycle++) {
        Debug_SimulateTorqueLoss();
        
        /* Print status every 10 cycles */
        if (cycle % 10 == 0) {
            Debug_PrintSystemStatus();
        }
        
        /* Trigger debugging analysis when fault detected */
        if ((cycle == 55) && injectCANFault) {
            printf("\n🚨 TORQUE LOSS DETECTED! Starting debug analysis...\n");
            Debug_SystematicApproach();
            break;
        }
    }
    
    printf("\n=== DEBUG DEMONSTRATION COMPLETE ===\n");
    printf("📝 Interview Takeaway: Systematic approach finds root cause quickly!\n\n");
}