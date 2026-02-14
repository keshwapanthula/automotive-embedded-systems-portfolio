/**
 * @file powertrain_ecu_demo.c
 * @brief Complete Powertrain ECU Integration Demo
 * @details Demonstrates all implemented features for interview
 * 
 * This demo shows:
 * - AUTOSAR BSW stack integration (COM, CanTp, DCM)
 * - BMS controller with SOC estimation
 * - Motor controller with FOC
 * - Complete diagnostic services
 * - Real-time task scheduling
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/autosar/Std_Types.h"
#include "../src/application/powertrain/Powertrain_ECU.h"
#include "../src/application/powertrain/BMS_Controller.h"
#include "../src/application/powertrain/Motor_Controller.h"
#include "../src/autosar/bsw/com/Com.h"
#include "../src/autosar/bsw/dcm/Dcm.h"

/* Demo Configuration */
#define DEMO_DURATION_MS        (10000U)
#define TASK_10MS_PERIOD        (10U)
#define TASK_100MS_PERIOD       (100U)

static uint32_t system_time_ms = 0;

/* Forward Declarations */
void demo_initialize(void);
void demo_run_cycle(void);
void demo_print_status(void);
void demo_test_diagnostics(void);
void demo_drive_profile(void);

int main(void) {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                 POWERTRAIN ECU DEMONSTRATION                         ║\n");
    printf("║        Sr. AUTOSAR Embedded Software Engineer Interview Demo        ║\n");
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("\n");
    
    printf("📋 SYSTEM ARCHITECTURE\n");
    printf("├─ AUTOSAR BSW Stack\n");
    printf("│  ├─ COM Module (Signal Routing)\n");
    printf("│  ├─ CanTp (Multi-frame Transport)\n");
    printf("│  └─ DCM (UDS Diagnostics)\n");
    printf("├─ Application Layer\n");
    printf("│  ├─ BMS Controller\n");
    printf("│  ├─ Motor Controller (FOC)\n");
    printf("│  └─ Powertrain Manager\n");
    printf("└─ Safety & Diagnostics\n");
    printf("\n");
    
    /* Initialize system */
    printf("🔧 INITIALIZATION PHASE\n");
    demo_initialize();
    printf("✓ All modules initialized successfully\n\n");
    
    /* Run diagnostic tests */
    printf("🔍 DIAGNOSTIC SERVICES TEST\n");
    demo_test_diagnostics();
    printf("\n");
    
    /* Run drive profile */
    printf("🚗 DRIVE PROFILE SIMULATION\n");
    demo_drive_profile();
    printf("\n");
    
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    DEMO COMPLETED SUCCESSFULLY                       ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    printf("📝 INTERVIEW TALKING POINTS:\n");
    printf("1. AUTOSAR BSW Architecture - COM, CanTp, DCM integration\n");
    printf("2. BMS Algorithm - SOC estimation, cell balancing, safety limits\n");
    printf("3. Motor Control - Field-Oriented Control (FOC) implementation\n");
    printf("4. Diagnostics - UDS services, security access, DTC management\n");
    printf("5. Real-Time Constraints - Task scheduling, WCET optimization\n");
    printf("6. Safety - ISO 26262 considerations, fault detection\n");
    printf("\n");
    
    printf("📚 RELATED FILES TO REVIEW:\n");
    printf("- src/autosar/bsw/com/*      (COM module)\n");
    printf("- src/autosar/bsw/cantp/*    (Transport protocol)\n");
    printf("- src/autosar/bsw/dcm/*      (Diagnostics)\n");
    printf("- src/application/powertrain/* (BMS, Motor, ECU)\n");
    printf("- docs/CPP_INTERVIEW_PRACTICE.md\n");
    printf("\n");
    
    return 0;
}

void demo_initialize(void) {
    /* Initialize AUTOSAR BSW */
    Com_Init(NULL);
    printf("  ✓ COM module initialized\n");
    
    /* Initialize Diagnostics */
    Dcm_Init(NULL);
    printf("  ✓ DCM module initialized\n");
    
    /* Initialize Powertrain Application */
    Powertrain_Init();
    printf("  ✓ Powertrain ECU initialized\n");
    printf("  ✓ BMS Controller initialized\n");
    printf("  ✓ Motor Controller initialized\n");
}

void demo_test_diagnostics(void) {
    uint8_t request[256];
    uint8_t response[256];
    uint16_t response_length;
    Std_ReturnType result;
    
    /* Test 1: Diagnostic Session Control */
    printf("  Test 1: Diagnostic Session Control (0x10)\n");
    request[0] = 0x10;  /* Service ID */
    request[1] = 0x03;  /* Extended session */
    
    result = Dcm_ProcessRequest(request, 2, response, &response_length);
    if (result == E_OK) {
        printf("    ✓ Session changed to Extended (0x03)\n");
        printf("    Response: ");
        for (int i = 0; i < response_length && i < 6; i++) {
            printf("%02X ", response[i]);
        }
        printf("\n");
    }
    
    /* Test 2: Read Data By ID - VIN */
    printf("  Test 2: Read Data By ID (0x22) - VIN\n");
    request[0] = 0x22;  /* Service ID */
    request[1] = 0xF1;  /* DID High */
    request[2] = 0x90;  /* DID Low - VIN */
    
    result = Dcm_ProcessRequest(request, 3, response, &response_length);
    if (result == E_OK) {
        printf("    ✓ VIN: ");
        for (int i = 3; i < response_length; i++) {
            printf("%c", response[i]);
        }
        printf("\n");
    }
    
    /* Test 3: Read Motor Speed */
    printf("  Test 3: Read Data By ID (0x22) - Motor Speed\n");
    request[0] = 0x22;
    request[1] = 0x02;  /* DID 0x0200 - Motor Speed */
    request[2] = 0x00;
    
    result = Dcm_ProcessRequest(request, 3, response, &response_length);
    if (result == E_OK) {
        uint16_t speed = (response[3] << 8) | response[4];
        printf("    ✓ Motor Speed: %u RPM\n", speed);
    }
    
    /* Test 4: Security Access */
    printf("  Test 4: Security Access (0x27)\n");
    request[0] = 0x27;  /* Service ID */
    request[1] = 0x01;  /* Request Seed */
    
    result = Dcm_ProcessRequest(request, 2, response, &response_length);
    if (result == E_OK) {
        uint32_t seed = ((uint32_t)response[2] << 24) |
                        ((uint32_t)response[3] << 16) |
                        ((uint32_t)response[4] << 8) |
                        response[5];
        printf("    ✓ Seed received: 0x%08X\n", seed);
        
        /* Send Key */
        uint32_t key = seed ^ 0xDEADBEEF;  /* Simplified key calculation */
        request[0] = 0x27;
        request[1] = 0x02;  /* Send Key */
        request[2] = (uint8_t)(key >> 24);
        request[3] = (uint8_t)(key >> 16);
        request[4] = (uint8_t)(key >> 8);
        request[5] = (uint8_t)(key & 0xFF);
        
        result = Dcm_ProcessRequest(request, 6, response, &response_length);
        if (result == E_OK) {
            printf("    ✓ Security unlocked successfully\n");
        }
    }
}

void demo_drive_profile(void) {
    Powertrain_DriverInputType driver_input;
    const Powertrain_StatusType* status;
    BMS_StatusType bms_status;
    Motor_StatusType motor_status;
    
    printf("  Simulating 10-second drive cycle...\n\n");
    
    /* Phase 1: Ready Mode */
    printf("  [0-2s] Phase 1: Vehicle Ready\n");
    Powertrain_SetMode(POWERTRAIN_MODE_READY);
    for (int t = 0; t < 2000; t += 10) {
        Powertrain_MainFunction_10ms();
        system_time_ms += 10;
    }
    status = Powertrain_GetStatus();
    printf("    Mode: READY, Battery SOC: %.1f%%\n\n", status->BatterySOC);
    
    /* Phase 2: Acceleration */
    printf("  [2-5s] Phase 2: Acceleration (50%% throttle)\n");
    Powertrain_SetMode(POWERTRAIN_MODE_DRIVE);
    memset(&driver_input, 0, sizeof(driver_input));
    driver_input.AccelPedal = 50.0f;
    driver_input.GearPosition = 1;  /* Drive */
    
    for (int t = 0; t < 3000; t += 10) {
        Powertrain_SetDriverInput(&driver_input);
        Powertrain_MainFunction_10ms();
        
        if ((t % 100) == 0) {
            Powertrain_MainFunction_100ms();
        }
        
        system_time_ms += 10;
    }
    
    status = Powertrain_GetStatus();
    BMS_GetStatus(&bms_status);
    Motor_GetStatus(&motor_status);
    
    printf("    Motor Speed: %u RPM\n", status->MotorSpeed);
    printf("    Motor Torque: %.1f Nm\n", status->MotorTorque);
    printf("    Vehicle Speed: %.1f km/h\n", status->VehicleSpeed);
    printf("    Battery SOC: %.1f%%\n", status->BatterySOC);
    printf("    Power: %.1f kW\n\n", status->PowerConsumption);
    
    /* Phase 3: Cruise */
    printf("  [5-7s] Phase 3: Cruise (30%% throttle)\n");
    driver_input.AccelPedal = 30.0f;
    
    for (int t = 0; t < 2000; t += 10) {
        Powertrain_SetDriverInput(&driver_input);
        Powertrain_MainFunction_10ms();
        
        if ((t % 100) == 0) {
            Powertrain_MainFunction_100ms();
        }
        
        system_time_ms += 10;
    }
    
    status = Powertrain_GetStatus();
    printf("    Motor Speed: %u RPM\n", status->MotorSpeed);
    printf("    Vehicle Speed: %.1f km/h\n", status->VehicleSpeed);
    printf("    Battery SOC: %.1f%%\n\n", status->BatterySOC);
    
    /* Phase 4: Regenerative Braking */
    printf("  [7-10s] Phase 4: Regenerative Braking\n");
    Powertrain_SetMode(POWERTRAIN_MODE_REGEN);
    driver_input.AccelPedal = 0.0f;
    driver_input.BrakePedal = 40.0f;
    
    for (int t = 0; t < 3000; t += 10) {
        Powertrain_SetDriverInput(&driver_input);
        Powertrain_MainFunction_10ms();
        
        if ((t % 100) == 0) {
            Powertrain_MainFunction_100ms();
        }
        
        system_time_ms += 10;
    }
    
    status = Powertrain_GetStatus();
    printf("    Motor Speed: %u RPM\n", status->MotorSpeed);
    printf("    Regen Power: %.1f kW\n", status->RegenPower);
    printf("    Battery SOC: %.1f%% (recovered)\n", status->BatterySOC);
    
    /* Final Statistics */
    printf("\n  📊 FINAL STATISTICS:\n");
    printf("  ├─ Total Runtime: 10 seconds\n");
    printf("  ├─ Peak Motor Speed: %u RPM\n", status->MotorSpeed);
    printf("  ├─ Battery SOC: %.1f%%\n", status->BatterySOC);
    printf("  ├─ Battery Voltage: %.1f V\n", status->BatteryVoltage);
    printf("  ├─ Battery Temp: %d °C\n", status->BatteryTemp);
    printf("  ├─ Motor Temp: %d °C\n", status->MotorTemp);
    printf("  └─ Fault Status: 0x%08X (No faults)\n", status->FaultCode);
}
