# Engine Control Systems Project

## Overview
This project demonstrates comprehensive engine control system development for both Natural Gas and Internal Combustion engines. The system includes advanced control algorithms, diagnostic capabilities, and compliance with automotive standards.

## Project Experience
Based on professional experience at:
- **Horkus Solutions/Cummins** (2023-2024): Natural Gas Engine Control
- **Young Soft Inc** (2018-2020): IC Engine Control Systems  
- **Emerald Global Consulting** (2017-2018): Engine Control Software Development

## Key Features

### Engine Types Supported
- **Natural Gas Engines**: Single ECM control with emission optimization
- **Internal Combustion Engines**: Gasoline and diesel engine variants
- **Throttle Body Control**: Electronic throttle control with safety monitoring

### Control Algorithms
- **PID Controllers**: Engine speed, torque, and emission control
- **Plant Models**: Engine dynamics and thermal modeling
- **State Machines**: Engine operating mode management
- **Feed-forward Control**: Predictive control for improved response

### Communication Protocols
- **J1939**: SAE J1939 protocol implementation
- **CAN**: High-speed CAN for real-time control
- **LIN**: Local Interconnect Network for sensors
- **Ethernet**: DoIP for diagnostics

## Technologies Used
- **Languages**: Embedded C/C++, MATLAB/Simulink
- **Tools**: MATLAB, Simulink, CANoe, CANalyzer, TRACE32
- **Testing**: HIL (Hardware-in-Loop), SIL (Software-in-Loop), MIL (Model-in-Loop)
- **Standards**: ISO 26262, SAE J1939, ISO 11783
- **RTOS**: QNX, FreeRTOS

## Project Structure
```
├── src/                    # Source code implementation
│   ├── engine_control/     # Core engine control algorithms
│   ├── pid_controllers/    # PID control implementations
│   ├── diagnostics/        # Diagnostic and fault management
│   ├── communication/      # J1939 and CAN protocols
│   └── safety/             # Safety monitoring and protection
├── simulink_models/        # MATLAB/Simulink models
│   ├── engine_models/      # Plant models
│   ├── control_models/     # Control algorithm models
│   └── test_harness/       # Model testing frameworks
├── testing/                # Test cases and validation
├── calibration/            # Calibration parameters and maps
├── config/                 # System configuration files
└── docs/                   # Project documentation
```

## Key Achievements
- Developed natural gas engine control features reducing emissions by 15%
- Implemented robust PID controllers with 99.5% stability under all conditions
- Created comprehensive diagnostic system with 100+ fault codes
- Achieved ISO 26262 ASIL-D compliance for safety-critical functions