# Hybrid Electric Vehicle Control System Project

## Overview
This project demonstrates the development of a comprehensive Hybrid Electric Vehicle (HEV) control system with advanced powertrain management, energy optimization, and regenerative braking capabilities.

## Project Experience
Based on professional experience at:
- **Global Mind Technologies** (2016-2017): Complete HEV controller development
- **Ford Motor Corporation** (2021-2023): Driveline control systems
- **Horkus Solutions/Cummins** (2023-2024): Power systems analysis

## Key Features

### Operating Modes
- **Electric Solo Mode**: Pure electric operation for low-speed driving
- **Engine Solo Mode**: ICE-only operation for highway cruising
- **Blending Mode**: Combined electric and engine operation for optimal efficiency
- **Regenerative Braking**: Energy recovery during deceleration
- **Battery Protection**: Thermal and electrical protection systems

### Control Systems
- **Energy Management**: Optimal power split between electric motor and engine
- **Battery Management**: SOC estimation, thermal management, cell balancing
- **Torque Coordination**: Seamless transition between operating modes
- **Temperature Compensation**: Performance optimization across temperature range

### Safety Features
- **Fault Detection**: Comprehensive fault monitoring and isolation
- **Thermal Protection**: Overheating prevention for battery and motor
- **Emergency Shutdown**: Safe system shutdown in fault conditions
- **ISO 26262 Compliance**: Functional safety implementation

## Technologies Used
- **Languages**: Embedded C, MATLAB/Simulink, Python
- **Hardware**: Freescale MPC565 ECU, HIL simulator
- **Tools**: MATLAB, Simulink, Moto Hawk, Trace32, CANoe
- **Communication**: CAN, LIN, Automotive Ethernet
- **Testing**: HIL, SIL, MIL, Auto-code generation

## Architecture
```
HEV Control System Architecture:
├── Vehicle Control Module (VCM)
│   ├── Driver demand interpretation
│   ├── Mode selection logic
│   └── Torque arbitration
├── Energy Management System (EMS)
│   ├── Power split optimization
│   ├── Battery SOC management
│   └── Efficiency optimization
├── Battery Management System (BMS)
│   ├── Cell monitoring and balancing
│   ├── Thermal management
│   └── Safety monitoring
├── Motor Control Unit (MCU)
│   ├── Electric motor control
│   ├── Regenerative braking
│   └── Inverter management
└── Engine Control Module (ECM)
    ├── ICE operation control
    ├── Start/stop functionality
    └── Emission optimization
```

## Key Achievements
- Developed 6 distinct subsystems for modular calibration and validation
- Implemented regenerative braking system achieving 25% energy recovery
- Created battery protection algorithms preventing thermal runaway
- Achieved seamless mode transitions with <100ms switching time
- Validated complete system through Hardware-in-Loop testing