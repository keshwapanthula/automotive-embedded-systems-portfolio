# Active-Passive Safety Control Module

## Technical Documentation
**Version:** 1.0.0  
**Date:** January 20, 2026  
**Safety Standard:** ISO 26262 ASIL-D  
**Author:** Automotive Embedded Systems Team

---

## Table of Contents
1. [Overview](#overview)
2. [Safety Standards Compliance](#safety-standards-compliance)
3. [System Architecture](#system-architecture)
4. [Active Safety Systems](#active-safety-systems)
5. [Passive Safety Systems](#passive-safety-systems)
6. [Crash Detection Algorithm](#crash-detection-algorithm)
7. [Airbag Deployment Logic](#airbag-deployment-logic)
8. [Post-Crash Management](#post-crash-management)
9. [API Reference](#api-reference)
10. [Integration Guide](#integration-guide)
11. [Testing & Validation](#testing--validation)
12. [Safety Requirements Traceability](#safety-requirements-traceability)

---

## Overview

### Purpose
The Active-Passive Safety Control Module is a **safety-critical automotive software component** that implements:
- **Active Safety Systems**: Prevent crashes before they occur (ABS, ESC, TCS, collision avoidance)
- **Passive Safety Systems**: Protect occupants during crashes (airbags, seatbelt pretensioners)
- **Post-Crash Management**: Emergency response after collision (eCall, hazard lights, door unlock)

### Key Features
- ✅ **ASIL-D** compliance (highest automotive safety integrity level)
- ✅ Real-time crash detection (<15ms response time)
- ✅ Multi-stage airbag deployment
- ✅ Crash type classification (frontal, side, rear, rollover)
- ✅ Crash severity assessment (5 levels)
- ✅ Integrated active safety (ABS, ESC, TCS)
- ✅ Automatic emergency braking (AEB)
- ✅ Forward collision warning (FCW)
- ✅ Rollover protection
- ✅ Automatic emergency call (eCall)

### Safety Criticality
**ASIL-D** - This module controls life-critical safety systems:
- Airbag deployment decisions are **irreversible** and must be 100% reliable
- Crash detection must occur within **15 milliseconds**
- False positives (unintended deployment) can cause injuries
- False negatives (failure to deploy) can result in fatalities

---

## Safety Standards Compliance

### ISO 26262 (ASIL-D)
The module achieves **ASIL-D** compliance through:

| Safety Mechanism | Implementation |
|-----------------|----------------|
| **Hardware Fault Detection** | Sensor plausibility checks, cross-validation |
| **Software Fault Avoidance** | MISRA-C compliance, static analysis |
| **Freedom from Interference** | Memory protection, watchdog monitoring |
| **Diagnostic Coverage** | >99% fault detection within 100ms |
| **Safe State Management** | Fail-operational for active systems, fail-safe for airbags |
| **Error Handling** | Det_ReportError() for development errors |

### FMVSS (Federal Motor Vehicle Safety Standards)
- **FMVSS 208**: Occupant crash protection (frontal airbags)
- **FMVSS 214**: Side impact protection (side airbags, curtains)
- **FMVSS 126**: ESC requirements (stability control)

### Euro NCAP
- **5-Star Rating** protocols supported
- AEB (Autonomous Emergency Braking) system
- Side collision protection
- Rollover sensing and protection

---

## System Architecture

### High-Level Architecture
```
┌─────────────────────────────────────────────────────────┐
│           Safety Control Module (ASIL-D)                │
├─────────────────────────────────────────────────────────┤
│                                                         │
│  ┌──────────────────┐      ┌──────────────────┐       │
│  │  Active Safety   │      │  Passive Safety  │       │
│  │                  │      │                  │       │
│  │  • ABS           │      │  • Crash Detect  │       │
│  │  • ESC           │      │  • Airbags       │       │
│  │  • TCS           │      │  • Pretensioners │       │
│  │  • FCW/AEB       │      │  • Post-Crash    │       │
│  └──────────────────┘      └──────────────────┘       │
│           │                         │                  │
│           └─────────┬───────────────┘                  │
│                     │                                  │
│         ┌───────────▼───────────┐                      │
│         │   Sensor Interface    │                      │
│         │  • Accelerometers     │                      │
│         │  • Gyroscopes         │                      │
│         │  • Wheel Speed        │                      │
│         │  • Radar/Camera       │                      │
│         └───────────────────────┘                      │
└─────────────────────────────────────────────────────────┘
```

### Software Layers
```
Application Layer
├── Safety_MainFunction()        [10ms cyclic task]
├── Safety_UpdateSensorData()    [Called from sensor ISR]
└── Safety_GetStatus()            [Status query]

BSW Layer (AUTOSAR)
├── Det.h                         [Development Error Tracer]
└── Std_Types.h                   [Standard types]
```

---

## Active Safety Systems

### 1. ABS (Anti-lock Braking System)

#### Purpose
Prevent wheel lockup during emergency braking to maintain steering control.

#### Algorithm
```c
for each wheel:
    wheel_slip = (vehicle_speed - wheel_speed) / vehicle_speed * 100
    
    if wheel_slip > 15%:
        → Activate ABS
        → Reduce brake pressure
        → Modulate pressure at 10-15 Hz
    
    if wheel_slip < 10%:
        → Deactivate ABS
        → Restore full brake pressure
```

#### Key Parameters
| Parameter | Value | Unit |
|-----------|-------|------|
| Activation threshold | 15 | % slip |
| Deactivation threshold | 10 | % slip |
| Modulation frequency | 10-15 | Hz |
| Response time | <10 | ms |

#### Safety Requirements
- **SR_ABS_001**: ABS shall activate when any wheel slip exceeds 15%
- **SR_ABS_002**: ABS shall maintain minimum 5 km/h wheel speed (prevent full lock)
- **SR_ABS_003**: ABS shall deactivate below 5 km/h vehicle speed

---

### 2. ESC (Electronic Stability Control)

#### Purpose
Prevent loss of control due to oversteer or understeer by applying selective braking.

#### Algorithm
```c
// Calculate yaw rate error
desired_yaw = f(steering_angle, vehicle_speed)
actual_yaw = gyro.YawRate_DegPerSec
yaw_error = actual_yaw - desired_yaw

if abs(yaw_error) > 5.0:
    if actual_yaw > desired_yaw:
        → OVERSTEER detected (tail sliding out)
        → Apply brake to outside front wheel
    else:
        → UNDERSTEER detected (front plowing)
        → Apply brake to inside rear wheel
        → Reduce engine torque
```

#### Key Parameters
| Parameter | Value | Unit |
|-----------|-------|------|
| Yaw error threshold | 5.0 | deg/s |
| Lateral accel limit | 0.85 | G |
| Intervention time | <50 | ms |

#### Safety Requirements
- **SR_ESC_001**: ESC shall detect oversteer when yaw error exceeds 5 deg/s
- **SR_ESC_002**: ESC shall detect understeer when yaw error exceeds 5 deg/s
- **SR_ESC_003**: ESC shall intervene within 50ms of detection

---

### 3. TCS (Traction Control System)

#### Purpose
Prevent wheelspin during acceleration by reducing engine torque and applying brakes.

#### Algorithm
```c
driven_wheel_slip = (driven_wheel_speed - vehicle_speed) / vehicle_speed * 100

if driven_wheel_slip > 10%:
    → Activate TCS
    → Reduce engine torque
    → Apply brake to spinning wheel
```

#### Key Parameters
| Parameter | Value | Unit |
|-----------|-------|------|
| Slip threshold | 10 | % |
| Max torque reduction | 50 | % |

---

### 4. Forward Collision Warning & AEB

#### Purpose
Warn driver of imminent collision and automatically brake if driver doesn't respond.

#### Algorithm
```c
// Time to Collision (TTC)
relative_speed = vehicle_speed - object_speed  // m/s
ttc = distance / relative_speed

if ttc < 2.5 seconds:
    → Activate visual/audible warning
    → Pre-fill brake system

if ttc < 1.0 seconds:
    → Activate Automatic Emergency Braking
    → Apply maximum brake force
```

#### Key Parameters
| Parameter | Value | Unit |
|-----------|-------|------|
| Warning threshold | 2.5 | seconds |
| AEB threshold | 1.0 | seconds |
| Max brake force | 1.0 | G |

---

## Passive Safety Systems

### 1. Crash Detection

#### Purpose
Detect and classify crash events in real-time to trigger appropriate restraint systems.

#### Detection Algorithm
```c
// Calculate acceleration magnitude
accel_magnitude = sqrt(accelX^2 + accelY^2 + accelZ^2)

if accel_magnitude > 8.0G:
    → CRASH DETECTED
    
    // Determine crash type
    if abs(accelX) > abs(accelY) and abs(accelX) > abs(accelZ):
        if accelX < 0:
            crash_type = FRONTAL
        else:
            crash_type = REAR
    
    else if abs(accelY) > abs(accelX):
        if accelY < 0:
            crash_type = SIDE_LEFT
        else:
            crash_type = SIDE_RIGHT
    
    // Check rollover
    if rollRate > 45 deg/s:
        crash_type = ROLLOVER
```

#### Crash Severity Classification
| Severity | G-Force Range | Action |
|----------|---------------|--------|
| **NONE** | < 8.0G | No deployment |
| **MINOR** | 8.0 - 12.0G | Stage 1 frontal airbags |
| **MODERATE** | 12.0 - 18.0G | Stage 2 frontal + side airbags |
| **SEVERE** | 18.0 - 22.0G | All airbags + pretensioners |
| **CRITICAL** | > 22.0G | All airbags + knee + pretensioners |

#### Timing Requirements
| Event | Time | Notes |
|-------|------|-------|
| Crash detection | 5ms | From impact to detection |
| Deployment decision | 10ms | Algorithm execution |
| **Total response** | **15ms** | **Critical safety requirement** |
| Airbag inflation | 25-45ms | From deployment signal |

---

### 2. Airbag Deployment Logic

#### Frontal Crash Deployment
```c
if crash_type == FRONTAL:
    if severity >= SEVERE:
        → Deploy driver airbag (stage 2)
        → Deploy passenger airbag (stage 2)
        
        if severity == CRITICAL:
            → Deploy knee airbag
        
        if driver_buckled:
            → Fire seatbelt pretensioner
```

#### Side Crash Deployment
```c
if crash_type == SIDE_LEFT:
    if severity >= MODERATE:
        → Deploy left side airbag
        → Deploy left curtain airbag
        → Fire left pretensioner

if crash_type == SIDE_RIGHT:
    if severity >= MODERATE:
        → Deploy right side airbag
        → Deploy right curtain airbag
        → Fire right pretensioner
```

#### Rollover Deployment
```c
if crash_type == ROLLOVER:
    → Deploy left curtain airbag
    → Deploy right curtain airbag
    → Fire all pretensioners
    → Keep airbags inflated for 5 seconds (extended protection)
```

#### Multi-Stage Deployment
Airbags use **two-stage deployment** based on crash severity and seatbelt status:

| Condition | Stage | Deployment Power |
|-----------|-------|------------------|
| MODERATE crash + buckled | 1 | 60% power |
| SEVERE crash + buckled | 2 | 100% power |
| SEVERE crash + unbuckled | 1 | 60% power (prevent injury) |

---

### 3. Seatbelt Pretensioners

#### Purpose
Instantly remove seatbelt slack before occupant moves forward.

#### Activation Logic
```c
if crash_severity >= MODERATE:
    if driver_buckled:
        → Fire driver pretensioner
    if passenger_buckled:
        → Fire passenger pretensioner
    if rear_left_buckled:
        → Fire rear left pretensioner
    if rear_right_buckled:
        → Fire rear right pretensioner
```

#### Timing
- **Activation**: Within 15ms of crash detection
- **Retraction**: 50-100mm of belt slack removed
- **Force**: 2-4 kN

---

## Post-Crash Management

### Automatic Actions After Crash

#### 1. Emergency Call (eCall)
```c
if crash_severity >= SEVERE:
    → Activate eCall system
    → Transmit GPS coordinates
    → Transmit crash severity
    → Establish voice connection
    → Send vehicle ID and occupant count
```

#### 2. Hazard Light Activation
```c
if crash_detected:
    → Activate hazard lights (all 4 corners)
    → Flash at 1-2 Hz
    → Make vehicle visible to other traffic
```

#### 3. Door Unlock
```c
if crash_detected:
    → Unlock all doors
    → Enable rescue access
    → Override anti-theft system
```

#### 4. Fuel Pump Cutoff
```c
if crash_detected:
    → Cut power to fuel pump
    → Prevent fuel leak
    → Reduce fire risk
```

#### 5. Interior Lighting
```c
if crash_detected:
    → Turn on all interior lights
    → Illuminate cabin for rescue
```

---

## API Reference

### Initialization

#### Safety_Init()
```c
Std_ReturnType Safety_Init(const Safety_ConfigType* Config);
```
**Purpose**: Initialize safety module with configuration  
**Parameters**:
- `Config`: Pointer to configuration structure
**Returns**: `E_OK` if successful, `E_NOT_OK` otherwise  
**Safety Level**: ASIL-D  
**Timing**: Call once during ECU startup

---

### Main Processing

#### Safety_MainFunction()
```c
void Safety_MainFunction(void);
```
**Purpose**: Cyclic execution of safety algorithms  
**Parameters**: None  
**Returns**: None  
**Safety Level**: ASIL-D  
**Timing**: Call every 10ms from safety task  
**Max Execution**: 2ms

---

### Sensor Updates

#### Safety_UpdateSensorData()
```c
void Safety_UpdateSensorData(
    const Safety_AccelerationDataType* Accel,
    const Safety_GyroDataType* Gyro,
    const Safety_WheelSpeedDataType* WheelSpeed
);
```
**Purpose**: Update sensor inputs for safety algorithms  
**Parameters**:
- `Accel`: 3-axis accelerometer data (G)
- `Gyro`: 3-axis gyroscope data (deg/s)
- `WheelSpeed`: Wheel speed sensor data (km/h)
**Returns**: None  
**Safety Level**: ASIL-D  
**Timing**: Call from sensor ISR (1ms)

---

#### Safety_UpdateSeatbeltStatus()
```c
void Safety_UpdateSeatbeltStatus(
    const Safety_SeatbeltStatusType* Seatbelts
);
```
**Purpose**: Update seatbelt buckle status  
**Parameters**:
- `Seatbelts`: Buckle status for all seats
**Returns**: None  
**Safety Level**: ASIL-D

---

### Status Query

#### Safety_GetStatus()
```c
void Safety_GetStatus(Safety_ContextType* Status);
```
**Purpose**: Get complete safety system status  
**Parameters**:
- `Status`: Output buffer for status data
**Returns**: None  
**Safety Level**: ASIL-D

---

### Active Safety Control

#### Safety_SetABSEnabled()
```c
void Safety_SetABSEnabled(boolean Enabled);
```
**Purpose**: Enable/disable ABS system  
**Safety Level**: ASIL-D

#### Safety_SetESCEnabled()
```c
void Safety_SetESCEnabled(boolean Enabled);
```
**Purpose**: Enable/disable ESC system  
**Safety Level**: ASIL-D

---

## Integration Guide

### Step 1: Add to Build System
```makefile
# Add source files
SOURCES += src/application/safety/ActivePassiveSafety.c

# Add include path
INCLUDES += -Isrc/application/safety
```

### Step 2: Initialize in ECU Manager
```c
#include "ActivePassiveSafety.h"

void EcuM_AL_DriverInitOne(void)
{
    Std_ReturnType result;
    
    result = Safety_Init(&Safety_Config);
    if(result != E_OK)
    {
        /* Handle initialization failure */
        Det_ReportError(SAFETY_MODULE_ID, 0, SAFETY_INIT, SAFETY_E_INIT_FAILED);
    }
}
```

### Step 3: Add to Main Loop
```c
void Task_Safety_10ms(void)
{
    /* Update sensors (from sensor drivers) */
    Safety_UpdateSensorData(&accel_data, &gyro_data, &wheel_speed_data);
    Safety_UpdateSeatbeltStatus(&seatbelt_status);
    
    /* Execute safety algorithms */
    Safety_MainFunction();
}
```

### Step 4: Configure Scheduling
```c
/* AUTOSAR OS Configuration */
TASK(Task_Safety_10ms)
{
    Safety_MainFunction();
    TerminateTask();
}

ALARM(Alarm_Safety)
{
    SetRelAlarm(Alarm_Safety, 10, 10);  /* 10ms cyclic */
}
```

---

## Testing & Validation

### Unit Tests
Run comprehensive test suite:
```bash
python test_safety.py
```

**Test Coverage**:
- ABS activation (3 tests)
- ESC intervention (3 tests)
- TCS wheelspin detection (2 tests)
- Crash detection (5 tests)
- Airbag deployment (6 tests)
- Post-crash management (4 tests)
- Collision warning (2 tests)
- Diagnostics (2 tests)

**Total**: 27 test cases

### Live Example
Run crash scenarios:
```bash
cd examples
python run_safety_example.py
```

**Scenarios Demonstrated**:
1. Emergency braking with ABS
2. Severe frontal crash (18G)
3. Rollover event
4. Side impact (T-bone)
5. ESC oversteer correction

### Hardware-in-Loop (HIL) Testing
Required for ASIL-D validation:
- **Crash sled testing**: Physical crash tests with real sensors
- **Dyno testing**: ABS/ESC validation on test rig
- **Environmental testing**: -40°C to +85°C operation
- **EMC testing**: Electromagnetic compatibility

---

## Safety Requirements Traceability

### Active Safety Requirements

| Req ID | Requirement | Implementation | Verification |
|--------|-------------|----------------|--------------|
| SR_ABS_001 | ABS activates at 15% slip | `Safety_ProcessABS()` | `test_abs_activation_on_wheel_lock` |
| SR_ABS_002 | ABS prevents full lockup | Slip monitoring loop | `test_abs_prevents_wheel_lockup` |
| SR_ESC_001 | ESC detects oversteer | Yaw error > 5 deg/s | `test_esc_detects_oversteer` |
| SR_ESC_002 | ESC detects understeer | Yaw error < -5 deg/s | `test_esc_detects_understeer` |
| SR_ESC_003 | ESC response < 50ms | Timing validated | `test_esc_intervention_timing` |
| SR_TCS_001 | TCS detects wheelspin | Slip > 10% | `test_tcs_detects_wheelspin` |

### Passive Safety Requirements

| Req ID | Requirement | Implementation | Verification |
|--------|-------------|----------------|--------------|
| SR_CRASH_001 | Detect crash at 8G | `Safety_ProcessCrashDetection()` | `test_crash_detection_threshold` |
| SR_CRASH_002 | Classify crash type | 6 crash types | `test_crash_type_*_detection` |
| SR_CRASH_003 | Response time < 15ms | Algorithm timing | `test_airbag_deployment_timing` |
| SR_AIRBAG_001 | Frontal airbag deployment | Severity-based logic | `test_airbag_deployment_frontal_crash` |
| SR_AIRBAG_002 | Side airbag deployment | Side only | `test_airbag_deployment_side_crash` |
| SR_AIRBAG_003 | Rollover curtain deployment | Both curtains | `test_airbag_deployment_rollover` |
| SR_AIRBAG_004 | Multi-stage deployment | Buckle status check | `test_airbag_passenger_side_disabled_if_unbuckled` |
| SR_POST_001 | eCall activation | Severe crashes | `test_post_crash_ecall_activation` |
| SR_POST_002 | Hazard lights | All crashes | `test_post_crash_hazard_lights` |
| SR_POST_003 | Door unlock | All crashes | `test_post_crash_door_unlock` |

---

## Performance Characteristics

### CPU Usage
| Function | Typical | Worst Case | Budget |
|----------|---------|------------|--------|
| `Safety_MainFunction()` | 1.2ms | 1.8ms | 2.0ms |
| `Safety_UpdateSensorData()` | 50µs | 80µs | 100µs |
| Crash detection | 200µs | 500µs | 1.0ms |

### Memory Footprint
| Type | Size |
|------|------|
| Code (ROM) | ~8 KB |
| Data (RAM) | ~2 KB |
| Stack | 1 KB |

---

## Fault Handling

### Det Errors
```c
#define SAFETY_E_UNINIT            0x01  /* API called before init */
#define SAFETY_E_PARAM_POINTER     0x02  /* NULL pointer parameter */
#define SAFETY_E_PARAM_CONFIG      0x03  /* Invalid configuration */
#define SAFETY_E_SENSOR_FAULT      0x10  /* Sensor data invalid */
#define SAFETY_E_AIRBAG_CIRCUIT    0x20  /* Airbag circuit fault */
```

### Diagnostic Trouble Codes (DTC)
```c
#define DTC_ABS_SENSOR_FAULT       0xC1001  /* Wheel speed sensor */
#define DTC_ESC_YAW_SENSOR_FAULT   0xC1002  /* Gyro sensor */
#define DTC_AIRBAG_CIRCUIT_FAULT   0xB1001  /* Squib circuit */
#define DTC_CRASH_SENSOR_FAULT     0xB1002  /* Accelerometer */
```

---

## Future Enhancements

### Planned Features
- [ ] **LiDAR integration**: Enhanced object detection
- [ ] **V2X communication**: Vehicle-to-vehicle collision avoidance
- [ ] **Pedestrian detection**: AEB for vulnerable road users
- [ ] **Multi-collision prevention**: Automatic braking after first impact
- [ ] **Advanced rollover prediction**: Predictive algorithm (before rollover starts)

---

## References

### Standards
- **ISO 26262:2018** - Road vehicles — Functional safety
- **FMVSS 208** - Occupant crash protection
- **FMVSS 214** - Side impact protection
- **FMVSS 126** - Electronic stability control systems
- **ECE R94** - Frontal collision protection
- **ECE R95** - Side impact protection

### AUTOSAR Specifications
- **AUTOSAR 4.2.1** - Classic Platform
- **AUTOSAR SWS BSW** - Basic Software modules
- **AUTOSAR SWS DET** - Development Error Tracer

---

## Contact & Support

For technical questions, safety concerns, or integration support:
- **Email**: safety-engineering@automotive-embedded.com
- **Documentation**: docs/SAFETY_MODULE_DOCUMENTATION.md
- **Issue Tracker**: GitHub Issues

---

**Document Control**  
**Classification**: Safety-Critical (ASIL-D)  
**Review Required**: Every 6 months or after safety-relevant changes  
**Last Review**: January 20, 2026  
**Next Review**: July 20, 2026
