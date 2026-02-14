# KL25Z Body Control Module

## Overview
This project implements an automotive **Body Control Module (BCM)** on the **Freedom KL25Z** board as part of a multi-ECU automotive development system. It works in conjunction with the **S32K312 Engine Control Unit** to demonstrate real-world automotive architecture.

## System Architecture

```
┌─────────────────┐    CAN Bus     ┌─────────────────────┐
│   S32K312 ECU   │◄──────────────►│  KL25Z Body Control │
│  (Engine/Power) │   250 kbps     │     Module (BCM)    │
│                 │                │                     │
│ - Engine RPM    │                │ - Door control      │
│ - Coolant temp  │                │ - Security system   │
│ - Vehicle speed │                │ - Interior lighting │
│ - Power mgmt    │                │ - Status monitoring │
└─────────────────┘                └─────────────────────┘
```

## Features

### 🚗 Automotive Functions
- **Door Lock Control**: Manage vehicle door lock/unlock states
- **Security System**: Arm/disarm vehicle security with alarm
- **Interior Lighting**: Control cabin lighting based on door status
- **Vehicle State Monitoring**: Monitor engine status from S32K312
- **CAN Communication**: J1939-based messaging with Engine ECU

### 🔧 Development Features  
- **Multi-board testing**: Test automotive scenarios with two ECUs
- **Real-time visualization**: RGB LED shows vehicle state
- **Touch interface**: Capacitive touch slider for user input
- **Comprehensive logging**: Debug output via UART
- **Interview-ready**: Demonstrates automotive knowledge

## Hardware Requirements

### KL25Z Freedom Board (MKL25Z128VLK4)
- **MCU**: ARM Cortex-M0+, 48MHz
- **Memory**: 128KB Flash, 16KB RAM  
- **Peripherals**: CAN, UART, SPI, I2C, ADC, Touch
- **Debug**: Built-in OpenSDA (no external programmer needed)
- **Power**: USB powered

### Connections (CAN Bus)
```
KL25Z (BCM)          S32K312 (ECU)
PTE24 (CAN0_RX) ──── CAN_RX
PTE25 (CAN0_TX) ──── CAN_TX  
GND             ──── GND
```

## Installation & Build

### 1. Install Toolchain
```bash
# Download ARM GCC from:
# https://developer.arm.com/downloads/-/gnu-rm

# Verify installation
arm-none-eabi-gcc --version
```

### 2. Build the Project
```bash
# Option A: Use build script (Windows)
cd c:\Workspace Embedded
build_kl25z.bat

# Option B: Use Makefile directly
cd kl25z_projects/body_control_module
make all
```

### 3. Flash to Board

**Method A: Drag-and-Drop (Recommended)**
```bash
# KL25Z appears as USB drive when connected
# Copy file to USB drive:
copy build\kl25z_bcm.bin E:\firmware.bin

# Or use Makefile:
make flash-mbed
```

**Method B: OpenOCD**
```bash
# Install OpenOCD, then:
make flash
```

## Usage

### LED Status Indicators
- 🟢 **Green**: Normal operation, security disarmed
- 🔵 **Blue**: Security system armed
- 🔴 **Red (steady)**: Engine running  
- 🔴 **Red (blinking)**: Security alarm active
- 🟡 **Yellow**: Doors unlocked (Red + Green)

### Touch Controls
- **Touch slider**: Simulates key fob - unlocks doors and disarms security

### CAN Messages
The BCM communicates with the S32K312 ECU using these J1939-based messages:

**Received from S32K312:**
- `0x0CF00400`: Engine RPM
- `0x0CFEE400`: Engine Temperature 
- `0x0CFEF400`: Vehicle Speed

**Sent to S32K312:**
- `0x18FF5001`: Door Status
- `0x18FF5002`: Lighting Control  
- `0x18FF5003`: Security Status

## Development Workflow

### Multi-Board Testing
1. **Build both projects**:
   ```bash
   # S32K312 Engine ECU
   build_and_flash.bat
   
   # KL25Z Body Control Module  
   build_kl25z.bat
   ```

2. **Connect CAN bus** between boards

3. **Test scenarios**:
   - Start S32K312 → KL25Z shows engine running (red LED)
   - Touch KL25Z slider → Doors unlock, security disarms
   - Simulate engine off → KL25Z shows normal state (green LED)

### Debugging
```bash
# Start OpenOCD + GDB session
make debug

# Or monitor via UART (if connected):
# 115200 baud, 8N1
```

## File Structure
```
kl25z_projects/body_control_module/
├── src/
│   ├── main.c              # Main BCM application
│   └── startup_kl25z.c     # Startup code & vector table
├── build/                  # Build output (generated)
├── Makefile               # Build system  
├── MKL25Z128VLK4.ld      # Linker script
└── README.md             # This file
```

## Integration with S32K312 Project

This KL25Z BCM project is designed to work with the main automotive project:

### Related Files
- `c:\Workspace Embedded\src\bootloader\` - S32K312 bootloader
- `c:\Workspace Embedded\career_projects\07_CAN_Communication_Diagnostics\` - CAN protocols
- `c:\Workspace Embedded\src\communication\` - Communication stack

### Build Both Projects
```bash
# Complete multi-board build
cd c:\Workspace Embedded
build_and_flash.bat     # S32K312
build_kl25z.bat         # KL25Z
```

## Interview Talking Points

This project demonstrates:
- ✅ **Multi-ECU automotive systems**
- ✅ **CAN bus communication protocols**  
- ✅ **Real-time embedded programming**
- ✅ **Automotive safety concepts**
- ✅ **Cross-platform development skills**
- ✅ **System integration testing**

## Troubleshooting

### Build Issues
- **ARM GCC not found**: Download and add to PATH
- **Memory overflow**: Reduce stack size in linker script
- **Compile errors**: Check MKL25Z4.h header path

### Flash Issues  
- **USB drive not appearing**: Try different USB cable/port
- **OpenOCD errors**: Install OpenOCD and check drivers
- **Board not responding**: Hold reset while connecting

### Runtime Issues
- **No LED activity**: Check power and reset
- **CAN not working**: Verify wiring and baudrate (250kbps)
- **Touch not responsive**: Check TSI configuration

## Next Steps

### Enhancements
- [ ] Add LIN bus support for additional peripherals
- [ ] Implement UDS diagnostics
- [ ] Add EEPROM storage for configuration
- [ ] Integrate with automotive test tools (CANoe/CANalyzer)

### Integration
- [ ] Connect to TM4C123 board for 3-ECU system
- [ ] Add Ethernet gateway functionality
- [ ] Implement over-the-air update capability

---

**Note**: This is part of a comprehensive automotive embedded systems portfolio demonstrating 9+ years of professional experience in automotive software development.