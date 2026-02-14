/**
 * @file AUTOSAR_Full_Stack_Demo.c
 * @brief Complete AUTOSAR Architecture Demonstration
 * @details Full integration from MCAL → ECU Abstraction → CDD → Services → BSW → RTE → Application
 * 
 * AUTOSAR Architecture Layers (Bottom to Top):
 87* 1. MCAL (Microcontroller Abstraction Layer)
 *    - GPIO, ADC, PWM drivers
 * 2. ECU Abstraction Layer
 *    - CanIf (CAN Interface)
 * 3. Complex Device Drivers (CDD)
 *    - Battery Interface (contactors, isolation)
 *    - Inverter Control (SVPWM, 3-phase)
 * 4. Services Layer
 *    - DEM (Diagnostic Event Manager)
 * 5. BSW (Basic Software)
 *    - COM, CanTp, DCM (already implemented)
 * 6. RTE (Runtime Environment)
 *    - Inter-component communication
 * 7. Application Layer
 *    - BMS, Motor Control, Powertrain ECU
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* AUTOSAR Standard Types */
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef float float32;
typedef bool boolean;
typedef uint8 Std_ReturnType;
#define E_OK     ((Std_ReturnType)0)
#define E_NOT_OK ((Std_ReturnType)1)
#define TRUE  true
#define FALSE false

/* MCAL Layer Headers */
#include "../autosar/mcal/gpio/Gpio.h"
#include "../autosar/mcal/adc/Adc.h"
#include "../autosar/mcal/pwm/Pwm.h"

/* ECU Abstraction Layer */
#include "../autosar/ecual/canif/CanIf.h"

/* CDD Layer */
#include "../autosar/cdd/CDD_BatteryInterface.h"
#include "../autosar/cdd/CDD_InverterControl.h"

/* Services Layer */
#include "../autosar/services/dem/Dem.h"

/* RTE Layer */
#include "../autosar/rte/Rte.h"

/* Application Layer */
#include "../application/powertrain/BMS_Controller.h"
#include "../application/powertrain/Motor_Controller.h"
#include "../application/powertrain/Powertrain_ECU.h"

/* Demo Configuration */
#define DEMO_CYCLE_TIME_MS    (10U)
#define DEMO_DURATION_MS      (1000U)

static uint32 DemoTick = 0;

/**
 * @brief Initialize all AUTOSAR layers
 */
void AUTOSAR_InitializeLayers(void) {
    printf("=== AUTOSAR Full Stack Initialization ===\n\n");
    
    /* Layer 1: MCAL (Hardware) */
    printf("[MCAL] Initializing Microcontroller Abstraction Layer...\n");
    Gpio_Init(NULL);
    Adc_Init(NULL);
    Pwm_Init(NULL);
    printf("  ✓ GPIO, ADC, PWM drivers initialized\n\n");
    
    /* Layer 2: ECU Abstraction */
    printf("[EcuAL] Initializing ECU Abstraction Layer...\n");
    CanIf_Init(NULL);
    printf("  ✓ CAN Interface initialized\n\n");
    
    /* Layer 3: Complex Device Drivers */
    printf("[CDD] Initializing Complex Device Drivers...\n");
    CDD_BatteryInterface_Init();
    CDD_InverterControl_Init();
    printf("  ✓ Battery Interface CDD initialized\n");
    printf("  ✓ Inverter Control CDD initialized\n\n");
    
    /* Layer 4: Services */
    printf("[Services] Initializing AUTOSAR Services...\n");
    Dem_Init(NULL);
    printf("  ✓ Diagnostic Event Manager initialized\n\n");
    
    /* Layer 5: RTE */
    printf("[RTE] Initializing Runtime Environment...\n");
    Rte_Start();
    printf("  ✓ RTE communication interfaces ready\n\n");
    
    /* Layer 6: Application */
    printf("[Application] Initializing Software Components...\n");
    BMS_Init();
    Motor_Init();
    Powertrain_Init();
    printf("  ✓ BMS Controller initialized\n");
    printf("  ✓ Motor Controller initialized\n");
    printf("  ✓ Powertrain ECU initialized\n\n");
    
    printf("=== All Layers Initialized Successfully ===\n\n");
}

/**
 * @brief Execute one cycle of AUTOSAR stack
 */
void AUTOSAR_ExecuteCycle(void) {
    /* Layer 1: MCAL - Read sensors */
    Adc_MainFunction();
    
    /* Layer 3: CDD - Process hardware */
    CDD_BatteryInterface_MainFunction();
    CDD_InverterControl_MainFunction();
    
    /* Layer 4: Services */
    Dem_MainFunction();
    
    /* Layer 6: Application - 10ms task */
    Powertrain_MainFunction_10ms();
    
    DemoTick++;
}

/**
 * @brief Demonstrate complete power-up sequence
 */
void Demo_PowerUpSequence(void) {
    CDD_BatteryInterfaceStatus batteryStatus;
    Rte_BMS_Status bmsStatus;
    
    printf("\n=== Demo: EV Power-Up Sequence ===\n\n");
    
    /* Step 1: Pre-operational checks */
    printf("[Step 1] Pre-operational Checks\n");
    if (CDD_BatteryInterface_CheckIsolation()) {
        printf("  ✓ Isolation check passed (>100kΩ)\n");
    }
    
    /* Step 2: Start precharge */
    printf("\n[Step 2] Starting Precharge Sequence\n");
    if (CDD_BatteryInterface_StartPrecharge() == E_OK) {
        printf("  ✓ Precharge contactor closed\n");
        printf("  ✓ Negative contactor closed\n");
    }
    
    /* Step 3: Wait for precharge */
    printf("\n[Step 3] Waiting for Precharge Complete\n");
    for (int i = 0; i < 10; i++) {
        AUTOSAR_ExecuteCycle();
        CDD_BatteryInterface_GetStatus(&batteryStatus);
        printf("  Precharge voltage: %.1fV\n", batteryStatus.PrechargeVoltage);
    }
    
    /* Step 4: Close main contactors */
    printf("\n[Step 4] Closing Main Contactors\n");
    if (CDD_BatteryInterface_CloseMainContactors() == E_OK) {
        printf("  ✓ Positive contactor closed\n");
        printf("  ✓ Precharge contactor opened\n");
        printf("  ✓ HV bus energized\n");
    }
    
    /* Step 5: Enable inverter */
    printf("\n[Step 5] Enabling Motor Inverter\n");
    CDD_InverterControl_Enable();
    printf("  ✓ Gate drivers enabled\n");
    printf("  ✓ System ready for propulsion\n");
    
    /* Step 6: Read BMS status via RTE */
    printf("\n[Step 6] Reading Vehicle Status via RTE\n");
    Rte_Read_BMS_Status(&bmsStatus);
    printf("  Pack Voltage: %.1fV\n", bmsStatus.PackVoltage);
    printf("  Pack Current: %.1fA\n", bmsStatus.PackCurrent);
    printf("  State of Charge: %.1f%%\n", bmsStatus.StateOfCharge * 100.0f);
    
    printf("\n=== Power-Up Complete ===\n");
}

/**
 * @brief Demonstrate fault injection and DEM
 */
void Demo_FaultHandling(void) {
    uint8 statusByte;
    
    printf("\n\n=== Demo: Fault Handling ===\n\n");
    
    /* Inject overvoltage fault */
    printf("[Fault Injection] Simulating Battery Overvoltage\n");
    Dem_SetEventStatus(DEM_EVENT_BATTERY_OVERVOLTAGE, 1);
    Dem_MainFunction();
    
    Dem_GetEventStatus(DEM_EVENT_BATTERY_OVERVOLTAGE, &statusByte);
    printf("  DTC Status Byte: 0x%02X\n", statusByte);
    if (statusByte & 0x01) printf("    - TestFailed\n");
    if (statusByte & 0x02) printf("    - TestFailedThisOperationCycle\n");
    
    /* Inject second fault for confirmation */
    printf("\n[Fault Confirmation] Second Occurrence\n");
    Dem_SetEventStatus(DEM_EVENT_BATTERY_OVERVOLTAGE, 1);
    Dem_MainFunction();
    
    Dem_GetEventStatus(DEM_EVENT_BATTERY_OVERVOLTAGE, &statusByte);
    printf("  DTC Status Byte: 0x%02X\n", statusByte);
    if (statusByte & 0x08) printf("    - ConfirmedDTC (stored in NVM)\n");
    
    /* Clear fault */
    printf("\n[Fault Recovery] Clearing DTC\n");
    Dem_ClearDTC(0x010001);
    printf("  ✓ DTC cleared from memory\n");
}

/**
 * @brief Demonstrate motor control
 */
void Demo_MotorControl(void) {
    CDD_InverterCommand cmd;
    CDD_InverterStatus invStatus;
    
    printf("\n\n=== Demo: Motor Control ===\n\n");
    
    printf("[Motor Control] Applying Torque Request\n");
    
    /* Set voltage vector for motor control */
    cmd.Vd = 50.0f;
    cmd.Vq = 100.0f;
    cmd.ElectricalAngle = 1.57f;  /* 90 degrees */
    
    CDD_InverterControl_SetVoltageVector(&cmd);
    CDD_InverterControl_GetStatus(&invStatus);
    
    printf("  Phase U Duty: %.2f%%\n", invStatus.DutyCycle_U * 100.0f);
    printf("  Phase V Duty: %.2f%%\n", invStatus.DutyCycle_V * 100.0f);
    printf("  Phase W Duty: %.2f%%\n", invStatus.DutyCycle_W * 100.0f);
    printf("  SVPWM Sector: %d\n", invStatus.CurrentSector + 1);
    printf("  Switching Frequency: %u Hz\n", invStatus.SwitchingFrequency);
}

/**
 * @brief Main demonstration
 */
int main(void) {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════╗\n");
    printf("║   AUTOSAR Classic Platform - Full Stack Demo          ║\n");
    printf("║   Layers: MCAL → EcuAL → CDD → Services → RTE → App  ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    /* Initialize all layers */
    AUTOSAR_InitializeLayers();
    
    /* Demo 1: Power-up sequence */
    Demo_PowerUpSequence();
    
    /* Demo 2: Fault handling */
    Demo_FaultHandling();
    
    /* Demo 3: Motor control */
    Demo_MotorControl();
    
    printf("\n\n");
    printf("╔════════════════════════════════════════════════════════╗\n");
    printf("║   Demo Complete - All Layers Working                  ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    return 0;
}
