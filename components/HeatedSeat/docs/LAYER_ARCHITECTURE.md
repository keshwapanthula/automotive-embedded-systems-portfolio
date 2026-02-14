# AUTOSAR Heated Seat Component - Complete Layer Architecture

## Overview
This document describes all AUTOSAR layers implemented in the Heated Seat component, following the AUTOSAR 4.0 layered architecture.

---

## 🏗️ AUTOSAR Layer Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                   APPLICATION LAYER                         │
│  ┌──────────────────────────────────────────────────────┐  │
│  │  HeatedSeat SWC (Software Component)                 │  │
│  │  - Dual-zone heating control logic                   │  │
│  │  - State machines (left/right seats)                 │  │
│  │  - Safety checks (occupancy detection)               │  │
│  │  Files: HeatedSeat.c/h                               │  │
│  └──────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────┘
                           ↕ RTE API
┌─────────────────────────────────────────────────────────────┐
│                 RTE (Runtime Environment)                   │
│  - Component communication (S/R, C/S interfaces)            │
│  - Event triggering and runnable scheduling                 │
│  - Inter-component data exchange                            │
│  Files: Rte_HeatedSeat.h                                    │
└─────────────────────────────────────────────────────────────┘
                           ↕ BSW API
┌─────────────────────────────────────────────────────────────┐
│                    SERVICE LAYER                            │
│  ┌────────────────┐  ┌────────────────┐  ┌──────────────┐  │
│  │  COM Services  │  │  Memory Mgmt   │  │ Diagnostics  │  │
│  │  ─────────────  │  │  ────────────   │  │ ───────────   │  │
│  │  • Com         │  │  • NvM         │  │ • Dem        │  │
│  │  • PduR        │  │  • MemIf       │  │ • Dcm        │  │
│  │                │  │                │  │ • FiM        │  │
│  └────────────────┘  └────────────────┘  └──────────────┘  │
│  ┌────────────────┐  ┌────────────────┐  ┌──────────────┐  │
│  │  System Svcs   │  │  ECU Mgmt      │  │ OS           │  │
│  │  ─────────────  │  │  ────────────   │  │ ──────────   │  │
│  │  • BswM        │  │  • EcuM        │  │ • Tasks      │  │
│  │  • ComM        │  │  • Wdg         │  │ • Alarms     │  │
│  └────────────────┘  └────────────────┘  └──────────────┘  │
└─────────────────────────────────────────────────────────────┘
                           ↕ HAL API
┌─────────────────────────────────────────────────────────────┐
│              ECU ABSTRACTION LAYER                          │
│  ┌────────────────┐  ┌────────────────┐  ┌──────────────┐  │
│  │  Communication │  │  Memory        │  │ I/O          │  │
│  │  ─────────────  │  │  ────────────   │  │ ──────────   │  │
│  │  • CanIf       │  │  • Fee         │  │ • IoHwAb     │  │
│  │  • CanTp       │  │  • Ea          │  │              │  │
│  └────────────────┘  └────────────────┘  └──────────────┘  │
└─────────────────────────────────────────────────────────────┘
                           ↕ MCAL API
┌─────────────────────────────────────────────────────────────┐
│        MCAL (Microcontroller Abstraction Layer)            │
│  ┌────────────────┐  ┌────────────────┐  ┌──────────────┐  │
│  │  Communication │  │  Memory        │  │ I/O & ADC    │  │
│  │  ─────────────  │  │  ────────────   │  │ ──────────   │  │
│  │  • Can         │  │  • Fls         │  │ • Dio        │  │
│  │                │  │  • Eep         │  │ • Pwm        │  │
│  │                │  │                │  │ • Adc        │  │
│  └────────────────┘  └────────────────┘  └──────────────┘  │
│  ┌──────────────────────────────────────────────────────┐  │
│  │  MCU Control                                         │  │
│  │  ──────────────                                       │  │
│  │  • Mcu, Port, Gpt, Wdg                               │  │
│  └──────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────┘
                           ↕ Register Access
┌─────────────────────────────────────────────────────────────┐
│                      HARDWARE                               │
│  • ARM Cortex-M4 Microcontroller (STM32F4 example)         │
│  • Flash Memory (256KB for NvM storage)                    │
│  • CAN Controller (500 kbps Body CAN)                      │
│  • PWM Timers (2 channels @ 1kHz for heating coils)        │
│  • GPIO (2 LEDs for user feedback)                         │
│  • ADC (6 channels for switches, sensors, temperature)     │
└─────────────────────────────────────────────────────────────┘
```

---

## 📦 Layer 1: Application Layer

### **Software Components (SWC)**

| File | Purpose | Runnables | Interfaces |
|------|---------|-----------|------------|
| `HeatedSeat.c/h` | Main control logic | 6 runnables | 6 ports (S/R, C/S) |

**Runnables:**
1. `Runnable_seatswitchLeft` (10ms) - Read left switch
2. `Runnable_SeatSwitchRight` (10ms) - Read right switch
3. `Runnable_HeatingElementLeftOp` (10ms) - Control left heating
4. `Runnable_HeatingElementRightOp` (10ms) - Control right heating
5. `Runnable_DialLedLeft` (100ms) - Update left LED
6. `Runnable_DialLedRight` (100ms) - Update right LED

**State Management:**
- Dual independent state machines (left/right seats)
- Heating levels: OFF → LOW → MEDIUM → HIGH
- Safety logic: Occupancy detection required for heating

---

## 📦 Layer 2: RTE (Runtime Environment)

### **RTE Interface**

| File | Purpose | API Type |
|------|---------|----------|
| `Rte_HeatedSeat.h` | Component communication | S/R, C/S APIs |

**Communication Patterns:**
- **Sender-Receiver**: Seat status, LED data
- **Client-Server**: Heating coil operations
- **Event-triggered**: Switch changes, periodic timers

---

## 📦 Layer 3: Service Layer

### **3.1 COM Services**

| Module | Files | Purpose | Configuration |
|--------|-------|---------|---------------|
| **Com** | `Com_Integration.c/h` | Signal packing/unpacking | `ComStackConfiguration.arxml` |
| **CanIf** | `CanIf_Integration.c/h` | CAN hardware abstraction | 500 kbps Body CAN |
| **PduR** | *(implicit)* | PDU routing | COM ↔ CanIf |

**Messages:**
- TX: 0x2A0 (Left Status), 0x2A1 (Right Status) @ 100ms
- RX: 0x1F0 (Commands) - event-based

**Signals:**
- Heating level, seat temperature, occupancy status
- Heating enable/disable commands

### **3.2 Memory Management Services**

| Module | Files | Purpose | Storage |
|--------|-------|---------|---------|
| **NvM** | `NvM_Integration.c/h` | Non-volatile RAM manager | `MemoryConfiguration.arxml` |
| **MemIf** | `MemIf_Integration.c/h` | Memory abstraction | Device routing |

**Stored Data:**
- Block 1: Left seat heating level (1 byte)
- Block 2: Right seat heating level (1 byte)
- Block 3: User preferences (4 bytes)

**Features:**
- Automatic read on startup
- Write-on-change with debouncing
- Default value restoration
- Job end notifications

### **3.3 Diagnostic Services**

| Module | Files | Purpose | DTCs |
|--------|-------|---------|------|
| **Dem** | `Dem_Integration.c/h` | Diagnostic event manager | 6 DTCs |

**Diagnostic Trouble Codes:**
- 0xC10001: Left heating coil fault (open circuit)
- 0xC10002: Right heating coil fault (open circuit)
- 0xC10003: Left temperature sensor fault
- 0xC10004: Right temperature sensor fault
- 0xC10005: Left seat overheat protection
- 0xC10006: Right seat overheat protection

**Monitoring:**
- Coil current monitoring (open circuit detection)
- Temperature sensor plausibility checks
- Overheat protection (HOT + heating active)
- Fault debouncing (5-10 cycles)

### **3.4 Operating System**

| Module | Files | Purpose | Tasks |
|--------|-------|---------|-------|
| **OS** | `Os_HeatedSeat.c/h` | Task scheduling | 2 cyclic tasks |

**Tasks:**
- `Task_HeatedSeat_10ms` - Priority 10 (control loop)
- `Task_HeatedSeat_100ms` - Priority 5 (LED updates)

**Alarms:**
- `Alarm_HeatedSeat_10ms` - Activates main task
- `Alarm_HeatedSeat_100ms` - Activates LED task

---

## 📦 Layer 4: ECU Abstraction Layer

### **4.1 Communication Abstraction**

| Module | Files | Purpose | Hardware |
|--------|-------|---------|----------|
| **CanIf** | `CanIf_Integration.c/h` | CAN interface | CAN0 controller |

**Features:**
- CAN ID filtering (0x1F0, 0x2A0, 0x2A1)
- Bus-off detection and recovery (max 3 attempts)
- TX confirmation callbacks
- RX indication with routing
- Mode management (ONLINE/OFFLINE/SLEEP)

### **4.2 Memory Abstraction**

| Module | Files | Purpose | Flash Sectors |
|--------|-------|---------|---------------|
| **Fee** | `Fee_Integration.c/h` | Flash EEPROM emulation | 2x 128KB sectors |

**Flash Organization:**
- Sector 0 (0x08080000): Active data blocks
- Sector 1 (0x080A0000): Backup/swap for wear leveling
- Virtual page size: 8 bytes
- Block overhead: 8 bytes (header)

**Features:**
- 3 virtual blocks mapped to Flash
- Wear leveling (50-100 write cycles)
- Block validity tracking
- Read/write/erase/invalidate operations

---

## 📦 Layer 5: MCAL (Microcontroller Abstraction Layer)

### **5.1 Communication Drivers**

| Driver | Purpose | Configuration | Specification |
|--------|---------|---------------|---------------|
| **Can** | CAN frame TX/RX | Controller 0 | 500 kbps, Standard CAN (11-bit) |

**Configuration:**
- Baudrate: 500 kbps
- Bit timing: Auto-calculated for 48MHz MCU clock
- TX/RX buffers: Hardware FIFOs

### **5.2 Memory Drivers**

| Driver | Files | Purpose | Flash Range |
|--------|-------|---------|-------------|
| **Fls** | `Fls_Integration.c/h` | Internal Flash driver | 0x08080000 - 0x080BFFFF |

**Flash Characteristics:**
- Technology: NOR Flash
- Sector size: 128KB
- Page size: 8 bytes (programming unit)
- Erase granularity: Sector
- Endurance: ~10,000 erase cycles

**Operations:**
- Read: Direct memory access (32 bytes/cycle)
- Write: Page programming (8 bytes/cycle)
- Erase: Sector erase (~2 seconds)
- Hardware unlock/lock protection

### **5.3 I/O Drivers**

| Driver | Files | Purpose | Pins/Channels |
|--------|-------|---------|---------------|
| **Dio** | `Dio_Integration.c/h` | Digital I/O for LEDs | PORTA[0:1] |
| **Pwm** | `Pwm_Integration.c/h` | PWM for heating coils | 2 channels @ 1kHz |
| **Adc** | `Adc_Integration.c/h` | Analog inputs | 6 channels (12-bit) |

**DIO Configuration:**
- Port: PORTA
- Pin 0: Left LED output
- Pin 1: Right LED output
- Blinking: Software-controlled @ 500ms rate

**PWM Configuration:**
- Frequency: 1kHz (1ms period)
- Resolution: 8-bit (0-100% duty cycle)
- Channels:
  - CH0: Left heating coil
  - CH1: Right heating coil
- Power levels: 0%, 33%, 66%, 100%

**ADC Configuration:**
- Resolution: 12-bit (0-4095)
- Reference: 3.3V
- Conversion: Continuous mode
- Channels:
  - CH0: Left seat switch (rotary dial)
  - CH1: Right seat switch (rotary dial)
  - CH2: Left seat occupancy sensor
  - CH3: Right seat occupancy sensor
  - CH4: Left seat temperature (NTC thermistor)
  - CH5: Right seat temperature (NTC thermistor)

---

## 📄 Configuration Files (ARXML)

| File | Layer | Purpose | Elements |
|------|-------|---------|----------|
| `heatedseat.arxml` | Application | SWC interface description | 3 SWC types, 3 interfaces |
| `SystemDescription.arxml` | System | ECU allocation & composition | ECU instances, mappings |
| `EcuConfiguration.arxml` | BSW | RTE, OS, BSW config | Tasks, PWM, DIO, RTE |
| `ComStackConfiguration.arxml` | Service | COM stack config | Signals, I-PDUs, CAN IDs |
| `MemoryConfiguration.arxml` | Service | Memory stack config | NvM blocks, Fee, Fls |

---

## 🔧 Additional Configuration Files

| File | Purpose | Format | Usage |
|------|---------|--------|-------|
| `HeatedSeat.dbc` | CAN database | Vector DBC | CANalyzer/CANoe analysis |
| `Makefile` | Build system | GNU Make | GCC ARM compilation |
| `Os_HeatedSeat.c/h` | OS task implementation | C source | Task bodies & alarms |

---

## 🔄 Data Flow Examples

### **Example 1: User Adjusts Heating Level**

```
1. Hardware:
   User rotates left seat dial → ADC0 voltage changes

2. MCAL:
   Adc_ReadSwitchLeft() → returns position (0-3)

3. Application:
   Runnable_seatswitchLeft() → detects change → updates state

4. Application:
   Runnable_HeatingElementLeftOp() → calculates PWM duty cycle

5. MCAL:
   Pwm_SetHeatingCoilLeft(66, TRUE) → sets 66% duty cycle

6. Hardware:
   Heating coil receives PWM signal → produces heat
```

### **Example 2: Send Status to CAN Network**

```
1. Application:
   Runnable_DialLedLeft() → reads heating level (2=MEDIUM)

2. Service (COM):
   Com_SendSeatStatusLeft(level=2, temp=1, occupied=TRUE, active=TRUE)
   → Packs into 8-byte frame

3. Service (CanIf):
   CanIf TX queue → Message 0x2A0

4. MCAL (Can):
   Can_Write() → Transmits CAN frame

5. Hardware:
   CAN controller → Frame on Body CAN bus @ 500 kbps
```

### **Example 3: Store User Preference**

```
1. Application:
   NvM_SaveLeftLevel(2) → Store MEDIUM level

2. Service (NvM):
   NvM_WriteBlock(BLOCK_1, &level) → Job scheduled

3. Service (MemIf):
   MemIf_Write(DEVICE_FEE, BLOCK_1, &level) → Route to Fee

4. ECU Abstraction (Fee):
   Fee_Write(BLOCK_1, &level) → Calculate Flash address

5. MCAL (Fls):
   Fls_Write(0x08080008, &level, 1) → Program Flash page

6. Hardware:
   Flash memory updated → Data persists across power cycles
```

---

## 📊 Memory Footprint Estimate

| Layer | Code Size | RAM | Flash/NvM |
|-------|-----------|-----|-----------|
| Application (SWC) | ~6 KB | ~200 bytes | - |
| RTE | ~2 KB | ~100 bytes | - |
| Services (COM, NvM, Dem) | ~15 KB | ~1 KB | - |
| ECU Abstraction (Fee, CanIf) | ~8 KB | ~512 bytes | - |
| MCAL (Pwm, Dio, Adc, Fls, Can) | ~12 KB | ~256 bytes | - |
| OS | ~4 KB | ~512 bytes | - |
| **Total** | **~47 KB** | **~2.5 KB** | **6 bytes** |

---

## 🎯 Component Completeness Checklist

### Application Layer ✅
- [x] SWC implementation (HeatedSeat.c/h)
- [x] ARXML interface description (heatedseat.arxml)
- [x] State machines for dual-zone control
- [x] Safety logic (occupancy checks)

### RTE Layer ✅
- [x] RTE header (Rte_HeatedSeat.h)
- [x] S/R and C/S communication patterns
- [x] Event definitions

### Service Layer ✅
- [x] COM module (signal packing/unpacking)
- [x] NvM (persistent storage)
- [x] Dem (diagnostics & DTCs)
- [x] OS tasks and alarms
- [x] COM stack configuration

### ECU Abstraction Layer ✅
- [x] CanIf (CAN abstraction)
- [x] Fee (Flash EEPROM emulation)
- [x] MemIf (memory abstraction)

### MCAL Layer ✅
- [x] Pwm driver (heating coil control)
- [x] Dio driver (LED control)
- [x] Adc driver (sensor reading)
- [x] Fls driver (Flash programming)
- [x] Can driver (CAN communication)

### Configuration ✅
- [x] System description (ECU mapping)
- [x] ECU configuration (RTE, OS, BSW)
- [x] COM stack configuration
- [x] Memory stack configuration
- [x] CAN database (DBC file)

### Build & Test ✅
- [x] Makefile (GCC ARM)
- [x] Unit tests (test_heatedseat.c)
- [x] Documentation (README, guides)

---

## 🚀 Next Steps for Production

1. **RTE Generation**: Use RTE generator to create full RTE implementation
2. **BSW Configuration Tool**: Use Vector DaVinci or EB tresos to generate BSW code
3. **Integration Testing**: Test on actual ECU hardware
4. **UDS Diagnostics**: Implement full UDS services (ISO 14229)
5. **Network Management**: Add ComM and Nm for CAN sleep/wakeup
6. **Calibration**: Create A2L file for parameter tuning
7. **Safety Certification**: ASIL-B analysis and documentation (ISO 26262)

---

**Document Version**: 1.0  
**Date**: January 2026  
**Component**: AUTOSAR Heated Seat Controller  
**Target**: Automotive Body Control Module  
**AUTOSAR Version**: 4.0
