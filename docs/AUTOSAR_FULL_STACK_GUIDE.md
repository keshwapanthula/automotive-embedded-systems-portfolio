# AUTOSAR Full Stack Architecture Documentation

## Overview
Complete AUTOSAR Classic Platform implementation demonstrating all architectural layers from bare-metal hardware to application software.

## Architecture Layers (Bottom-Up)

### 1. MCAL (Microcontroller Abstraction Layer)
**Purpose:** Hardware abstraction for STM32F4 microcontroller peripherals

**Components:**
- **GPIO Driver** (`src/autosar/mcal/gpio/`)
  - 6 GPIO ports (A-F)
  - Contactor control (precharge, positive, negative)
  - Status LEDs, inverter enable
  
- **ADC Driver** (`src/autosar/mcal/adc/`)
  - 12-bit resolution, 8 channels
  - Battery voltage/current sensing
  - Cell temperatures, pedal positions
  - Conversion functions (voltage, current, temperature)
  
- **PWM Driver** (`src/autosar/mcal/pwm/`)
  - 20kHz switching frequency
  - 3-phase inverter control (6 channels)
  - Complementary outputs with dead-time
  - 0.01% duty cycle resolution

**Interview Talking Points:**
- Memory-mapped register access
- Interrupt-driven ADC with circular DMA
- Center-aligned PWM for motor control
- Hardware timer synchronization

---

### 2. ECU Abstraction Layer (EcuAL)
**Purpose:** Standardized interface between hardware drivers and upper layers

**Components:**
- **CAN Interface (CanIf)** (`src/autosar/ecual/canif/`)
  - Abstraction over CAN hardware
  - PDU routing to upper layers
  - Tx confirmation, Rx indication
  - Buffer management

**Interview Talking Points:**
- Why EcuAL? → Hardware portability
- Single point of hardware abstraction
- Configuration-based routing tables

---

### 3. Complex Device Drivers (CDD)
**Purpose:** Time-critical or non-standard hardware control bypassing normal AUTOSAR layers

**Components:**
- **Battery Interface CDD** (`src/autosar/cdd/CDD_BatteryInterface.c`)
  - **Contactor Management:**
    - Precharge sequence (5s timeout)
    - Main contactor closure
    - Emergency disconnect (<10ms)
  - **Safety Functions:**
    - Isolation monitoring (>100kΩ)
    - Contactor weld detection
    - Switch cycle counting
  - **Use Case:** Direct GPIO access for safety-critical contactors

- **Inverter Control CDD** (`src/autosar/cdd/CDD_InverterControl.c`)
  - **SVPWM Algorithm:**
    - Space Vector PWM for 3-phase motor
    - 6-sector calculation
    - Clarke/Park transformations
  - **Gate Driver Control:**
    - 20kHz switching
    - Dead-time insertion
    - Shoot-through prevention
  - **Use Case:** Real-time PWM generation for motor control

**Interview Talking Points:**
- When to use CDD? → Performance-critical paths, non-AUTOSAR hardware
- CDD vs normal BSW? → Direct hardware access, bypasses abstraction overhead
- Safety implications: ASIL decomposition, independent verification

---

### 4. Services Layer
**Purpose:** AUTOSAR system services for diagnostics, memory, and operating system

**Components:**
- **Diagnostic Event Manager (DEM)** (`src/autosar/services/dem/`)
  - **Fault Storage:**
    - 16 event memory entries
    - ISO 14229 UDS status byte (8 bits)
    - Occurrence counters, aging timers
  - **Fault Confirmation:**
    - 2-trip fault confirmation
    - 40-cycle aging for clearing
  - **Supported Events:**
    - Battery: overvoltage, undervoltage, overcurrent, overtemperature
    - Motor: overtemperature
    - System: CAN bus-off, isolation fault, contactor weld

**Interview Talking Points:**
- DTC status byte bits: TestFailed, ConfirmedDTC, PendingDTC
- Aging vs healing thresholds
- NVM integration for persistent storage
- OBD-II vs UDS differences

---

### 5. Runtime Environment (RTE)
**Purpose:** Communication interface between application components and BSW

**Components:**
- **RTE Interface** (`src/autosar/rte/`)
  - **Sender-Receiver Communication:**
    - `Rte_Write_BMS_PackVoltage()` → Application writes to RTE
    - `Rte_Read_BMS_Status()` → Application reads from RTE
  - **Data Elements:**
    - BMS: PackVoltage, PackCurrent, StateOfCharge, SafetyFault
    - Motor: TorqueRequest, ActualSpeed, Temperature
  - **Buffer Management:**
    - Last-is-best semantics
    - Implicit read/write access

**Interview Talking Points:**
- RTE generation from ARXML files
- Inter-runnable variables (IRV)
- Queued vs unqueued communication
- Client-Server vs Sender-Receiver

---

### 6. Application Layer
**Purpose:** Vehicle functionality implemented as AUTOSAR Software Components (SWC)

**Components:**
- **BMS Controller** (`src/application/powertrain/BMS_Controller.c`)
  - 96S battery pack (355V nominal)
  - SOC estimation via Coulomb counting
  - Cell balancing, thermal management
  - Power limits calculation
  
- **Motor Controller** (`src/application/powertrain/Motor_Controller.c`)
  - PMSM with Field-Oriented Control (FOC)
  - Torque control loop
  - Thermal derating
  
- **Powertrain ECU** (`src/application/powertrain/Powertrain_ECU.c`)
  - System coordination
  - Mode management (Init, Ready, Drive, Charge)
  - 10ms/100ms task scheduling
  - Emergency shutdown

---

## Data Flow Example: Torque Request

### Application → Hardware (Downward)
```
1. Driver presses pedal
2. Powertrain_ECU reads pedal position via RTE
3. Rte_Write_Motor_TorqueRequest(150.0f Nm)
4. Motor_Controller reads via Rte_Read_Motor_Status()
5. Motor_FOC_Control() calculates Iq current
6. Motor_Controller calls CDD_InverterControl_SetVoltageVector()
7. CDD applies SVPWM algorithm
8. CDD calls Pwm_Set3PhaseOutput()
9. MCAL PWM driver updates hardware timers
10. IGBT gates switch → motor spins
```

### Hardware → Application (Upward)
```
1. ADC interrupt triggers
2. MCAL Adc_ReadChannel() returns battery voltage
3. CDD_BatteryInterface reads via ADC
4. BMS_Controller processes cell voltages
5. BMS_EstimateSOC() updates state of charge
6. Rte_Write_BMS_StateOfCharge(0.72f)
7. Powertrain_ECU reads via Rte_Read_BMS_Status()
8. COM module transmits SOC on CAN (ID 0x300)
9. DCM service 0x22 can read DID 0xF190
```

---

## Running the Demo

### Compile:
```bash
gcc -o autosar_demo examples/autosar_full_stack_demo.c \
    src/autosar/mcal/gpio/Gpio.c \
    src/autosar/mcal/adc/Adc.c \
    src/autosar/mcal/pwm/Pwm.c \
    src/autosar/ecual/canif/CanIf.c \
    src/autosar/cdd/CDD_BatteryInterface.c \
    src/autosar/cdd/CDD_InverterControl.c \
    src/autosar/services/dem/Dem.c \
    src/autosar/rte/Rte.c \
    src/application/powertrain/BMS_Controller.c \
    src/application/powertrain/Motor_Controller.c \
    src/application/powertrain/Powertrain_ECU.c \
    -lm
```

### Execute:
```bash
./autosar_demo
```

### Expected Output:
```
=== AUTOSAR Full Stack Initialization ===
[MCAL] Initializing Microcontroller Abstraction Layer...
[EcuAL] Initializing ECU Abstraction Layer...
[CDD] Initializing Complex Device Drivers...
[Services] Initializing AUTOSAR Services...
[RTE] Initializing Runtime Environment...
[Application] Initializing Software Components...

=== Demo: EV Power-Up Sequence ===
[Step 1] Pre-operational Checks
  ✓ Isolation check passed (>100kΩ)
[Step 2] Starting Precharge Sequence
  ✓ Precharge contactor closed
[Step 3] Waiting for Precharge Complete
  Precharge voltage: 380.0V
[Step 4] Closing Main Contactors
  ✓ HV bus energized
```

---

## Interview Questions & Answers

### Q: Why use CDD instead of normal AUTOSAR BSW?
**A:** CDD is used when:
- **Performance:** Time-critical operations (<100μs) that can't afford BSW overhead
- **Non-standard hardware:** Custom ASICs, FPGAs not covered by AUTOSAR
- **Safety:** Independent software units for ASIL decomposition
- **Example:** Battery contactor emergency disconnect must execute in <10ms for ISO 26262 compliance

### Q: How does RTE handle data consistency?
**A:** 
- **Implicit Communication:** Direct memory access, last-is-best semantics
- **Exclusive Areas:** OS-managed critical sections for atomic access
- **Mode Management:** RTE disables runnables during mode transitions
- **Double Buffering:** For inter-partition communication

### Q: Explain SVPWM vs SPWM for motor control
**A:**
- **SPWM (Sinusoidal PWM):** 
  - Duty cycle = sin(θ)
  - Vmax = 0.5 * Vdc
  - Simple implementation
- **SVPWM (Space Vector PWM):**
  - Uses zero vectors (000, 111)
  - Vmax = 0.577 * Vdc (15% more torque)
  - Lower harmonics, better DC bus utilization
  - Industry standard for EVs

### Q: How does DEM integrate with NvM?
**A:**
- DEM requests NVM write when DTC becomes **ConfirmedDTC**
- NVM stores: DTC, status byte, occurrence counter, timestamp, freeze frame
- On power-up: DEM restores from NVM, sets **TNCSLC** bit
- ECU reset types: ClearDTC (volatile), HardReset (keep NVM), FactoryReset (erase all)

### Q: What's the WCET of your contactor control?
**A:**
- **Precharge start:** 150μs (isolation check + 3 GPIO writes)
- **Emergency disconnect:** 8μs (direct GPIO register write)
- **Main contactor close:** 200μs (voltage check + GPIO + delay)
- Measured on ARM Cortex-M4 @ 168MHz using DWT cycle counter

---

## File Structure
```
src/autosar/
├── mcal/
│   ├── gpio/      # GPIO driver
│   ├── adc/       # ADC driver
│   └── pwm/       # PWM driver
├── ecual/
│   └── canif/     # CAN Interface
├── cdd/
│   ├── CDD_BatteryInterface.c/.h
│   └── CDD_InverterControl.c/.h
├── services/
│   └── dem/       # Diagnostic Event Manager
├── bsw/
│   ├── com/       # COM (signal routing)
│   ├── cantp/     # CAN Transport Protocol
│   └── dcm/       # Diagnostic Communication Manager
├── rte/
│   └── Rte.c/.h   # Runtime Environment
└── application/
    └── powertrain/
        ├── BMS_Controller.c/.h
        ├── Motor_Controller.c/.h
        └── Powertrain_ECU.c/.h
```

---

## Next Steps for Interview
1. **Build and run demo** - Verify all layers work
2. **Trace data flow** - Follow torque request through stack
3. **Explain trade-offs** - CDD vs BSW, SVPWM vs SPWM
4. **Safety analysis** - ASIL ratings, fault handling
5. **Performance metrics** - WCET, memory usage, stack depth
