# API Reference

## Battery Management System APIs

### Core Functions

#### `BMS_Init()`
Initializes the Battery Management System with default configuration.
- **Safety Level**: ASIL-C
- **Execution Time**: < 5ms
- **Memory Usage**: 2KB RAM

#### `BMS_RunCycle()`
Main BMS control cycle execution.
- **Period**: 10ms (100Hz)
- **Inputs**: Sensor readings, system state
- **Outputs**: Control commands, status

#### `BMS_GetBatteryState()`
Returns current battery state information.
- **Return**: Battery_State_t structure
- **Latency**: < 100us

### Kalman Filter APIs

#### `EKF_Init()`
Initialize Extended Kalman Filter for SOC estimation.

#### `EKF_Predict()`
Prediction step of the Kalman filter.

#### `EKF_Update()`
Update step with measurement data.

## Safety Monitor APIs

### Core Functions

#### `SafetyMonitor_Init()`
Initialize safety monitoring system.
- **Safety Level**: ASIL-C
- **Redundancy**: Triple modular redundancy

#### `SafetyMonitor_CheckVoltage()`
Monitor battery voltage within safe operating limits.

#### `SafetyMonitor_CheckTemperature()`
Monitor temperature for thermal safety.

#### `SafetyMonitor_CheckCurrent()`
Monitor current for overcurrent protection.

## CAN Communication APIs

### Core Functions

#### `CanCommunication_Init()`
Initialize CAN communication system.
- **Bitrate**: 500 kbps
- **Protocol**: CAN 2.0B

#### `CanCommunication_SendMessage()`
Send CAN message with specified ID and data.

#### `CanCommunication_ReceiveMessage()`
Receive and process incoming CAN messages.

## UDS Diagnostic APIs

### Core Functions

#### `UDS_Init()`
Initialize UDS diagnostic services.
- **Protocol**: ISO 14229-1
- **Transport**: CAN-TP (ISO 15765)

#### `UDS_ProcessRequest()`
Process incoming diagnostic request.

#### `UDS_SendResponse()`
Send diagnostic response to tester.

### Diagnostic Services

- **0x10**: Diagnostic Session Control
- **0x11**: ECU Reset
- **0x22**: Read Data By Identifier
- **0x27**: Security Access
- **0x3E**: Tester Present

## Data Types and Structures

### Battery_State_t
```c
typedef struct {
    float voltage;          // Battery voltage [V]
    float current;          // Battery current [A]
    float temperature;      // Battery temperature [degrees C]
    float soc;              // State of charge [%]
    uint8_t health;         // Battery health status
} Battery_State_t;
```

### Safety_Status_t
```c
typedef struct {
    uint8_t voltage_fault;      // Voltage fault status
    uint8_t temp_fault;         // Temperature fault status
    uint8_t current_fault;      // Current fault status
    uint8_t system_fault;       // System fault status
} Safety_Status_t;
```

## Error Codes

### BMS Error Codes
- `BMS_OK`: Operation successful
- `BMS_ERROR_INIT`: Initialization failed
- `BMS_ERROR_PARAM`: Invalid parameter
- `BMS_ERROR_TIMEOUT`: Operation timeout

### Safety Error Codes
- `SAFETY_OK`: No faults detected
- `SAFETY_WARNING`: Warning condition
- `SAFETY_FAULT`: Fault condition detected
- `SAFETY_CRITICAL`: Critical fault requiring immediate action

