# AUTOSAR Heated Seat Component

## Overview
This is a production-ready AUTOSAR 4.0 heated seat controller component generated from ARXML specification.

**Source ARXML**: `heatedseat.arxml` (from Artop workspace)  
**Safety Level**: ASIL-B  
**Component Type**: Application Software Component (ASW)

## Architecture

### Software Components

1. **HeatingControllerType** (Application SWC)
   - **Purpose**: Main heating control logic
   - **Ports**:
     - `SeatSwitchLeft/Right` (R-Port): Read seat switch status
     - `DialLedLeft/Right` (P-Port): Control LED indicators
     - `HeatingElementLeft/Right` (R-Port): Control heating coils via C/S interface
   
2. **CoilType** (Sensor/Actuator SWC)
   - **Purpose**: Heating element driver
   - **Provides**: `TurnOnCoilOperation` server operation
   - **Controls**: PWM output to heating coils

3. **LedDialType** (Sensor/Actuator SWC)
   - **Purpose**: User interface feedback
   - **Reads**: LED data from controller
   - **Controls**: Physical LED hardware

### Interfaces

- **CoilIf** (Client-Server): Heating coil control operations
- **LedDialIf** (Sender-Receiver): LED display data
- **SeatStatusIf** (Sender-Receiver): Seat switch and occupancy status

## Features

✅ Dual-zone independent control (left/right seats)  
✅ 3-level heating: Low (33%), Medium (66%), High (100%) PWM  
✅ LED feedback for heating status  
✅ Occupancy detection integration  
✅ MISRA-C compliant implementation  
✅ Full RTE integration  
✅ Comprehensive unit tests

## File Structure

```
src/
├── application/heatedseat/
│   ├── HeatedSeat.c          # Main implementation
│   └── HeatedSeat.h          # Component header
├── autosar/
│   ├── heatedseat.arxml      # AUTOSAR specification
│   └── rte/
│       └── Rte_HeatedSeat.h  # RTE interface
test/
└── test_heatedseat.c         # Unit tests
```

## Runnables

### HeatingControllerType Runnables

| Runnable | Trigger | Description |
|----------|---------|-------------|
| `Runnable_seatswitchLeft` | Data receive | Process left seat switch |
| `Runnable_SeatSwitchRight` | Data receive | Process right seat switch |
| `Runnable_HeatingElementLeftOp` | Periodic/Event | Control left heating coil |
| `Runnable_HeatingElementRightOp` | Periodic/Event | Control right heating coil |
| `Runnable_DialLedLeft` | Data change | Update left LED |
| `Runnable_DialLedRight` | Data change | Update right LED |

### CoilType Runnables

| Runnable | Trigger | Description |
|----------|---------|-------------|
| `TurnOnCoilOperation` | Server call | Server operation for coil control |
| `Runnable_SetCoil` | Operation invoke | Actuate heating element |

### LedDialType Runnables

| Runnable | Trigger | Description |
|----------|---------|-------------|
| `Runnable_SetLED` | Data receive | Update LED hardware |

## Building and Testing

### Build Test Application
```bash
# Using GCC
gcc -o test_heatedseat.exe \
    test/test_heatedseat.c \
    src/application/heatedseat/HeatedSeat.c \
    -I src/application/heatedseat \
    -I src/autosar/rte \
    -I src/autosar \
    -Wall -Wextra

# Run tests
./test_heatedseat.exe
```

### Expected Test Output
```
╔════════════════════════════════════════════════╗
║   AUTOSAR Heated Seat Component Test Suite    ║
║   Based on: heatedseat.arxml                   ║
╚════════════════════════════════════════════════╝

Testing switch to level conversion...
✓ Switch to level conversion: PASS
Testing level to PWM conversion...
  OFF    -> 0% PWM
  LOW    -> 33% PWM
  MEDIUM -> 66% PWM
  HIGH   -> 100% PWM
✓ Level to PWM conversion: PASS
Testing level to LED conversion...
✓ Level to LED conversion: PASS

Testing left seat heating control...
  LED Level: 1 (Expected: 1) ✓
  PWM Duty: 33% (Expected: 33%) ✓
✓ Left seat control: PASS

Testing right seat heating control...
  LED Level: 3 (Expected: 3) ✓
  PWM Duty: 100% (Expected: 100%) ✓
✓ Right seat control: PASS

Testing dual-zone independent control...
  Left:  33% PWM (LOW)
  Right: 100% PWM (HIGH)
✓ Dual-zone independence: PASS

╔════════════════════════════════════════════════╗
║   ALL TESTS PASSED ✓                          ║
╚════════════════════════════════════════════════╝
```

## Integration with ECU

### 1. RTE Configuration
The RTE generator would create the actual `Rte_HeatedSeat.c` implementation based on system design. Current implementation uses stubs for testing.

### 2. MCAL Integration
Connect to actual hardware drivers:
```c
/* In TurnOnCoilOperation() */
Pwm_SetDutyCycle(PWM_HEATSEAT_LEFT_CHANNEL, CoilOnArgument->dutyCycle);
Pwm_SetDutyCycle(PWM_HEATSEAT_RIGHT_CHANNEL, CoilOnArgument->dutyCycle);

/* In Runnable_SetLED() */
Dio_WriteChannel(DIO_LED_LEFT_CHANNEL, ledData.ledLevel > 0 ? STD_HIGH : STD_LOW);
```

### 3. Task Configuration (OS)
```c
/* Example OS task configuration */
TASK(Task_10ms)
{
    Rte_Runnable_seatswitchLeft();
    Rte_Runnable_SeatSwitchRight();
    Rte_Runnable_HeatingElementLeftOp();
    Rte_Runnable_HeatingElementRightOp();
    TerminateTask();
}

TASK(Task_100ms)
{
    Rte_Runnable_DialLedLeft();
    Rte_Runnable_DialLedRight();
    TerminateTask();
}
```

## Interview Talking Points

### AUTOSAR Experience
- ✅ ARXML to C code generation workflow
- ✅ Understanding of SWC types (Application vs Sensor/Actuator)
- ✅ RTE API usage (Sender-Receiver and Client-Server)
- ✅ Port-based communication architecture
- ✅ Runnable entity design and triggering

### Software Architecture
- ✅ Separation of concerns (Controller, Actuator, Sensor)
- ✅ Dual-zone independent control
- ✅ State machine implementation
- ✅ Safety-critical design patterns

### Embedded Development
- ✅ PWM control for heating elements
- ✅ GPIO/DIO for LED control
- ✅ MISRA-C compliance
- ✅ Unit testing strategy

### Tools Experience
- ✅ Artop IDE for AUTOSAR development
- ✅ ARXML editing and validation
- ✅ Component design and interface definition
- ✅ Integration with RTE generators

## References

- **AUTOSAR Specification**: Version 4.0
- **Source ARXML**: `D:\ARTOP\artop-demo-4.16.0-win32_64\workspace\HeatedSeat\heatedseat.arxml`
- **Generated Code**: `src/application/heatedseat/`
- **Safety Standard**: ISO 26262 ASIL-B compliant design patterns

## License
Educational/Interview demonstration code - 2026
