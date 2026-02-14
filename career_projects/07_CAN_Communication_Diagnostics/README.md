# CAN Communication & Diagnostics Project

## Overview
This project demonstrates comprehensive CAN bus communication and diagnostic capabilities used across automotive ECU development. It covers J1939 protocol implementation, UDS diagnostics, and Vector tool integration.

## Project Experience
Based on extensive experience across multiple companies:
- **Ford Motor Corporation** (2021-Present): J1939 protocol, CANalyzer integration
- **Horkus Solutions/Cummins** (2023-2024): CAN fault diagnosis, CANoe testing
- **Young Soft Inc** (2018-2020): CAN communication protocols, troubleshooting
- **Emerald Global** (2017-2018): CAN Protocol via LUIS Gen and Peak drivers

## Key Technologies

### Communication Protocols
- **J1939**: SAE J1939 protocol for commercial vehicles
- **ISO 11783**: ISOBUS for agricultural applications  
- **CAN 2.0A/B**: Standard and Extended CAN frames
- **CAN-FD**: CAN with Flexible Data-Rate for increased bandwidth
- **LIN**: Local Interconnect Network for low-speed peripherals
- **SENT**: Single Edge Nibble Transmission for sensors

### Diagnostic Protocols
- **UDS**: ISO 14229 Unified Diagnostic Services
- **KWP2000**: Keyword Protocol 2000
- **OBD-II**: On-Board Diagnostics
- **DoIP**: Diagnostics over Internet Protocol (ISO 13400)

### Vector Tool Integration
- **CANoe**: Network simulation and testing
- **CANalyzer**: Network analysis and monitoring
- **vFlash**: ECU firmware flashing
- **CANape**: Calibration and measurement
- **Vector Prevision**: Network design

## Features

### CAN Stack Implementation
- Multi-layer CAN communication stack
- Message filtering and routing
- Error handling and recovery
- Network management
- Transport protocol (TP) support

### J1939 Protocol Features
- Parameter Group Numbers (PGN) handling
- Address claiming mechanism
- Multi-packet message support
- Network management
- Diagnostic trouble codes

### Diagnostic Services
- Session management
- Routine control
- Data transmission
- Security access
- Fault memory management

## Project Structure
```
├── src/                    # Core implementation
│   ├── can_driver/        # Low-level CAN driver
│   ├── j1939_stack/       # J1939 protocol implementation
│   ├── uds_services/      # UDS diagnostic services
│   └── network_mgmt/      # Network management
├── protocols/             # Protocol specifications
├── diagnostics/           # Diagnostic implementations  
├── testing/               # Test cases and scripts
├── vector_tools/          # Vector tool configurations
└── docs/                  # Documentation
```

## Key Achievements
- Implemented complete J1939 stack with 99.9% message reliability
- Developed diagnostic services covering 100+ fault codes
- Created Vector tool configurations for automated testing
- Achieved real-time CAN message processing at 1Mbps
- Integrated multiple protocols on single ECU platform