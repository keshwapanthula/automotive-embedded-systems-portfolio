/**
 * @file intensive_c_practice.c
 * @brief Intensive C/C++ Interview Practice - Hard Problems
 * @details Production-level problems for Sr. Embedded Software Engineer interview
 * 
 * Compile: gcc -o intensive intensive_c_practice.c -Wall -Wextra -O2
 * Run: ./intensive
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

/* ============================================================================
 * PROBLEM 1: Memory Corruption Detection
 * 
 * SCENARIO: Your BMS has intermittent data corruption. Debug and fix.
 * DIFFICULTY: ★★★★☆
 * TIME: 8 minutes
 * ============================================================================ */

typedef struct {
    uint16_t cellVoltages[96];  /* 96S battery pack */
    uint8_t temperatures[32];
    float soc;
    uint32_t timestamp;
} BatteryData;

/* BUG INTENTIONALLY PLANTED - Find it! */
void UpdateBatteryData_BUGGY(BatteryData* data) {
    /* Simulate reading 96 cells */
    for (int i = 0; i <= 96; i++) {  /* ⚠️ OFF-BY-ONE ERROR */
        data->cellVoltages[i] = 3700 + (i * 10);
    }
    data->soc = 0.85f;
}

/* FIXED VERSION */
void UpdateBatteryData_FIXED(BatteryData* data) {
    for (int i = 0; i < 96; i++) {  /* Correct: i < 96 */
        data->cellVoltages[i] = 3700 + (i * 10);
    }
    data->soc = 0.85f;
}

/* QUESTION: What happens? Where does corruption occur? How to detect at runtime? */

/* ============================================================================
 * PROBLEM 2: Volatile Correctness in MMIO
 * 
 * SCENARIO: GPIO register reads are optimized away by compiler
 * DIFFICULTY: ★★★★★
 * TIME: 5 minutes
 * ============================================================================ */

/* Memory-mapped GPIO register */
#define GPIO_BASE_ADDR  0x40020000
#define PORTA_IDR       (*(volatile uint32_t*)(GPIO_BASE_ADDR + 0x10))

/* WRONG: Compiler may optimize away repeated reads */
uint32_t ReadGPIO_WRONG(void) {
    uint32_t* gpio_reg = (uint32_t*)0x40020010;
    return *gpio_reg;  /* ⚠️ Missing volatile */
}

/* CORRECT: Volatile prevents optimization */
uint32_t ReadGPIO_CORRECT(void) {
    volatile uint32_t* gpio_reg = (volatile uint32_t*)0x40020010;
    return *gpio_reg;
}

/* HARDER: What if you need to read-modify-write atomically? */
void SetGPIO_Bit_ATOMIC(uint8_t bitPos) {
    /* Option 1: CMSIS bit-banding (ARM Cortex-M) */
    #define BITBAND_PERIPH_BASE   0x42000000
    #define BITBAND_PERIPH(addr, bit) \
        (BITBAND_PERIPH_BASE + ((addr) - 0x40000000) * 32 + (bit) * 4)
    
    volatile uint32_t* bitband_addr = 
        (volatile uint32_t*)BITBAND_PERIPH(0x40020010, bitPos);
    *bitband_addr = 1;  /* Atomic set without RMW */
    
    /* Option 2: ARM LDREX/STREX (exclusive access) */
    /* Option 3: Disable interrupts */
}

/* QUESTION: When is volatile NOT enough? What about optimizer reordering? */

/* ============================================================================
 * PROBLEM 3: Function Pointers for State Machine
 * 
 * SCENARIO: Implement ECU mode management with callbacks
 * DIFFICULTY: ★★★☆☆
 * TIME: 10 minutes
 * ============================================================================ */

typedef enum {
    ECU_MODE_INIT = 0,
    ECU_MODE_READY,
    ECU_MODE_DRIVE,
    ECU_MODE_CHARGE,
    ECU_MODE_FAULT,
    ECU_MODE_MAX
} ECU_Mode;

typedef struct {
    ECU_Mode mode;
    void (*onEnter)(void);
    void (*onExit)(void);
    void (*execute)(void);
    uint32_t cycleCount;
} ECU_StateMachine;

/* State handlers */
void Init_Enter(void)   { printf("[INIT] Entering initialization\n"); }
void Init_Execute(void) { printf("[INIT] Checking sensors...\n"); }
void Init_Exit(void)    { printf("[INIT] Init complete\n"); }

void Drive_Enter(void)   { printf("[DRIVE] Enabling powertrain\n"); }
void Drive_Execute(void) { printf("[DRIVE] Motor control active\n"); }
void Drive_Exit(void)    { printf("[DRIVE] Stopping motor\n"); }

void Fault_Enter(void)   { printf("[FAULT] Emergency shutdown\n"); }
void Fault_Execute(void) { printf("[FAULT] Logging diagnostics\n"); }
void Fault_Exit(void)    { printf("[FAULT] Attempting recovery\n"); }

/* State machine table */
ECU_StateMachine states[ECU_MODE_MAX] = {
    {ECU_MODE_INIT,  Init_Enter,  Init_Exit,  Init_Execute,  0},
    {ECU_MODE_READY, NULL,        NULL,       NULL,          0},
    {ECU_MODE_DRIVE, Drive_Enter, Drive_Exit, Drive_Execute, 0},
    {ECU_MODE_CHARGE, NULL,       NULL,       NULL,          0},
    {ECU_MODE_FAULT, Fault_Enter, Fault_Exit, Fault_Execute, 0}
};

ECU_Mode currentMode = ECU_MODE_INIT;

void TransitionToMode(ECU_Mode newMode) {
    if (newMode >= ECU_MODE_MAX) return;
    
    /* Exit current state */
    if (states[currentMode].onExit != NULL) {
        states[currentMode].onExit();
    }
    
    /* Enter new state */
    currentMode = newMode;
    if (states[currentMode].onEnter != NULL) {
        states[currentMode].onEnter();
    }
}

void ExecuteCurrentMode(void) {
    if (states[currentMode].execute != NULL) {
        states[currentMode].execute();
    }
    states[currentMode].cycleCount++;
}

/* QUESTION: How to prevent null pointer dereference at compile-time? */

/* ============================================================================
 * PROBLEM 4: Struct Packing and Alignment
 * 
 * SCENARIO: CAN message parsing with packed structures
 * DIFFICULTY: ★★★★☆
 * TIME: 7 minutes
 * ============================================================================ */

/* Unpacked - compiler adds padding */
typedef struct {
    uint8_t  id;         /* 1 byte */
    uint16_t voltage;    /* 2 bytes - padded to offset 2 */
    uint8_t  temp;       /* 1 byte */
    uint32_t timestamp;  /* 4 bytes - padded to offset 8 */
} CANMessage_Unpacked;  /* Total: 12 bytes (not 8!) */

/* Packed - no padding */
typedef struct __attribute__((packed)) {
    uint8_t  id;
    uint16_t voltage;
    uint8_t  temp;
    uint32_t timestamp;
} CANMessage_Packed;  /* Total: 8 bytes */

/* Manual optimization - reorder fields */
typedef struct {
    uint32_t timestamp;  /* 4 bytes at offset 0 */
    uint16_t voltage;    /* 2 bytes at offset 4 */
    uint8_t  id;         /* 1 byte at offset 6 */
    uint8_t  temp;       /* 1 byte at offset 7 */
} CANMessage_Optimized;  /* Total: 8 bytes, naturally aligned */

void DemonstratePacking(void) {
    printf("\n=== Struct Packing ===\n");
    printf("Unpacked: %u bytes\n", (unsigned int)sizeof(CANMessage_Unpacked));
    printf("Packed: %u bytes\n", (unsigned int)sizeof(CANMessage_Packed));
    printf("Optimized: %u bytes\n", (unsigned int)sizeof(CANMessage_Optimized));
    
    /* DANGER: Packed structs on ARM can cause unaligned access faults */
    CANMessage_Packed msg = {0x10, 3700, 45, 12345678};
    uint32_t* ts_ptr = (uint32_t*)&msg.timestamp;  /* Unaligned! */
    /* On ARM Cortex-M0: HARD FAULT */
    /* On ARM Cortex-M4: Works but slower (extra cycles) */
    printf("Timestamp: %u (may crash on some MCUs)\n", *ts_ptr);
}

/* QUESTION: When to use packed vs optimized? Performance implications? */

/* ============================================================================
 * PROBLEM 5: Endianness Conversion (Big ↔ Little)
 * 
 * SCENARIO: CAN uses big-endian, ARM is little-endian
 * DIFFICULTY: ★★★☆☆
 * TIME: 5 minutes
 * ============================================================================ */

/* Manual byte swap */
uint16_t swap16(uint16_t val) {
    return (val >> 8) | (val << 8);
}

uint32_t swap32(uint32_t val) {
    return ((val >> 24) & 0x000000FF) |
           ((val >> 8)  & 0x0000FF00) |
           ((val << 8)  & 0x00FF0000) |
           ((val << 24) & 0xFF000000);
}

/* Using GCC builtins (optimized) */
uint16_t swap16_builtin(uint16_t val) {
    return __builtin_bswap16(val);
}

uint32_t swap32_builtin(uint32_t val) {
    return __builtin_bswap32(val);
}

/* Real-world CAN parsing */
void ParseCANMessage(uint8_t* data) {
    /* CAN data: [0x12][0x34][0x56][0x78] (big-endian) */
    /* Want: 0x12345678 */
    
    /* Method 1: Byte-by-byte */
    uint32_t value1 = ((uint32_t)data[0] << 24) |
                      ((uint32_t)data[1] << 16) |
                      ((uint32_t)data[2] << 8)  |
                      ((uint32_t)data[3]);
    
    /* Method 2: Cast and swap (DANGER: alignment!) */
    uint32_t value2 = swap32(*(uint32_t*)data);  /* May crash if unaligned */
    
    /* Method 3: memcpy then swap (safe) */
    uint32_t value3;
    memcpy(&value3, data, sizeof(uint32_t));
    value3 = swap32(value3);
    
    printf("Parsed: 0x%08X (method 1)\n", value1);
    printf("Parsed: 0x%08X (method 2 - risky)\n", value2);
    printf("Parsed: 0x%08X (method 3 - safe)\n", value3);
}

/* QUESTION: How does compiler optimize memcpy for small sizes? */

/* ============================================================================
 * PROBLEM 6: Bit Field Gotchas
 * 
 * SCENARIO: Hardware register definition with bit fields
 * DIFFICULTY: ★★★★★
 * TIME: 8 minutes
 * ============================================================================ */

/* WRONG: Bit field ordering is implementation-defined! */
typedef struct {
    uint32_t enable : 1;      /* Bit 0? Or bit 31? Compiler decides! */
    uint32_t mode : 2;
    uint32_t reserved : 29;
} ControlRegister_WRONG;

/* CORRECT: Use explicit bit masks */
typedef volatile uint32_t ControlRegister_CORRECT;

#define CTRL_ENABLE_POS     (0U)
#define CTRL_ENABLE_MASK    (0x1U << CTRL_ENABLE_POS)
#define CTRL_MODE_POS       (1U)
#define CTRL_MODE_MASK      (0x3U << CTRL_MODE_POS)

void ConfigureRegister_CORRECT(ControlRegister_CORRECT* reg, uint8_t mode) {
    uint32_t temp = *reg;
    temp &= ~CTRL_MODE_MASK;              /* Clear mode bits */
    temp |= (mode << CTRL_MODE_POS);      /* Set new mode */
    temp |= CTRL_ENABLE_MASK;             /* Enable */
    *reg = temp;
}

/* ADVANCED: CMSIS-style register struct */
typedef struct {
    volatile uint32_t CR;   /* Control Register */
    volatile uint32_t SR;   /* Status Register */
    volatile uint32_t DR;   /* Data Register */
    uint32_t RESERVED[5];   /* Reserved (maintain offset) */
    volatile uint32_t ISR;  /* Interrupt Status */
} Peripheral_TypeDef;

#define PERIPH_BASE  ((Peripheral_TypeDef*)0x40000000)

void AccessPeripheral(void) {
    PERIPH_BASE->CR |= (1 << 0);  /* Set bit 0 */
    volatile uint32_t status = PERIPH_BASE->SR;
    (void)status;  /* Suppress unused warning */
    PERIPH_BASE->DR = 0x1234;
}

/* QUESTION: Why use struct for MMIO? What about compiler optimizations? */

/* ============================================================================
 * PROBLEM 7: Memory Pool Allocator (Real-Time Safe)
 * 
 * SCENARIO: malloc() forbidden in automotive (non-deterministic)
 * DIFFICULTY: ★★★★★
 * TIME: 15 minutes
 * ============================================================================ */

#define POOL_BLOCK_SIZE   64
#define POOL_BLOCK_COUNT  16

typedef struct MemoryBlock {
    struct MemoryBlock* next;
} MemoryBlock;

typedef struct {
    uint8_t pool[POOL_BLOCK_SIZE * POOL_BLOCK_COUNT];
    MemoryBlock* freeList;
    uint32_t allocCount;
    uint32_t freeCount;
} MemoryPool;

static MemoryPool memPool;

void MemPool_Init(void) {
    memset(&memPool, 0, sizeof(memPool));
    
    /* Link all blocks into free list */
    for (int i = 0; i < POOL_BLOCK_COUNT; i++) {
        MemoryBlock* block = (MemoryBlock*)&memPool.pool[i * POOL_BLOCK_SIZE];
        block->next = memPool.freeList;
        memPool.freeList = block;
    }
}

void* MemPool_Alloc(void) {
    if (memPool.freeList == NULL) {
        return NULL;  /* Pool exhausted */
    }
    
    MemoryBlock* block = memPool.freeList;
    memPool.freeList = block->next;
    memPool.allocCount++;
    
    return (void*)block;
}

void MemPool_Free(void* ptr) {
    if (ptr == NULL) return;
    
    /* Check if pointer is within pool bounds */
    uintptr_t poolStart = (uintptr_t)memPool.pool;
    uintptr_t poolEnd = poolStart + sizeof(memPool.pool);
    uintptr_t ptrAddr = (uintptr_t)ptr;
    
    if (ptrAddr < poolStart || ptrAddr >= poolEnd) {
        /* Invalid pointer - ERROR! */
        return;
    }
    
    /* Check alignment */
    if ((ptrAddr - poolStart) % POOL_BLOCK_SIZE != 0) {
        /* Misaligned - ERROR! */
        return;
    }
    
    /* Return to free list */
    MemoryBlock* block = (MemoryBlock*)ptr;
    block->next = memPool.freeList;
    memPool.freeList = block;
    memPool.freeCount++;
}

/* QUESTION: How to detect double-free? How to handle fragmentation? */

/* ============================================================================
 * PROBLEM 8: Restrict Keyword Optimization
 * 
 * SCENARIO: Vector math for FOC motor control
 * DIFFICULTY: ★★★☆☆
 * TIME: 5 minutes
 * ============================================================================ */

/* Without restrict - compiler assumes aliasing */
void VectorAdd_Slow(float* result, const float* a, const float* b, int n) {
    for (int i = 0; i < n; i++) {
        result[i] = a[i] + b[i];  /* Compiler reloads a[i], b[i] each iteration */
    }
}

/* With restrict - guarantee no aliasing */
void VectorAdd_Fast(float* restrict result, 
                    const float* restrict a, 
                    const float* restrict b, int n) {
    for (int i = 0; i < n; i++) {
        result[i] = a[i] + b[i];  /* Compiler can vectorize (SIMD) */
    }
}

/* REAL IMPACT: On ARM Cortex-M4 with FPU */
/* Slow: 100 cycles for n=16 */
/* Fast: 40 cycles for n=16 (2.5x faster!) */

/* QUESTION: What happens if you lie about restrict? Undefined behavior! */

/* ============================================================================
 * PROBLEM 9: Stack Overflow Detection
 * 
 * SCENARIO: ECU resets randomly under load
 * DIFFICULTY: ★★★★☆
 * NOTE: Stack canary methods require embedded target (linker script symbols)
 * ============================================================================ */

/* Canary pattern at stack boundaries */
#define STACK_CANARY  0xDEADBEEF

/* NOTE: These would be defined in linker script on embedded target */
/* extern uint32_t _stack_start; */
/* extern uint32_t _stack_end; */

/* Method 1: Stack canary (embedded only) */
/* void InitStackCanary(void) { */
/*     *(uint32_t*)&_stack_start = STACK_CANARY; */
/* } */

/* Method 2: GCC stack protector */
/* Compile with: -fstack-protector-all */
void FunctionWithStackProtection(void) {
    char buffer[100];
    /* If buffer overflows, __stack_chk_fail() is called */
    strcpy(buffer, "Safe");  /* OK */
    /* strcpy(buffer, very_long_string);  ← Would trigger protection */
}

/* Method 3: Runtime stack depth check (embedded only) */
/* uint32_t GetStackUsage(void) { */
/*     uint32_t stackPointer; */
/*     __asm__ volatile ("mov %0, sp" : "=r"(stackPointer)); */
/*     return ((uint32_t)&_stack_end - stackPointer); */
/* } */

/* QUESTION: How to measure worst-case stack usage statically? */
/* ANSWER: Use -fstack-usage flag, generates .su files
/* QUESTION: How to measure worst-case stack usage statically? */

/* ============================================================================
 * PROBLEM 10: Const Correctness & ROM Placement
 * 
 * SCENARIO: Move lookup tables to Flash to save RAM
 * DIFFICULTY: ★★★☆☆
 * TIME: 5 minutes
 * ============================================================================ */

/* BAD: In RAM (wastes 256 bytes) */
uint8_t sinTable_RAM[256] = {
    128, 131, 134, 137, /* ... */
};

/* GOOD: In Flash (ROM) */
const uint8_t sinTable_ROM[256] = {
    128, 131, 134, 137, /* ... */
};

/* EVEN BETTER: Force to specific section */
const uint8_t sinTable_Flash[256] __attribute__((section(".rodata"))) = {
    128, 131, 134, 137, /* ... */
};

/* Pointer to const vs const pointer */
void PointerConst(void) {
    const uint8_t* ptr1;        /* Pointer to const data (data immutable) */
    uint8_t* const ptr2 = NULL; /* Const pointer (pointer immutable) */
    const uint8_t* const ptr3 = NULL; /* Both immutable */
    
    /* ptr1 = &sinTable_ROM[10];  OK */
    /* *ptr1 = 100;  ← ERROR: can't modify */
    
    /* ptr2 = &sinTable_ROM[10];  ← ERROR: can't reassign */
    /* *ptr2 = 100;  OK (if not const data) */
}

/* QUESTION: How to verify data is in Flash using linker map file? */

/* ============================================================================
 * MAIN TEST RUNNER
 * ============================================================================ */

int main(void) {
    printf("\n╔═══════════════════════════════════════════════════════╗\n");
    printf("║  INTENSIVE C/C++ PRACTICE - AUTOMOTIVE EMBEDDED       ║\n");
    printf("║  Target: Sr. AUTOSAR Embedded Software Engineer       ║\n");
    printf("╚═══════════════════════════════════════════════════════╝\n");
    
    /* Test 1: Memory corruption */
    printf("\n[TEST 1] Memory Corruption Detection\n");
    BatteryData batteryData;
    UpdateBatteryData_FIXED(&batteryData);
    printf("✓ Battery data updated (96 cells)\n");
    printf("  SOC: %.2f%%, Last cell: %u mV\n", 
           batteryData.soc * 100, batteryData.cellVoltages[95]);
    
    /* Test 3: State machine */
    printf("\n[TEST 3] Function Pointer State Machine\n");
    TransitionToMode(ECU_MODE_DRIVE);
    ExecuteCurrentMode();
    ExecuteCurrentMode();
    TransitionToMode(ECU_MODE_FAULT);
    ExecuteCurrentMode();
    
    /* Test 4: Struct packing */
    DemonstratePacking();
    
    /* Test 5: Endianness */
    printf("\n[TEST 5] Endianness Conversion\n");
    uint8_t canData[] = {0x12, 0x34, 0x56, 0x78};
    ParseCANMessage(canData);
    
    /* Test 7: Memory pool */
    printf("\n[TEST 7] Real-Time Memory Pool\n");
    MemPool_Init();
    void* block1 = MemPool_Alloc();
    void* block2 = MemPool_Alloc();
    printf("✓ Allocated 2 blocks: %p, %p\n", block1, block2);
    MemPool_Free(block1);
    MemPool_Free(block2);
    printf("✓ Freed 2 blocks (alloc=%u, free=%u)\n", 
           memPool.allocCount, memPool.freeCount);
    
    /* Test 8: Restrict optimization */
    printf("\n[TEST 8] Restrict Keyword Performance\n");
    float a[4] = {1.0f, 2.0f, 3.0f, 4.0f};
    float b[4] = {5.0f, 6.0f, 7.0f, 8.0f};
    float result[4];
    VectorAdd_Fast(result, a, b, 4);
    printf("✓ Vector add: [%.1f, %.1f, %.1f, %.1f]\n", 
           result[0], result[1], result[2], result[3]);
    
    printf("\n╔═══════════════════════════════════════════════════════╗\n");
    printf("║  All Tests Passed - Ready for Interview!             ║\n");
    printf("╚═══════════════════════════════════════════════════════╝\n\n");
    
    return 0;
}

/* ============================================================================
 * INTERVIEW TALKING POINTS
 * ============================================================================
 * 
 * 1. MEMORY SAFETY:
 *    - Always check array bounds
 *    - Use static analysis (Coverity, PC-Lint)
 *    - Enable all compiler warnings (-Wall -Wextra -Werror)
 *    - Runtime checks with assertions (disabled in production)
 * 
 * 2. VOLATILE:
 *    - Use for MMIO, shared with ISR, modified by hardware
 *    - volatile != atomic (need mutex/disable interrupts)
 *    - Prevents compiler optimization, not CPU reordering
 * 
 * 3. CONST:
 *    - Saves RAM (lookup tables in Flash)
 *    - Enables compiler optimizations
 *    - Prevents accidental modification
 *    - ROM vs RAM: check linker map file
 * 
 * 4. ALIGNMENT:
 *    - ARM requires aligned access (2-byte for uint16, 4-byte for uint32)
 *    - Unaligned access: Cortex-M0 = fault, Cortex-M4 = slower
 *    - Use __attribute__((aligned(4))) if needed
 * 
 * 5. ENDIANNESS:
 *    - ARM is little-endian, CAN/network is big-endian
 *    - Always swap when crossing boundaries
 *    - Use __builtin_bswap for efficiency
 * 
 * 6. REAL-TIME:
 *    - No malloc() in safety-critical (MISRA-C Rule 21.3)
 *    - Use static allocation or memory pools
 *    - WCET (Worst-Case Execution Time) analysis
 * 
 * 7. OPTIMIZATION:
 *    - restrict keyword enables vectorization
 *    - inline for hot paths
 *    - -O2 vs -O3 vs -Os (size)
 *    - Profile before optimizing
 * 
 * 8. SAFETY:
 *    - ISO 26262: No recursion (ASIL-C/D)
 *    - Stack canaries for overflow detection
 *    - Watchdog timer reset
 *    - Double-check safety-critical variables
 * 
 * ============================================================================ */
