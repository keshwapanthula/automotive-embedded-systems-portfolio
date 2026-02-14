# Advanced C/C++ Topics for Automotive Embedded Interview

## 1. Memory Management Deep Dive

### Stack vs Heap
```c
// STACK (automatic storage)
void function() {
    int localVar = 42;        // Allocated on function entry
    char buffer[256];         // 256 bytes on stack
}  // Automatically freed on return

// HEAP (dynamic storage)
void function() {
    int* ptr = malloc(sizeof(int));  // Runtime allocation
    free(ptr);                       // Manual deallocation
}

// AUTOMOTIVE RULE: Never use heap in safety-critical code!
// Why? Non-deterministic timing, fragmentation, memory leaks
```

**Interview Question:** *"Why no dynamic allocation in AUTOSAR?"*
- **Non-determinism:** malloc/free timing varies (10-1000 cycles)
- **Fragmentation:** Long-running systems degrade over time
- **Memory leaks:** Single leak can crash ECU after days
- **MISRA-C Rule 21.3:** Dynamic heap allocation forbidden
- **Solution:** Static allocation or fixed memory pools

### Memory Corruption Patterns

```c
// PATTERN 1: Buffer Overflow (most common)
void vulnerable() {
    char buffer[8];
    strcpy(buffer, "This is way too long");  // ⚠️ Overwrite stack
}

// FIX:
void safe() {
    char buffer[8];
    strncpy(buffer, "Safe", sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';  // Ensure null-termination
}

// PATTERN 2: Use After Free
void* ptr = malloc(100);
free(ptr);
*ptr = 42;  // ⚠️ Undefined behavior

// PATTERN 3: Double Free
free(ptr);
free(ptr);  // ⚠️ Heap corruption

// PATTERN 4: Uninitialized Memory
int* arr = malloc(10 * sizeof(int));
printf("%d\n", arr[5]);  // ⚠️ Garbage value
// FIX: Use calloc() or memset()

// PATTERN 5: Off-by-One
for (int i = 0; i <= 96; i++) {  // ⚠️ Should be i < 96
    array[i] = value;
}
```

**Detection Tools:**
- **Valgrind:** Memory leak detection, invalid access
- **AddressSanitizer:** Compile-time instrumentation (-fsanitize=address)
- **Coverity:** Static analysis
- **PC-Lint:** MISRA-C compliance checker

---

## 2. Volatile and Atomicity

### When to Use Volatile

```c
// USE CASE 1: Memory-Mapped I/O (MMIO)
volatile uint32_t* GPIO_ODR = (volatile uint32_t*)0x40020014;
*GPIO_ODR = 0x0001;  // Compiler can't optimize away

// USE CASE 2: Shared with ISR
volatile uint32_t tickCounter = 0;

void SysTick_Handler(void) {
    tickCounter++;  // Modified in ISR
}

void delay(uint32_t ms) {
    uint32_t start = tickCounter;  // Read volatile
    while ((tickCounter - start) < ms);
}

// USE CASE 3: Modified by Hardware
volatile uint32_t* DMA_STATUS = (volatile uint32_t*)0x40026004;
while (!(*DMA_STATUS & 0x01));  // Wait for DMA complete

// DON'T USE: Multi-threaded access (use mutex instead)
```

### Volatile Does NOT Mean Atomic

```c
// WRONG: This is NOT atomic!
volatile uint32_t sharedCounter = 0;

void ISR_Handler(void) {
    sharedCounter++;  // Read-Modify-Write (3 instructions)
}

void MainTask(void) {
    sharedCounter++;  // Race condition! ⚠️
}

// SOLUTION 1: Disable interrupts
void MainTask_Safe(void) {
    __disable_irq();
    sharedCounter++;
    __enable_irq();
}

// SOLUTION 2: Atomic operations (Cortex-M3+)
void ISR_Handler_Atomic(void) {
    __atomic_fetch_add(&sharedCounter, 1, __ATOMIC_SEQ_CST);
}

// SOLUTION 3: Read-only in main, write-only in ISR
volatile uint32_t tickCount = 0;  // ISR writes, main reads
```

**Interview Question:** *"Why volatile != thread-safe?"*
- Volatile prevents compiler optimization (no caching in registers)
- Does NOT prevent CPU instruction reordering
- Does NOT make read-modify-write atomic
- Need: mutex, atomic operations, or critical sections

---

## 3. Pointer Mastery

### Pointer Types

```c
// Basic pointer
int* ptr;                   // Pointer to int

// Pointer to const data
const int* ptr1;            // Can't modify *ptr1
int const* ptr2;            // Same as above

// Const pointer
int* const ptr3;            // Can't modify ptr3 (address)

// Const pointer to const data
const int* const ptr4;      // Can't modify ptr4 or *ptr4

// Function pointer
void (*funcPtr)(int, float);  // Points to function

// Array of function pointers
void (*stateHandlers[5])(void) = {Init, Ready, Drive, Charge, Fault};

// Pointer to array
int (*ptrToArray)[10];      // Points to array of 10 ints

// Array of pointers
int* arrayOfPtrs[10];       // 10 pointers to int
```

### Function Pointers for Callbacks

```c
// Callback pattern
typedef void (*EventCallback)(uint32_t eventId, void* data);

typedef struct {
    EventCallback onBatteryFault;
    EventCallback onMotorFault;
    EventCallback onCANError;
} FaultCallbacks;

FaultCallbacks callbacks = {
    .onBatteryFault = BatteryFaultHandler,
    .onMotorFault = MotorFaultHandler,
    .onCANError = CANErrorHandler
};

void TriggerFault(FaultType fault, uint32_t id, void* data) {
    switch(fault) {
        case FAULT_BATTERY:
            if (callbacks.onBatteryFault) {
                callbacks.onBatteryFault(id, data);
            }
            break;
        // ...
    }
}
```

### Pointer Arithmetic Pitfalls

```c
// Type matters!
uint8_t* ptr8 = (uint8_t*)0x20000000;
uint32_t* ptr32 = (uint32_t*)0x20000000;

ptr8++;   // Now 0x20000001 (+ 1 byte)
ptr32++;  // Now 0x20000004 (+ 4 bytes)

// Array indexing is pointer arithmetic
int arr[10];
arr[5] = *(arr + 5);  // Equivalent

// Danger: Pointer subtraction
int* p1 = &arr[8];
int* p2 = &arr[3];
ptrdiff_t diff = p1 - p2;  // Result: 5 (elements, not bytes!)
```

---

## 4. Struct Alignment and Packing

### Memory Alignment Rules

```c
// Example: 32-bit ARM Cortex-M4
struct {
    uint8_t  a;  // Offset 0 (1 byte)
    // 3 bytes padding
    uint32_t b;  // Offset 4 (4 bytes, must align to 4)
    uint16_t c;  // Offset 8 (2 bytes)
    // 2 bytes padding
} example1;  // Total: 12 bytes

// Why? ARM requires aligned access:
// - uint16_t must be at even address
// - uint32_t must be at address divisible by 4

// Unaligned access on Cortex-M0: HARD FAULT (crash)
// Unaligned access on Cortex-M4: Works but slower
```

### Optimization Strategies

```c
// BAD: 16 bytes due to padding
struct BadLayout {
    uint8_t  a;   // 1 byte
    uint32_t b;   // 4 bytes (3 bytes padding before)
    uint8_t  c;   // 1 byte
    uint32_t d;   // 4 bytes (3 bytes padding before)
};

// GOOD: 12 bytes by reordering
struct GoodLayout {
    uint32_t b;   // 4 bytes
    uint32_t d;   // 4 bytes
    uint8_t  a;   // 1 byte
    uint8_t  c;   // 1 byte
    // 2 bytes padding at end
};

// PACKED: 10 bytes but slower
struct __attribute__((packed)) PackedLayout {
    uint8_t  a;
    uint32_t b;  // Unaligned!
    uint8_t  c;
    uint32_t d;  // Unaligned!
};
```

**When to Pack:**
- ✅ Network protocols (exact byte layout required)
- ✅ File formats (binary compatibility)
- ✅ Hardware registers (exact addresses)
- ❌ General data structures (performance penalty)

### Verifying Alignment

```c
#include <stddef.h>

printf("Offset of a: %zu\n", offsetof(struct Example, a));
printf("Size: %zu\n", sizeof(struct Example));
printf("Alignment: %zu\n", _Alignof(struct Example));

// Force alignment
struct __attribute__((aligned(16))) CacheLine {
    uint8_t data[64];  // Aligned to 16-byte boundary
};
```

---

## 5. Bit Manipulation Mastery

### Essential Operations

```c
// Set bit N
value |= (1 << N);

// Clear bit N
value &= ~(1 << N);

// Toggle bit N
value ^= (1 << N);

// Test bit N
if (value & (1 << N)) { /* bit is set */ }

// Set multiple bits
value |= (0x7 << 3);  // Set bits 3, 4, 5

// Clear multiple bits
value &= ~(0x7 << 3);

// Modify field (clear then set)
value = (value & ~MASK) | (newValue << POS);

// Extract field
field = (value & MASK) >> POS;
```

### CAN ID Extraction (29-bit Extended)

```c
// CAN Extended ID: 29 bits
// Format: [Priority:3][Reserved:1][PGN:18][Source:8]

#define CAN_ID_PRI_POS      (26U)
#define CAN_ID_PRI_MASK     (0x7UL << CAN_ID_PRI_POS)
#define CAN_ID_PGN_POS      (8U)
#define CAN_ID_PGN_MASK     (0x3FFFFUL << CAN_ID_PGN_POS)
#define CAN_ID_SRC_POS      (0U)
#define CAN_ID_SRC_MASK     (0xFFUL << CAN_ID_SRC_POS)

uint8_t GetCANPriority(uint32_t canId) {
    return (canId & CAN_ID_PRI_MASK) >> CAN_ID_PRI_POS;
}

uint32_t GetCANPGN(uint32_t canId) {
    return (canId & CAN_ID_PGN_MASK) >> CAN_ID_PGN_POS;
}

uint8_t GetCANSource(uint32_t canId) {
    return (canId & CAN_ID_SRC_MASK) >> CAN_ID_SRC_POS;
}

uint32_t BuildCANID(uint8_t pri, uint32_t pgn, uint8_t src) {
    return ((uint32_t)pri << CAN_ID_PRI_POS) |
           (pgn << CAN_ID_PGN_POS) |
           (src << CAN_ID_SRC_POS);
}
```

### Hardware Register Access

```c
// GPIO Output Data Register (ODR)
typedef struct {
    volatile uint32_t MODER;    // Mode register
    volatile uint32_t OTYPER;   // Output type
    volatile uint32_t OSPEEDR;  // Speed
    volatile uint32_t PUPDR;    // Pull-up/down
    volatile uint32_t IDR;      // Input data
    volatile uint32_t ODR;      // Output data
    volatile uint32_t BSRR;     // Bit set/reset
    volatile uint32_t LCKR;     // Lock
} GPIO_TypeDef;

#define GPIOA  ((GPIO_TypeDef*)0x40020000)

// Set pin 5
GPIOA->BSRR = (1 << 5);  // Atomic set

// Clear pin 5
GPIOA->BSRR = (1 << (5 + 16));  // Atomic clear

// Read-modify-write (not atomic!)
GPIOA->ODR |= (1 << 5);
```

---

## 6. Real-Time Programming Constraints

### MISRA-C Rules for Safety-Critical

```c
// MISRA-C:2012 Essential Rules for ASIL-C/D

// Rule 21.3: Never use malloc/free
int* ptr = malloc(100);  // ⚠️ VIOLATION

// Rule 17.2: No recursion
int factorial(int n) {
    return n * factorial(n-1);  // ⚠️ VIOLATION
}

// Rule 10.1: No implicit integer conversions
uint8_t a = 200;
uint8_t b = 100;
uint16_t sum = a + b;  // ⚠️ VIOLATION (a+b done as int)
// FIX: uint16_t sum = (uint16_t)a + (uint16_t)b;

// Rule 11.3: No pointer casting
int* ptr = (int*)0x20000000;  // ⚠️ VIOLATION (unless MMIO)

// Rule 13.5: No side effects in right operand
if (x || (x = getValue())) { }  // ⚠️ VIOLATION

// Rule 14.4: Controlling expression must be Boolean
if (ptr) { }  // ⚠️ VIOLATION
// FIX: if (ptr != NULL) { }
```

### WCET (Worst-Case Execution Time) Analysis

```c
// BAD: Variable execution time
void ProcessData_Variable(uint8_t* data, uint16_t len) {
    for (uint16_t i = 0; i < len; i++) {  // ⚠️ Non-deterministic
        if (data[i] > 100) {
            // Complex processing
        }
    }
}

// GOOD: Fixed execution time
#define MAX_DATA_LEN  128
void ProcessData_Fixed(uint8_t data[MAX_DATA_LEN]) {
    for (uint16_t i = 0; i < MAX_DATA_LEN; i++) {  // Always 128 iterations
        bool condition = (data[i] > 100);
        // Branchless computation
        uint8_t result = condition ? ProcessHeavy(data[i]) : data[i];
        data[i] = result;
    }
}
```

### Stack Usage Analysis

```c
// GCC attribute to measure stack usage
void __attribute__((noinline)) DeepFunction(void) {
    char buffer[512];  // Large local array
    // ...
}

// Compile with: -fstack-usage
// Generates .su file with stack usage per function

// Runtime stack check
extern uint32_t _stack_end;
extern uint32_t _stack_start;

uint32_t GetStackUsage(void) {
    uint32_t sp;
    __asm__ volatile ("mov %0, sp" : "=r"(sp));
    return ((uint32_t)&_stack_end - sp);
}

#define STACK_SIZE  8192
#define STACK_MARGIN  1024

void CheckStack(void) {
    if (GetStackUsage() > (STACK_SIZE - STACK_MARGIN)) {
        // Stack overflow imminent!
        TriggerSafetyShutdown();
    }
}
```

---

## 7. Performance Optimization Techniques

### Restrict Keyword

```c
// Tells compiler that pointers don't alias
void MatrixMultiply(float* restrict C, 
                    const float* restrict A,
                    const float* restrict B, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            float sum = 0;
            for (int k = 0; k < n; k++) {
                sum += A[i*n + k] * B[k*n + j];
            }
            C[i*n + j] = sum;  // Compiler knows C doesn't alias A or B
        }
    }
}

// Result: Enables auto-vectorization (SIMD)
// Speed increase: 2-4x on ARM Cortex-M4 with FPU
```

### Inline Functions

```c
// Inline small, frequently-called functions
static inline uint16_t swap16(uint16_t val) {
    return __builtin_bswap16(val);  // Single instruction
}

// Force inline (even at -O0)
static __attribute__((always_inline)) inline void CriticalPath(void) {
    // Ultra-fast code
}

// Prevent inline (for profiling)
static __attribute__((noinline)) void MeasureMe(void) {
    // Keep as function call for profiling
}
```

### Loop Unrolling

```c
// Manual unrolling
void ClearBuffer_Unrolled(uint32_t* buffer, size_t words) {
    size_t i;
    for (i = 0; i + 4 <= words; i += 4) {
        buffer[i+0] = 0;
        buffer[i+1] = 0;
        buffer[i+2] = 0;
        buffer[i+3] = 0;
    }
    for (; i < words; i++) {
        buffer[i] = 0;
    }
}

// Compiler pragma
#pragma GCC unroll 4
for (int i = 0; i < 100; i++) {
    // Loop body
}
```

### Data Cache Optimization

```c
// Cache-friendly: Sequential access
void SumRows_Fast(int matrix[1000][1000]) {
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < 1000; j++) {
            sum += matrix[i][j];  // Sequential in memory
        }
    }
}

// Cache-hostile: Strided access
void SumCols_Slow(int matrix[1000][1000]) {
    for (int j = 0; j < 1000; j++) {
        for (int i = 0; i < 1000; i++) {
            sum += matrix[i][j];  // Jump 4000 bytes each access
        }
    }
}
// Result: Fast is 10x faster due to cache hits
```

---

## 8. Common Interview Gotchas

### Question 1: What's wrong with this code?

```c
char* GetString(void) {
    char buffer[100] = "Hello";
    return buffer;  // ⚠️ Returning pointer to stack variable!
}
// Fix: Use static or heap (if allowed)
```

### Question 2: Explain output

```c
int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    int* ptr = &arr[0];
    printf("%d\n", *ptr++);   // Output: 1 (post-increment)
    printf("%d\n", *++ptr);   // Output: 3 (pre-increment)
    printf("%d\n", (*ptr)++); // Output: 3 (post-increment value)
    printf("%d\n", ++(*ptr)); // Output: 5 (pre-increment value)
}
```

### Question 3: Size of struct?

```c
struct Example {
    char a;      // 1 byte
    int b;       // 4 bytes
    char c;      // 1 byte
};
// Size: 12 bytes (not 6!) due to padding
```

### Question 4: What's the bug?

```c
for (uint8_t i = 0; i <= 255; i++) {  // ⚠️ Infinite loop!
    array[i] = 0;
}
// uint8_t max is 255, so i can never be > 255
```

---

## Final Interview Checklist

- [ ] Can explain volatile vs const vs static
- [ ] Understand pointer arithmetic and aliasing
- [ ] Know struct padding rules and optimization
- [ ] Master bit manipulation for hardware registers
- [ ] Explain why malloc() is forbidden in automotive
- [ ] Demonstrate WCET and stack analysis knowledge
- [ ] Show MISRA-C rule awareness
- [ ] Understand cache-friendly coding patterns
- [ ] Can debug memory corruption issues
- [ ] Know endianness conversion techniques

**Practice:** Solve all 10 problems in intensive_c_practice.c under time constraints!
