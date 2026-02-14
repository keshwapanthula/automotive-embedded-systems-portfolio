# Body Control Module (BCM) Documentation

## Overview

The Body Control Module (BCM) is a critical automotive electronic control unit that manages vehicle body electronics including lighting, comfort features, security, and convenience systems. This implementation demonstrates production-ready automotive BCM functionality with AUTOSAR-compliant architecture.

## Features

### Exterior Lighting Control
- **Automatic Headlights**: Light sensor-based automatic activation
- **Daytime Running Lights (DRL)**: Automatic low-intensity lighting for daytime visibility
- **Turn Signals**: Left, right, and hazard mode with synchronized blinking
- **Brake Lights**: Immediate activation on brake pedal press
- **Reverse Lights**: Automatic activation when reverse gear engaged
- **Parking Lights**: Low-intensity parking mode
- **High/Low Beam**: Full headlight control with intensity management

### Interior Lighting
- **Courtesy Lighting**: Automatic activation when doors open
- **Dome Lights**: Central overhead lighting with timer
- **Ambient Lighting**: Mood lighting when ignition active
- **Zone Control**: Individual control for front/rear left/right zones
- **Timer-Based Fade**: Configurable timeout after door close

### Wiper System
- **Manual Modes**: Off, Intermittent, Low, High speed
- **Rain Sensing**: Automatic wiper speed adjustment based on rain intensity
- **Intermittent Control**: Adjustable interval (1-10 settings)
- **Windshield Washer**: Integrated washer with automatic wiper activation
- **Rear Wiper**: Independent rear wiper control

### Door & Security
- **Auto-Lock**: Automatic door locking at configurable speed threshold
- **Remote Lock/Unlock**: Central locking control
- **Lock Confirmation**: Hazard light flash for visual feedback
- **Safety Lockout**: Prevents locking when door open
- **Emergency Unlock**: Automatic unlock in emergency situations
- **Door Status**: Individual monitoring of all doors, trunk, and hood

### Climate Control Interface
- **Defrost Control**: Front windshield and rear window defrost
- **Seat Heaters**: Individual driver and passenger seat heating
- **HVAC Blower**: Integration with climate control system

### Comfort & Convenience
- **Coming Home Lighting**: Delayed headlight shutoff after ignition off
- **Horn Control**: Duration-limited horn activation
- **Window Control**: Power window position management (with anti-pinch)
- **Emergency Mode**: One-touch emergency hazard activation

## Architecture

### Module Structure

```
src/application/body_control/
├── BodyControlModule.h    - Interface definitions and types
└── BodyControlModule.c    - Implementation
```

### Key Components

#### BCM Context Structure
```c
typedef struct {
    BCM_OperationModeType OperationMode;
    BCM_DoorLockStateType DoorLockState;
    BCM_DoorStatusType DoorStatus;
    BCM_ExteriorLightStatusType ExteriorLights;
    BCM_InteriorLightStatusType InteriorLights;
    BCM_WiperStatusType WiperSystem;
    BCM_ClimateControlType ClimateControl;
    // ... vehicle state and diagnostics
} BCM_ContextType;
```

### State Management

The BCM operates in multiple modes:
- **OFF**: Sleep mode, minimal power consumption
- **STANDBY**: Low power mode with monitoring active
- **ACTIVE**: Full operation mode
- **SERVICE**: Diagnostic and manufacturing mode

## API Reference

### Initialization
```c
Std_ReturnType BCM_Init(const BCM_ConfigType* ConfigPtr);
```
Initialize BCM with configuration. Must be called before any other BCM functions.

### Main Function
```c
void BCM_MainFunction(void);
```
Cyclic function called periodically (10-50ms recommended). Processes all BCM subsystems.

### Lighting Control
```c
Std_ReturnType BCM_SetLightMode(BCM_LightModeType LightMode);
Std_ReturnType BCM_SetTurnSignal(BCM_TurnSignalType TurnSignal);
Std_ReturnType BCM_SetInteriorLight(BCM_InteriorLightZoneType Zone, uint8 Intensity);
```

### Wiper Control
```c
Std_ReturnType BCM_SetWiperMode(BCM_WiperModeType WiperMode);
Std_ReturnType BCM_ActivateWasher(uint16 Duration);
```

### Security Control
```c
Std_ReturnType BCM_SetDoorLocks(BCM_DoorLockStateType LockState);
```

### Emergency Functions
```c
Std_ReturnType BCM_ActivateEmergencyMode(void);
Std_ReturnType BCM_ActivateHorn(uint16 Duration);
```

### State Updates
```c
Std_ReturnType BCM_UpdateVehicleState(uint8 Speed, boolean BrakePedal, boolean ReverseGear);
Std_ReturnType BCM_UpdateDoorStatus(const BCM_DoorStatusType* DoorStatus);
```

### Status & Diagnostics
```c
Std_ReturnType BCM_GetStatus(BCM_ContextType* Status);
Std_ReturnType BCM_GetDiagnostics(uint16* ErrorFlags);
```

## Configuration

### BCM_ConfigType
```c
typedef struct {
    boolean EnableAutoLock;                // Enable auto door lock
    boolean EnableAutoHeadlights;          // Enable light sensor
    boolean EnableDaytimeRunningLights;    // Enable DRL
    boolean EnableCourtesyLighting;        // Enable courtesy lights
    boolean EnableRainSensing;             // Enable rain-sensing wipers
    boolean EnableComingHomeLighting;      // Enable delayed shutoff
    uint8 CourtesyLightTimeout;            // Timeout in seconds (default: 60)
    uint8 ComingHomeTimeout;               // Timeout in seconds (default: 30)
    uint8 AutoLockSpeed;                   // Speed threshold km/h (default: 15)
} BCM_ConfigType;
```

## Usage Examples

### Example 1: Initialize and Configure BCM
```c
// Use default configuration
Std_ReturnType result = BCM_Init(&BCM_Config);

if (result == E_OK) {
    printf("BCM initialized successfully\n");
}
```

### Example 2: Set Automatic Headlights
```c
// Enable automatic headlight control
BCM_SetLightMode(BCM_LIGHT_AUTO);

// BCM will automatically:
// - Activate DRL in bright conditions
// - Switch to full headlights in dark conditions
```

### Example 3: Activate Rain-Sensing Wipers
```c
// Enable automatic wiper mode
BCM_SetWiperMode(BCM_WIPER_AUTO);

// BCM will automatically adjust wiper speed based on rain sensor:
// - No rain: Wipers off
// - Light rain: Intermittent
// - Moderate rain: Low speed
// - Heavy rain: High speed
```

### Example 4: Door Lock Control
```c
// Lock doors (e.g., via remote key fob)
BCM_SetDoorLocks(BCM_DOOR_LOCKED);

// BCM will:
// - Lock all doors
// - Flash hazard lights once (confirmation)
// - Prevent locking if any door is open (safety)
```

### Example 5: Emergency Mode
```c
// Activate emergency mode (e.g., crash detected)
BCM_ActivateEmergencyMode();

// BCM will:
// - Activate hazard lights
// - Unlock all doors (rescue access)
// - Turn on all interior lights
```

## Live Example

### Running the Example
```bash
# Compile and run BCM live example
cd examples
python run_bcm_example.py
```

### Demonstrated Scenarios

1. **Daytime Driving**
   - Entry with courtesy lights
   - Auto headlights (DRL mode)
   - Auto-lock at speed
   - Turn signal operation
   - Brake light activation

2. **Rainy Day**
   - Rain-sensing wiper activation
   - Auto headlights in dark conditions
   - Windshield washer operation
   - Adaptive wiper speed

3. **Parking & Exit**
   - Reverse light activation
   - Coming home lighting
   - Courtesy lights on exit
   - Lock confirmation flash

4. **Emergency Situation**
   - Hazard light activation
   - Door unlock for rescue
   - Interior illumination
   - Emergency protocol

## Testing

### Run BCM Test Suite
```bash
python test_bcm.py
```

### Test Coverage
- ✓ Initialization and configuration
- ✓ Auto headlight control (day/night)
- ✓ Turn signals and hazards
- ✓ Brake and reverse lights
- ✓ Auto door lock at speed
- ✓ Door lock safety features
- ✓ Courtesy lighting
- ✓ Coming home lighting
- ✓ Rain-sensing wipers
- ✓ Wiper modes (intermittent, low, high, auto)
- ✓ Windshield washer
- ✓ Interior ambient lighting
- ✓ Horn activation with limiting
- ✓ Emergency mode
- ✓ Climate control integration
- ✓ DRL functionality
- ✓ Multiple door sensors
- ✓ Vehicle state integration
- ✓ Performance metrics
- ✓ Diagnostic capabilities

## Safety Features

### Critical Safety Functions
1. **Door Lock Safety**: Prevents locking when door open (prevents key lockout)
2. **Emergency Unlock**: Automatic door unlock in emergency situations
3. **Brake Light Priority**: Immediate brake light activation
4. **Horn Duration Limit**: Maximum 10-second horn duration
5. **Anti-Pinch**: Window control includes anti-pinch detection (when integrated)

### MISRA-C Compliance
The BCM implementation follows MISRA-C guidelines:
- Defensive programming practices
- No dynamic memory allocation
- Bounded array access
- Explicit type conversions
- Comprehensive error checking

## Integration

### ECU Manager Integration
The BCM integrates with the ECU Manager as a managed subsystem:

```c
// In ECU Manager context
EcuManager_SubsystemTable[ECU_SUBSYSTEM_BCM] = {
    .SubsystemId = ECU_SUBSYSTEM_BCM,
    .SubsystemName = "Body Control Module",
    .InitFunc = BCM_Init,
    .HealthFunc = BCM_GetHealthStatus,
    .MainFunc = BCM_MainFunction,
    .IsCritical = FALSE
};
```

### CAN Bus Integration
BCM status and control messages transmitted via CAN:
- CAN ID 0x200: BCM Status (10ms cycle)
- CAN ID 0x201: Lighting Status (20ms cycle)
- CAN ID 0x202: Door Status (50ms cycle)

### Diagnostic Integration
BCM supports UDS diagnostics:
- DID 0xF100: BCM Configuration
- DID 0xF101: BCM Status
- DID 0xF102: Error Flags
- DID 0xF103: Performance Metrics

## Performance

### Timing Requirements
- Main function cycle: 10-50ms
- Turn signal blink rate: 500ms
- Wiper intermittent: 1-10 seconds
- Courtesy light timeout: Configurable (default 60s)
- Coming home timeout: Configurable (default 30s)

### Resource Usage
- RAM: ~2KB (context and buffers)
- ROM: ~15KB (code and constants)
- CPU: <5% at 10ms cycle (simulated)

## Future Enhancements

### Planned Features
- [ ] Adaptive headlight leveling
- [ ] Automatic high beam switching
- [ ] Gesture-based trunk opening
- [ ] Smart key entry system
- [ ] Advanced climate control integration
- [ ] LED ambient lighting with color control
- [ ] Power window anti-pinch with force measurement

### Integration Possibilities
- [ ] ADAS integration for automatic lighting
- [ ] Telematics for remote control
- [ ] Mobile app connectivity
- [ ] Voice control interface

## Troubleshooting

### Common Issues

**Issue**: Lights not activating
- **Solution**: Check BCM initialization, verify ignition state

**Issue**: Auto-lock not working
- **Solution**: Verify speed threshold configuration, check vehicle speed input

**Issue**: Courtesy lights stay on
- **Solution**: Check door sensors, verify timer configuration

**Issue**: Wipers not responding
- **Solution**: Check wiper mode setting, verify main function call rate

## References

- AUTOSAR Classic Platform Specification
- ISO 26262 Functional Safety Standard
- SAE J2178 Class B Data Communications Network Messages
- Vehicle lighting regulations (ECE R48, FMVSS 108)

## License

Part of Automotive Embedded Systems Interview Practice Project
© 2026

---

**Document Version**: 1.0.0  
**Last Updated**: January 20, 2026  
**Author**: Embedded Systems Engineering Team
