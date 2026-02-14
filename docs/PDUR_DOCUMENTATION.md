# PDU Router (PduR) Module

## Overview
The **PDU Router (PduR)** is a critical AUTOSAR Basic Software (BSW) module that routes Protocol Data Units (PDUs) between different communication interfaces and software components. It acts as the central hub for all communication routing within the ECU.

## Purpose
- **Route PDUs** between different layers (COM ↔ Communication Interfaces)
- **Gateway functionality** between different networks (CAN1 ↔ CAN2)
- **Multicast routing** (one PDU to multiple destinations)
- **Buffering** for Transport Protocol (TP) transmissions
- **Error handling** and routing diagnostics

## Architecture

```
┌─────────────────────────────────────────────────────────┐
│                   Upper Layers                          │
│   (COM, DCM, etc.)                                      │
└───────────────────┬─────────────────────────────────────┘
                    │
          ┌─────────▼──────────┐
          │                    │
          │    PDU ROUTER      │
          │                    │
          │  • Direct Routing  │
          │  • Gateway Routing │
          │  • Multicast       │
          │  • TP Buffering    │
          │                    │
          └─────────┬──────────┘
                    │
    ┌───────────────┼───────────────┐
    │               │               │
┌───▼────┐     ┌───▼────┐     ┌───▼────┐
│  CAN   │     │  LIN   │     │ FlexRay│
│  IF    │     │   IF   │     │   IF   │
└────────┘     └────────┘     └────────┘
```

## Key Features

### 1. **Direct Routing**
Routes PDUs directly from source to destination without modification:
```c
Source (BMS) → PduR → CAN Interface → CAN Bus
```

### 2. **Gateway Routing**
Forwards PDUs between different networks:
```c
CAN1 (Powertrain) → PduR Gateway → CAN2 (Display)
```

**Gateway Operations:**
- **Direct Forward**: Pass through without modification
- **ID Translation**: Change PDU ID for different network
- **Data Transformation**: Convert endianness, scale values
- **Filtering**: Conditionally forward based on criteria

### 3. **Multicast Routing**
Sends one PDU to multiple destinations:
```c
Crash Event → PduR → [Display, Recorder, Airbag ECU]
```

### 4. **Transport Protocol (TP) Buffering**
Handles large multi-frame transmissions:
```c
Diagnostic Request (>8 bytes) → Buffer → Segmented Transmission
```

## PDU Routing Table

### Battery Management System (BMS)
| Source PDU | PDU ID | Destination | Type | Priority |
|------------|--------|-------------|------|----------|
| BMS_STATUS | 0x100 | CAN1 | Direct | High |
| BMS_CELL_VOLTAGES | 0x101 | CAN1 | Direct | High |
| BMS_TEMPERATURES | 0x102 | CAN1 | Direct | High |
| BMS_SOC_SOH | 0x103 | CAN1 | Direct | High |
| BMS_POWER_LIMITS | 0x104 | CAN1 | Direct | High |

### Body Control Module (BCM)
| Source PDU | PDU ID | Destination | Type | Priority |
|------------|--------|-------------|------|----------|
| BCM_LIGHTING | 0x200 | CAN1 | Direct | Medium |
| BCM_DOORS | 0x201 | CAN1 | Direct | Medium |
| BCM_WIPERS | 0x202 | CAN1 | Direct | Medium |
| BCM_HVAC | 0x203 | CAN1 | Direct | Medium |

### Safety Systems
| Source PDU | PDU ID | Destination | Type | Priority |
|------------|--------|-------------|------|----------|
| SAFETY_ABS_STATUS | 0x300 | CAN1 | Direct | Highest |
| SAFETY_ESC_STATUS | 0x301 | CAN1 | Direct | Highest |
| SAFETY_AIRBAG_STATUS | 0x302 | CAN1 | Direct | Highest |
| SAFETY_CRASH_DATA | 0x303 | Multiple | Multicast | Highest |

### Diagnostic Services
| Source PDU | PDU ID | Destination | Type | Priority |
|------------|--------|-------------|------|----------|
| DIAG_REQUEST | 0x7DF | CAN1 | TP Buffered | Low |
| DIAG_RESPONSE | 0x7E8 | CAN1 | TP Buffered | Low |

## Gateway Configuration

### Gateway Paths
Routes PDUs between different CAN networks:

| Source Network | Source PDU | Dest Network | Dest PDU | Operation |
|----------------|------------|--------------|----------|-----------|
| CAN1 (Powertrain) | BMS_STATUS (0x100) | CAN2 (Display) | 0x400 | Direct Forward |
| CAN1 (Chassis) | ABS_STATUS (0x300) | CAN2 (Display) | 0x401 | Direct Forward |

**Use Cases:**
- Route powertrain data to instrument cluster
- Forward safety information to display
- Gateway between high-speed and low-speed CAN networks

## API Functions

### Initialization
```c
void PduR_Init(const PduR_ConfigType* ConfigPtr);
```
Initialize PDU Router with routing configuration.

### Transmission
```c
Std_ReturnType PduR_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr);
```
Request transmission of a PDU. PduR will route to appropriate destination(s).

### Reception Indication
```c
void PduR_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);
```
Called by lower layer when PDU is received. PduR handles gateway routing.

### Transmission Confirmation
```c
void PduR_TxConfirmation(PduIdType TxPduId);
```
Called by lower layer when transmission is complete.

### Runtime Control
```c
Std_ReturnType PduR_EnableRoutingPath(uint16 PathId, boolean Enable);
Std_ReturnType PduR_EnableGateway(uint16 GatewayId, boolean Enable);
```
Enable/disable specific routing paths at runtime.

### Statistics
```c
Std_ReturnType PduR_GetStatistics(PduR_StatisticsType* Stats);
Std_ReturnType PduR_ResetStatistics(void);
```
Get routing performance metrics.

## Statistics Collected

- **Total PDUs Routed**: Overall routing count
- **Direct Routing Count**: Simple source-to-destination routing
- **Gateway Routing Count**: Inter-network routing operations
- **Multicast Count**: One-to-many transmissions
- **Routing Errors**: Failed routing operations
- **Buffer Overflows**: TP buffer allocation failures
- **Invalid PDU IDs**: Requests for unknown PDU IDs
- **Transmission Failures**: Lower layer transmission failures

## Usage Example

```c
/* Initialize PDU Router */
PduR_Init(&PduR_Config);

/* Prepare BMS status PDU */
uint8 bmsData[8] = {0x64, 0x64, 0x00, 0x19, 0x00, 0x00, 0x00, 0x00};
PduInfoType pduInfo = {
    .SduDataPtr = bmsData,
    .SduLength = 8
};

/* Transmit - PduR will route to CAN interface */
if(PduR_Transmit(PDUR_PDU_BMS_STATUS, &pduInfo) == E_OK)
{
    printf("PDU routed successfully\n");
}

/* Check statistics */
PduR_StatisticsType stats;
PduR_GetStatistics(&stats);
printf("Total PDUs routed: %u\n", stats.TotalPdusRouted);
```

## Integration with Project

### BMS Communication
```c
/* Battery Management System sends status */
BMS_MainFunction() 
{
    PduR_Transmit(PDUR_PDU_BMS_STATUS, &bmsStatus);
    PduR_Transmit(PDUR_PDU_BMS_POWER_LIMITS, &powerLimits);
}
```

### BCM Communication
```c
/* Body Control Module sends lighting status */
BCM_MainFunction()
{
    PduR_Transmit(PDUR_PDU_BCM_LIGHTING, &lightingStatus);
    PduR_Transmit(PDUR_PDU_BCM_DOORS, &doorStatus);
}
```

### Safety System Communication
```c
/* Safety module sends crash event (multicast) */
Safety_CrashDetected()
{
    PduR_Transmit(PDUR_PDU_SAFETY_CRASH_DATA, &crashData);
    /* PduR multicasts to display, recorder, and airbag ECU */
}
```

### Diagnostic Communication
```c
/* UDS diagnostic request (buffered TP) */
UDS_ProcessRequest()
{
    PduR_Transmit(PDUR_PDU_DIAG_REQUEST, &diagRequest);
    /* PduR allocates buffer for multi-frame transmission */
}
```

## Configuration

### Routing Path Configuration
```c
static const PduR_RoutingPathConfigType PduR_RoutingPathTable[] = {
    {PDUR_PDU_BMS_STATUS, 0x100, PDUR_DIRECT, TRUE, 0},
    // ... more paths
};
```

### Gateway Configuration
```c
static const PduR_GatewayPathConfigType PduR_GatewayPathTable[] = {
    {PDUR_PDU_BMS_STATUS, PDUR_GATEWAY_BMS_TO_DISPLAY, 
     PDUR_GATEWAY_DIRECT_FORWARD, FALSE, 1, 2, 0xFFFFFFFF},
    // ... more gateways
};
```

### Buffer Configuration
```c
static uint8 PduR_TxBuffer0[64];
static PduR_TxBufferConfigType PduR_TxBufferTable[] = {
    {PDUR_PDU_DIAG_REQUEST, PduR_TxBuffer0, 64, PDUR_BUFFER_FREE, FALSE},
    // ... more buffers
};
```

## Performance Characteristics

| Metric | Value |
|--------|-------|
| Direct Routing Latency | < 100 µs |
| Gateway Routing Latency | < 500 µs |
| Buffer Allocation Time | < 50 µs |
| Max Routing Paths | 64 |
| Max Gateway Paths | 16 |
| Max Multicast Destinations | 8 |

## Error Handling

### DET Errors
- `PDUR_E_UNINIT`: Module not initialized
- `PDUR_E_PARAM_POINTER`: NULL pointer parameter
- `PDUR_E_PDU_ID_INVALID`: Unknown PDU ID
- `PDUR_E_CONFIG_PTR_INVALID`: Invalid configuration pointer

### Runtime Errors
- **Routing Error**: No valid path found for PDU ID
- **Buffer Overflow**: No free buffer for TP transmission
- **Transmission Failure**: Lower layer rejected transmission

## AUTOSAR Compliance

✅ **AUTOSAR 4.2.1** specification  
✅ Standard PDU routing mechanisms  
✅ Gateway functionality per specification  
✅ Transport Protocol support  
✅ DET error reporting  
✅ Standard data types (ComStack_Types.h)

## Testing

Run the example to see PDU Router in action:
```bash
gcc -std=c99 -Wall -Isrc -Isrc/autosar -Isrc/autosar/bsw \
    examples/pdur_example.c src/autosar/bsw/PduR.c src/stubs.c \
    -o pdur_example
./pdur_example
```

## Documentation Files

- **PduR.h**: API specification and configuration structures
- **PduR.c**: Core routing implementation
- **pdur_example.c**: Usage demonstration
- **PDUR_DOCUMENTATION.md**: This file

---

**Version**: 1.0.0  
**Date**: January 20, 2026  
**Standard**: AUTOSAR 4.2.1 Classic Platform  
**Module**: PDU Router (PduR)
