# C/C++ Automotive Embedded Interview Practice
## Comprehensive Problems for Senior AUTOSAR Engineer Position

---

## **PART 1: C Programming Fundamentals (30 mins)**

### Problem 1.1: Bit Manipulation for CAN ID Filtering
```c
/**
 * Extract and validate CAN identifier fields
 * CAN Extended Frame Format (29-bit):
 * [28:18] - Priority (11 bits)
 * [17:10] - Source Address (8 bits)
 * [9:2]   - PDU Format (8 bits)
 * [1:0]   - Reserved (2 bits)
 */

// TODO: Implement these functions
uint16_t extract_priority(uint32_t can_id);
uint8_t extract_source_addr(uint32_t can_id);
uint8_t extract_pdu_format(uint32_t can_id);
boolean is_valid_j1939_id(uint32_t can_id);
uint32_t construct_can_id(uint16_t priority, uint8_t src_addr, uint8_t pdu);
```

**Expected Output:**
- Efficient bit operations (shifts, masks)
- No division or modulo operators
- MISRA-C compliant
- Time complexity: O(1)

---

### Problem 1.2: Memory-Efficient Ring Buffer for CAN Messages
```c
/**
 * Implement a lock-free ring buffer for CAN message storage
 * Requirements:
 * - Fixed size (power of 2 for optimization)
 * - Thread-safe for single producer, single consumer
 * - No dynamic memory allocation
 * - Handle overflow detection
 */

#define RINGBUF_SIZE 256  // Must be power of 2

typedef struct {
    uint32_t id;
    uint8_t data[8];
    uint8_t dlc;
    uint32_t timestamp;
} CanMessage;

typedef struct {
    CanMessage buffer[RINGBUF_SIZE];
    volatile uint32_t read_index;
    volatile uint32_t write_index;
} CanRingBuffer;

// TODO: Implement
void ringbuf_init(CanRingBuffer* rb);
boolean ringbuf_push(CanRingBuffer* rb, const CanMessage* msg);
boolean ringbuf_pop(CanRingBuffer* rb, CanMessage* msg);
uint32_t ringbuf_count(const CanRingBuffer* rb);
boolean ringbuf_is_full(const CanRingBuffer* rb);
```

---

### Problem 1.3: Endianness Conversion for Multi-Byte Signals
```c
/**
 * Convert between little-endian and big-endian for CAN signals
 * Must be efficient for embedded systems
 */

// TODO: Implement without using htonl/ntohl
uint16_t swap_uint16(uint16_t val);
uint32_t swap_uint32(uint32_t val);
uint64_t swap_uint64(uint64_t val);

// Pack/unpack multi-byte signal from CAN frame
void pack_signal_be(uint8_t* buffer, uint16_t offset_bits, uint16_t length_bits, uint64_t value);
uint64_t unpack_signal_be(const uint8_t* buffer, uint16_t offset_bits, uint16_t length_bits);
```

---

## **PART 2: Pointer Mastery (20 mins)**

### Problem 2.1: Function Pointer Table for UDS Service Handlers
```c
/**
 * Implement a dispatch table for UDS diagnostic services
 */

typedef uint8_t (*UDS_ServiceHandler)(const uint8_t* request, uint16_t req_len, 
                                       uint8_t* response, uint16_t* resp_len);

typedef struct {
    uint8_t service_id;
    UDS_ServiceHandler handler;
    uint8_t security_level_required;
    uint8_t session_types_allowed;  // Bitmask
} UDS_ServiceConfig;

// TODO: Implement
Std_ReturnType UDS_RegisterService(uint8_t sid, UDS_ServiceHandler handler, 
                                    uint8_t sec_level, uint8_t sessions);
Std_ReturnType UDS_DispatchService(const uint8_t* request, uint16_t req_len,
                                    uint8_t* response, uint16_t* resp_len);
```

---

### Problem 2.2: Double Pointer for Dynamic DTC Storage
```c
/**
 * Manage dynamic list of Diagnostic Trouble Codes
 */

typedef struct DTCNode {
    uint32_t dtc_code;
    uint8_t status;
    uint32_t occurrence_counter;
    uint32_t timestamp;
    struct DTCNode* next;
} DTCNode;

// TODO: Implement
Std_ReturnType DTC_Add(DTCNode** head, uint32_t dtc_code);
Std_ReturnType DTC_Remove(DTCNode** head, uint32_t dtc_code);
DTCNode* DTC_Find(DTCNode* head, uint32_t dtc_code);
void DTC_Clear_All(DTCNode** head);
uint16_t DTC_Count(const DTCNode* head);
```

---

## **PART 3: Memory Management (25 mins)**

### Problem 3.1: Stack vs Heap Usage Analysis
```c
/**
 * Identify memory issues in this code
 * Explain each problem and provide corrected version
 */

// PROBLEM CODE:
void process_can_message(uint32_t can_id, const uint8_t* data) {
    uint8_t decoded_signals[100];  // Line A
    
    for (int i = 0; i < 100; i++) {
        decoded_signals[i] = data[i % 8] * 2;  // Line B
    }
    
    uint8_t* temp = malloc(1024);  // Line C
    memcpy(temp, decoded_signals, 100);
    
    // Process temp...
    // Line D: What's missing?
}

// Questions:
// 1. What's wrong with Line A?
// 2. What's the bug in Line B?
// 3. Is Line C appropriate for automotive embedded?
// 4. What's missing at Line D?
// 5. Rewrite this function correctly
```

---

### Problem 3.2: Memory Pool Allocator
```c
/**
 * Implement a fixed-size memory pool for real-time systems
 * No malloc/free allowed during runtime
 */

#define POOL_BLOCK_SIZE 64
#define POOL_NUM_BLOCKS 32

typedef struct {
    uint8_t pool[POOL_BLOCK_SIZE * POOL_NUM_BLOCKS];
    uint32_t free_blocks;  // Bitmask
    uint16_t allocation_count;
} MemoryPool;

// TODO: Implement
void mempool_init(MemoryPool* pool);
void* mempool_alloc(MemoryPool* pool);
void mempool_free(MemoryPool* pool, void* ptr);
uint16_t mempool_available(const MemoryPool* pool);
```

---

## **PART 4: Real-Time Constraints (30 mins)**

### Problem 4.1: Task Scheduling Priority Inversion
```c
/**
 * Scenario: Three tasks with different priorities
 * Task_High (Priority 3): Reads motor speed every 10ms
 * Task_Medium (Priority 2): Processes diagnostics every 50ms  
 * Task_Low (Priority 1): Updates configuration (shared resource with Task_High)
 * 
 * Problem: Priority inversion detected
 * 
 * Questions:
 * 1. Explain how priority inversion occurs
 * 2. What is the consequence for real-time performance?
 * 3. Propose 3 solutions (priority inheritance, ceiling, etc.)
 * 4. Implement one solution using AUTOSAR OS primitives
 */

// TODO: Provide code example showing the problem and solution
```

---

### Problem 4.2: Worst-Case Execution Time (WCET) Optimization
```c
/**
 * Optimize this CRC calculation for worst-case timing
 * Requirement: Must complete within 100 microseconds on ARM Cortex-M4
 */

// ORIGINAL CODE:
uint16_t calculate_crc16(const uint8_t* data, uint16_t length) {
    uint16_t crc = 0xFFFF;
    
    for (uint16_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc = crc >> 1;
            }
        }
    }
    return crc;
}

// TODO:
// 1. Calculate theoretical WCET for 256-byte message
// 2. Optimize using lookup table
// 3. Compare WCET before/after
// 4. Show assembly inspection points
```

---

## **PART 5: AUTOSAR-Specific (45 mins)**

### Problem 5.1: Implement AUTOSAR RTE (Runtime Environment)
```c
/**
 * Create a simplified RTE for communication between SWCs
 */

// Software Component A (Sender)
typedef struct {
    uint16_t MotorSpeed;
    float32 MotorTorque;
    uint8_t MotorStatus;
} Rte_MotorData;

// Software Component B (Receiver)
// Access motor data through RTE

// TODO: Implement RTE infrastructure
Std_ReturnType Rte_Write_MotorSpeed(uint16_t speed);
Std_ReturnType Rte_Read_MotorSpeed(uint16_t* speed);
Std_ReturnType Rte_Write_Port_MotorData(const Rte_MotorData* data);
Std_ReturnType Rte_Read_Port_MotorData(Rte_MotorData* data);

// Implement inter-runnable variables
void Rte_IRV_Write_TorqueRequest(float32 torque);
float32 Rte_IRV_Read_TorqueRequest(void);
```

---

### Problem 5.2: NvM (Non-Volatile Memory) Block Management
```c
/**
 * Implement NvM block write with wear leveling
 */

#define NVM_BLOCK_SIZE 256
#define NVM_NUM_COPIES 3  // Redundancy for safety

typedef enum {
    NVM_BLOCK_IDLE,
    NVM_BLOCK_PENDING,
    NVM_BLOCK_WRITING,
    NVM_BLOCK_INVALID
} NvM_BlockState;

typedef struct {
    uint16_t block_id;
    uint8_t data[NVM_BLOCK_SIZE];
    uint16_t crc;
    uint32_t write_counter;
    NvM_BlockState state;
} NvM_BlockType;

// TODO: Implement
Std_ReturnType NvM_WriteBlock(uint16_t block_id, const uint8_t* data);
Std_ReturnType NvM_ReadBlock(uint16_t block_id, uint8_t* data);
void NvM_MainFunction(void);  // Cyclic processing
boolean NvM_ValidateBlock(const NvM_BlockType* block);
```

---

## **PART 6: Debug & Troubleshooting (20 mins)**

### Problem 6.1: Find the Bugs
```c
/**
 * This code has 8 bugs. Find and fix them all.
 */

typedef struct {
    uint32_t timestamp;
    uint16_t data;
} SignalBuffer;

SignalBuffer* create_buffer(uint16_t size) {
    SignalBuffer buffer[size];  // Bug 1
    
    for (int i = 0; i <= size; i++) {  // Bug 2
        buffer[i].timestamp = 0;
        buffer[i].data = 0xFFFF;
    }
    
    return buffer;  // Bug 3
}

void process_signals() {
    SignalBuffer* buf = create_buffer(100);
    
    uint32_t sum = 0;
    for (int i = 0; i < 100; i++) {
        sum += buf[i].data;  // Bug 4
    }
    
    uint16_t average = sum / 100;  // Bug 5
    
    printf("Average: %d\n", average);  // Bug 6
    
    // Bug 7: What's missing?
}

static volatile uint32_t shared_counter = 0;

void ISR_Handler() {
    shared_counter++;  // Bug 8
}
```

---

## **PART 7: System Design (30 mins)**

### Problem 7.1: Design Complete Diagnostic Protocol Stack
```
Design and implement the diagnostic protocol stack for a powertrain ECU:

Layers (bottom to up):
1. CAN Hardware (HAL)
2. CAN Driver (MCAL)
3. CAN Interface (CanIf)
4. CAN Transport Protocol (CanTp) - ISO 15765-2
5. Diagnostic Communication Manager (Dcm) - ISO 14229 (UDS)
6. Diagnostic Event Manager (Dem)

Requirements:
- Handle multi-frame transport (messages > 8 bytes)
- Implement 5 UDS services minimum
- Security access with seed/key
- DTC storage and retrieval
- Timeout handling at each layer

Deliverables:
1. Architecture diagram
2. Interface definitions (APIs)
3. Sequence diagram for "Read DTC" operation
4. Implementation of critical path (CanTp multi-frame TX)
```

---

## **PART 8: Code Review Exercise (15 mins)**

```c
/**
 * Review this battery SOC estimation code
 * Provide feedback on:
 * 1. Algorithm correctness
 * 2. Safety considerations (ISO 26262)
 * 3. Performance optimization
 * 4. Code quality and maintainability
 */

float32 estimate_soc(float32 voltage, float32 current, float32 temperature) {
    static float32 prev_soc = 100.0;
    static uint32_t prev_time = 0;
    
    uint32_t current_time = get_system_time_ms();
    float32 delta_time = (current_time - prev_time) / 3600000.0;  // hours
    
    // Coulomb counting
    float32 capacity_ah = 75.0;
    float32 delta_soc = (current * delta_time / capacity_ah) * 100.0;
    
    float32 new_soc = prev_soc - delta_soc;
    
    // Voltage-based correction
    if (voltage > 4.15) {
        new_soc = 100.0;
    } else if (voltage < 3.0) {
        new_soc = 0.0;
    }
    
    prev_soc = new_soc;
    prev_time = current_time;
    
    return new_soc;
}
```

---

## **SOLUTIONS GUIDE**

### Part 1.1 Solution:
```c
uint16_t extract_priority(uint32_t can_id) {
    return (uint16_t)((can_id >> 18U) & 0x07FFU);
}

uint8_t extract_source_addr(uint32_t can_id) {
    return (uint8_t)((can_id >> 10U) & 0xFFU);
}

uint8_t extract_pdu_format(uint32_t can_id) {
    return (uint8_t)((can_id >> 2U) & 0xFFU);
}

boolean is_valid_j1939_id(uint32_t can_id) {
    // Check if reserved bits are 0 and ID is within 29-bit range
    return ((can_id & 0x03U) == 0U) && ((can_id & 0xE0000000U) == 0U);
}

uint32_t construct_can_id(uint16_t priority, uint8_t src_addr, uint8_t pdu) {
    uint32_t id = 0U;
    id |= ((uint32_t)(priority & 0x07FFU) << 18U);
    id |= ((uint32_t)src_addr << 10U);
    id |= ((uint32_t)pdu << 2U);
    return id;
}
```

**Key Points for Interview:**
- Use unsigned types for bit operations
- Mask before shift to prevent sign extension
- Explicit casts for MISRA-C compliance
- Use `U` suffix for unsigned literals
- No magic numbers - all bit positions documented

---

## **Practice Schedule for 4 Days**

### **Day 1 (Friday):**
- Part 1: Bit Manipulation (2 hours)
- Part 2: Pointers (1.5 hours)
- Review AUTOSAR COM module code

### **Day 2 (Saturday):**
- Part 3: Memory Management (2 hours)
- Part 4: Real-Time (2 hours)
- Review CanTp and DCM code

### **Day 3 (Sunday):**
- Part 5: AUTOSAR Specific (3 hours)
- Part 7: System Design (2 hours)
- Review powertrain ECU code

### **Day 4 (Monday Morning):**
- Part 6: Debug (1 hour)
- Part 8: Code Review (1 hour)
- Mock interview practice (2 hours)

---

## **Expected Interview Format**

**Round 1: Technical Coding (1.5 hours)**
- 3-4 coding problems (similar to Parts 1-4)
- Live coding with screen share
- Explain your thought process
- Optimize after working solution

**Round 2: System Design + AUTOSAR (1.5 hours)**  
- Architecture discussion
- Detailed AUTOSAR stack knowledge
- Real-world problem solving
- Safety and diagnostics focus

**Tips:**
1. **Always state assumptions** (clock speed, memory constraints)
2. **Think out loud** - show problem-solving approach
3. **Start with working solution, then optimize**
4. **Ask clarifying questions**
5. **Know your workspace code thoroughly**
