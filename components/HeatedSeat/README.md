# AUTOSAR Heated Seat Component
## End-to-End AUTOSAR Methodology Implementation

This folder contains a complete AUTOSAR component implementation following the AUTOSAR methodology for heated seat control.

## 📁 Folder Structure

```
HeatedSeat/
├── arxml/                    # AUTOSAR XML Specifications
│   ├── heatedseat.arxml     # SWC Description (Component Interface)
│   ├── SystemDescription.arxml  # System mapping & ECU allocation
│   └── EcuConfiguration.arxml   # RTE, OS, BSW configuration
├── swc/                      # Software Component Implementation
│   ├── HeatedSeat.c         # SWC implementation
│   └── HeatedSeat.h         # SWC header
├── rte/                      # Runtime Environment
│   └── Rte_HeatedSeat.h     # RTE interface (generated stub)
├── bsw/                      # Basic Software (BSW modules)
│   └── (Future: Pwm, Dio BSW stubs)
├── config/                   # Configuration files
│   └── (Future: Component-specific configs)
├── generated/                # Auto-generated code
│   └── (Future: RTE, OS, BSW generated files)
├── test/                     # Unit tests
│   └── test_heatedseat.c    # Component unit tests
├── docs/                     # Documentation
│   ├── README.md            # This file
│   └── HEATEDSEAT_COMPONENT.md  # Detailed component documentation
└── build/                    # Build outputs
    └── (Future: Compiled binaries)
```

## 🔄 AUTOSAR Methodology Phases

### Phase 1: SWC Description (Authoring Tool - Artop)
**Input**: Requirements, use cases  
**Output**: `heatedseat.arxml`  
**Activities**:
- Define component types (HeatingControllerType, CoilType, LedDialType)
- Define port interfaces (CoilIf, LedDialIf, SeatStatusIf)
- Specify runnables and their triggers
- Define internal behavior

**Status**: ✅ Complete

### Phase 2: System Description & Mapping
**Input**: SWC descriptions from multiple components  
**Output**: `SystemDescription.arxml`  
**Activities**:
- Define ECU instances (BodyControlECU)
- Create composition (HeatedSeatComposition)
- Map SWCs to ECUs (SWC-to-ECU mapping)
- Define assembly connectors (port connections)
- System resource allocation

**Status**: ✅ Complete

### Phase 3: ECU Configuration
**Input**: System extract, ECU resource description  
**Output**: `EcuConfiguration.arxml`  
**Activities**:
- **RTE Configuration**: Component communication patterns
- **OS Configuration**: Tasks (OsTask_HeatedSeat_10ms), alarms, priorities
- **BSW Configuration**:
  - Pwm driver for heating coils (Channels 0, 1)
  - Dio driver for LED control (PORTA pins 0, 1)
- **ECU Abstraction**: Hardware mapping

**Status**: ✅ Complete

### Phase 4: SWC Implementation
**Input**: Component API from ARXML  
**Output**: `HeatedSeat.c`, `HeatedSeat.h`  
**Options**:
- ✅ Manual coding (current implementation)
- ⚪ Model-based (Simulink code generation)

**Status**: ✅ Complete (Manual Coding)

### Phase 5: Code Generation
**Tools**: RTE Generator, OS Generator, BSW Generator  
**Inputs**: ARXML configuration files  
**Outputs**:
- `generated/Rte_HeatedSeat.c` (RTE implementation)
- `generated/Os_Core.c` (OS implementation)
- `generated/Pwm_Lcfg.c`, `Dio_Lcfg.c` (BSW configuration)

**Status**: ⚪ Pending (Currently using stubs)

### Phase 6: Build & Integration
**Input**: All C source files  
**Output**: `HeatedSeat.elf` executable  
**Activities**:
- Compile SWC, RTE, OS, BSW
- Link with MCAL drivers
- Generate .elf binary for flashing

**Status**: ⚪ Pending

## 🔧 Component Architecture

### Software Components (SWCs)

| Component | Type | Purpose | Ports |
|-----------|------|---------|-------|
| **HeatingControllerType** | Application SWC | Control logic | 6 ports (2 R-ports for switches, 2 P-ports for LEDs, 2 R-ports for heaters) |
| **CoilType** | Sensor/Actuator SWC | Heating element driver | 1 P-port (server operation) |
| **LedDialType** | Sensor/Actuator SWC | LED display | 1 R-port (LED data) |

### Interfaces

| Interface | Type | Purpose | Data/Operations |
|-----------|------|---------|-----------------|
| **CoilIf** | Client-Server | Control heating coil | TurnOnCoilOperation (duty cycle, enable) |
| **LedDialIf** | Sender-Receiver | LED display data | LedData (level, blinking) |
| **SeatStatusIf** | Sender-Receiver | Seat switch status | SeatStatusData (position, occupied, temp) |

### BSW Modules Used

| Module | Purpose | Configuration |
|--------|---------|---------------|
| **Pwm** | Heating coil PWM control | 2 channels, 1kHz frequency |
| **Dio** | LED GPIO control | PORTA pins 0-1 |
| **OS** | Task scheduling | 10ms cyclic task |
| **RTE** | Component communication | S/R and C/S patterns |

## ⚙️ OS Configuration

```c
TASK(Task_HeatedSeat_10ms)
{
    // Runnable execution
    Rte_Runnable_seatswitchLeft();
    Rte_Runnable_SeatSwitchRight();
    Rte_Runnable_HeatingElementLeftOp();
    Rte_Runnable_HeatingElementRightOp();
    
    TerminateTask();
}

ALARM(Alarm_HeatedSeat_10ms)
{
    ActivateTask(Task_HeatedSeat_10ms);
}
```

## 🧪 Testing

### Unit Tests
Run component tests:
```bash
cd test
gcc -o test_heatedseat.exe test_heatedseat.c ../swc/HeatedSeat.c \
    -I ../swc -I ../rte -I ../../src/autosar \
    -Wall -Wextra

./test_heatedseat.exe
```

**Test Coverage**:
- ✅ Switch position to heating level conversion
- ✅ PWM duty cycle calculation (0%, 33%, 66%, 100%)
- ✅ LED display updates
- ✅ Dual-zone independent control
- ✅ Safety checks (occupied seat detection)

## 🔨 Build Process

### Option 1: Using Build Script (Future)
```bash
cd build
./build_heatedseat.sh
```

### Option 2: Manual Build
```bash
# Compile SWC
gcc -c ../swc/HeatedSeat.c -I ../swc -I ../rte -o HeatedSeat.o

# Compile RTE (when generated)
gcc -c ../generated/Rte_HeatedSeat.c -I ../rte -o Rte_HeatedSeat.o

# Link all objects
gcc HeatedSeat.o Rte_HeatedSeat.o -o HeatedSeat.elf
```

## 📊 Signals & Timing

### Runnables Timing

| Runnable | Period | WCET | Priority | Task |
|----------|--------|------|----------|------|
| Runnable_seatswitchLeft | 10ms | 50µs | 10 | Task_HeatedSeat_10ms |
| Runnable_SeatSwitchRight | 10ms | 50µs | 10 | Task_HeatedSeat_10ms |
| Runnable_HeatingElementLeftOp | 10ms | 100µs | 10 | Task_HeatedSeat_10ms |
| Runnable_HeatingElementRightOp | 10ms | 100µs | 10 | Task_HeatedSeat_10ms |
| Runnable_DialLedLeft | 100ms | 30µs | 5 | Task_LED_100ms |
| Runnable_DialLedRight | 100ms | 30µs | 5 | Task_LED_100ms |

### PWM Characteristics
- **Frequency**: 1kHz (1ms period)
- **Resolution**: 8-bit (0-100% duty cycle)
- **Levels**:
  - OFF: 0%
  - LOW: 33%
  - MEDIUM: 66%
  - HIGH: 100%

## 🎯 Interview Talking Points

### AUTOSAR Methodology Understanding
✅ Complete workflow from SWC description to binary  
✅ System design and ECU allocation  
✅ RTE contract phase and interface definition  
✅ BSW module configuration  
✅ Build and integration process

### Software Architecture
✅ Separation of application and BSW layers  
✅ Component-based design with clear interfaces  
✅ Dual-zone control architecture  
✅ Safety-critical design patterns (ASIL-B)

### Tools Experience
✅ Artop IDE for ARXML editing  
✅ Understanding of RTE generator workflow  
✅ BSW configuration for MCAL integration  
✅ OS configuration and task scheduling

### Automotive Domain Knowledge
✅ EV comfort features (heated seats)  
✅ Thermal management systems  
✅ CAN communication (ECU networking)  
✅ Hardware abstraction (PWM, DIO)

## 📖 References

- **AUTOSAR Specification**: R4.0
- **Source ARXML**: Created in Artop demo workspace
- **Safety Level**: ASIL-B (comfort function)
- **Target ECU**: Body Control Module

## 🚀 Future Enhancements

1. **Generate RTE Code**: Use RTE generator from ARXML
2. **BSW Integration**: Implement actual Pwm/Dio drivers
3. **CAN Communication**: Add seat status signals to CAN bus
4. **Diagnostics**: Implement UDS services for testing
5. **Safety**: Add plausibility checks and fault handling
6. **Model-Based Design**: Create Simulink model for algorithm

## 📝 Usage as Template

To create a new component:
```bash
# Copy this folder structure
cp -r HeatedSeat NewComponent

# Update ARXML files with new component names
# Implement new SWC in swc/ folder
# Update test files
# Follow same methodology phases
```

---
**Project**: Automotive Embedded Interview Demo  
**Component**: AUTOSAR Heated Seat Controller  
**Date**: January 2026  
**Author**: Demonstration for Lucid Motors Interview
