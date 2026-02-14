/*
 * Advanced C Programming for Embedded Systems - Interview Preparation
 * Module 1: Memory Management and Pointers
 * Target: S32K312 (ARM Cortex-M7)
 * 
 * This module demonstrates advanced C concepts essential for embedded software engineers
 */

#include "S32K312.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* ============================================================================
 * SECTION 1: ADVANCED POINTER TECHNIQUES
 * ============================================================================ */

/* Function pointer for callback-based event handling */
typedef void (*EventCallback_t)(uint32_t eventData);

/* State machine function pointer type */
typedef void (*StateMachineFunc_t)(void);

/* Hardware register access using volatile pointers */
typedef struct {
    volatile uint32_t CTRL;    /* Control register */
    volatile uint32_t STATUS;  /* Status register */
    volatile uint32_t DATA;    /* Data register */
    volatile uint32_t CONFIG;  /* Configuration register */
} PeripheralRegs_t;

/* Memory-mapped peripheral access */
#define PERIPHERAL_BASE_ADDR    0x40000000U
#define MY_PERIPHERAL           ((PeripheralRegs_t*)PERIPHERAL_BASE_ADDR)

/* ============================================================================
 * SECTION 2: EMBEDDED-SPECIFIC MEMORY MANAGEMENT
 * ============================================================================ */

/* Static memory pool for deterministic allocation */
#define MEMORY_POOL_SIZE    1024
static uint8_t memoryPool[MEMORY_POOL_SIZE];
static uint32_t poolOffset = 0;

/* Custom memory allocator for embedded systems (no malloc/free) */
void* embeddeAlloc(size_t size) {
    /* Align to 4-byte boundary for ARM efficiency */
    size = (size + 3) & ~3;
    
    if ((poolOffset + size) > MEMORY_POOL_SIZE) {
        return NULL;  /* Out of memory */
    }
    
    void* ptr = &memoryPool[poolOffset];
    poolOffset += size;
    return ptr;
}

/* Memory pool reset (for deterministic behavior) */
void embeddedFree(void) {
    poolOffset = 0;
    memset(memoryPool, 0, MEMORY_POOL_SIZE);
}

/* ============================================================================
 * SECTION 3: CIRCULAR BUFFER IMPLEMENTATION
 * ============================================================================ */

typedef struct {
    uint8_t* buffer;
    uint32_t head;
    uint32_t tail;
    uint32_t size;
    uint32_t count;
} CircularBuffer_t;

/* Initialize circular buffer */
bool circularBufferInit(CircularBuffer_t* cb, uint8_t* buffer, uint32_t size) {
    if (!cb || !buffer || size == 0) {
        return false;
    }
    
    cb->buffer = buffer;
    cb->size = size;
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
    
    return true;
}

/* Write data to circular buffer (thread-safe with interrupts) */
bool circularBufferWrite(CircularBuffer_t* cb, uint8_t data) {
    if (!cb || cb->count >= cb->size) {
        return false;  /* Buffer full */
    }
    
    /* Disable interrupts for atomic operation */
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    
    cb->buffer[cb->head] = data;
    cb->head = (cb->head + 1) % cb->size;
    cb->count++;
    
    /* Restore interrupt state */
    __set_PRIMASK(primask);
    
    return true;
}

/* Read data from circular buffer */
bool circularBufferRead(CircularBuffer_t* cb, uint8_t* data) {
    if (!cb || !data || cb->count == 0) {
        return false;  /* Buffer empty */
    }
    
    /* Disable interrupts for atomic operation */
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    
    *data = cb->buffer[cb->tail];
    cb->tail = (cb->tail + 1) % cb->size;
    cb->count--;
    
    /* Restore interrupt state */
    __set_PRIMASK(primask);
    
    return true;
}

/* ============================================================================
 * SECTION 4: BIT MANIPULATION AND REGISTER ACCESS
 * ============================================================================ */

/* Bit manipulation macros (interview favorites) */
#define SET_BIT(reg, bit)       ((reg) |= (1U << (bit)))
#define CLEAR_BIT(reg, bit)     ((reg) &= ~(1U << (bit)))
#define TOGGLE_BIT(reg, bit)    ((reg) ^= (1U << (bit)))
#define READ_BIT(reg, bit)      (((reg) >> (bit)) & 1U)

/* Multi-bit field manipulation */
#define SET_FIELD(reg, mask, pos, val)  \
    ((reg) = ((reg) & ~(mask)) | (((val) << (pos)) & (mask)))

#define GET_FIELD(reg, mask, pos)  \
    (((reg) & (mask)) >> (pos))

/* Hardware abstraction example: GPIO control */
typedef enum {
    GPIO_PIN_LOW = 0,
    GPIO_PIN_HIGH = 1
} GPIOState_t;

void gpioSetPin(uint32_t port, uint32_t pin, GPIOState_t state) {
    volatile uint32_t* gpioData = (volatile uint32_t*)(0x400F0000 + port * 0x40);
    
    if (state == GPIO_PIN_HIGH) {
        SET_BIT(*gpioData, pin);
    } else {
        CLEAR_BIT(*gpioData, pin);
    }
}

/* ============================================================================
 * SECTION 5: VOLATILE KEYWORD AND MEMORY BARRIERS
 * ============================================================================ */

/* Volatile demonstration - hardware register access */
void demonstrateVolatile(void) {
    /* Without volatile, compiler might optimize away repeated reads */
    volatile uint32_t* statusReg = &MY_PERIPHERAL->STATUS;
    
    /* Wait for hardware ready bit (bit 0) */
    while (!(*statusReg & 0x01)) {
        /* Without volatile, this could be an infinite loop! */
        /* Compiler might read statusReg only once */
    }
    
    /* Memory barrier to ensure proper ordering */
    __DSB();  /* Data Synchronization Barrier */
}

/* Shared variable between main code and interrupt */
static volatile bool interruptFlag = false;
static volatile uint32_t interruptCounter = 0;

/* Example interrupt service routine */
void UART0_IRQHandler(void) {
    /* Read interrupt status */
    volatile uint32_t status = LPUART0->STAT;
    
    if (status & LPUART_STAT_RDRF_MASK) {
        /* Data received - clear flag by reading data */
        volatile uint8_t data = LPUART0->DATA;
        
        interruptFlag = true;
        interruptCounter++;
    }
    
    /* Memory barrier to ensure completion */
    __DSB();
}

/* ============================================================================
 * SECTION 6: FUNCTION POINTERS AND CALLBACK SYSTEMS
 * ============================================================================ */

/* Event system using function pointers */
typedef enum {
    EVENT_BUTTON_PRESS,
    EVENT_TIMER_EXPIRED,
    EVENT_DATA_RECEIVED,
    EVENT_MAX
} EventType_t;

static EventCallback_t eventCallbacks[EVENT_MAX] = {NULL};

/* Register event callback */
void registerEventCallback(EventType_t event, EventCallback_t callback) {
    if (event < EVENT_MAX) {
        eventCallbacks[event] = callback;
    }
}

/* Trigger event (called from ISRs or main loop) */
void triggerEvent(EventType_t event, uint32_t data) {
    if (event < EVENT_MAX && eventCallbacks[event] != NULL) {
        eventCallbacks[event](data);
    }
}

/* Example callback functions */
void onButtonPress(uint32_t buttonMask) {
    /* Handle button press event */
    gpioSetPin(0, 12, GPIO_PIN_HIGH);  /* Turn on LED */
}

void onTimerExpired(uint32_t timerId) {
    /* Handle timer expiration */
    gpioSetPin(0, 12, GPIO_PIN_LOW);   /* Turn off LED */
}

/* ============================================================================
 * SECTION 7: STATE MACHINE IMPLEMENTATION
 * ============================================================================ */

typedef enum {
    STATE_IDLE,
    STATE_ACTIVE,
    STATE_ERROR,
    STATE_SHUTDOWN,
    STATE_MAX
} SystemState_t;

static SystemState_t currentState = STATE_IDLE;
static StateMachineFunc_t stateFunctions[STATE_MAX];

/* State function implementations */
void stateIdle(void) {
    /* Check for activation conditions */
    if (READ_BIT(GPIOA->PDIR, 0)) {  /* Button pressed */
        currentState = STATE_ACTIVE;
    }
}

void stateActive(void) {
    /* Perform active operations */
    static uint32_t counter = 0;
    counter++;
    
    /* Check for error conditions */
    if (counter > 1000) {
        currentState = STATE_ERROR;
        counter = 0;
    }
    
    /* Check for shutdown request */
    if (READ_BIT(GPIOA->PDIR, 1)) {
        currentState = STATE_SHUTDOWN;
        counter = 0;
    }
}

void stateError(void) {
    /* Handle error state */
    gpioSetPin(0, 13, GPIO_PIN_HIGH);  /* Error LED */
    
    /* Auto-recovery after delay */
    static uint32_t errorCounter = 0;
    errorCounter++;
    if (errorCounter > 500) {
        currentState = STATE_IDLE;
        errorCounter = 0;
        gpioSetPin(0, 13, GPIO_PIN_LOW);
    }
}

void stateShutdown(void) {
    /* Graceful shutdown */
    gpioSetPin(0, 12, GPIO_PIN_LOW);  /* Turn off all LEDs */
    gpioSetPin(0, 13, GPIO_PIN_LOW);
    
    /* Could enter low power mode here */
    currentState = STATE_IDLE;
}

/* Initialize state machine */
void stateMachineInit(void) {
    stateFunctions[STATE_IDLE] = stateIdle;
    stateFunctions[STATE_ACTIVE] = stateActive;
    stateFunctions[STATE_ERROR] = stateError;
    stateFunctions[STATE_SHUTDOWN] = stateShutdown;
    
    currentState = STATE_IDLE;
}

/* Execute state machine (called from main loop) */
void stateMachineExecute(void) {
    if (currentState < STATE_MAX && stateFunctions[currentState] != NULL) {
        stateFunctions[currentState]();
    }
}

/* ============================================================================
 * SECTION 8: INTERVIEW CHALLENGE FUNCTIONS
 * ============================================================================ */

/* Challenge 1: Reverse bits in a 32-bit integer */
uint32_t reverseBits(uint32_t value) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        if (value & (1U << i)) {
            result |= (1U << (31 - i));
        }
    }
    return result;
}

/* Challenge 2: Count set bits (population count) */
uint32_t countSetBits(uint32_t value) {
    uint32_t count = 0;
    while (value) {
        count += value & 1;
        value >>= 1;
    }
    return count;
}

/* Challenge 3: Find first set bit position */
uint32_t findFirstSetBit(uint32_t value) {
    if (value == 0) return 32;  /* No bits set */
    
    uint32_t position = 0;
    while (!(value & 1)) {
        value >>= 1;
        position++;
    }
    return position;
}

/* Challenge 4: Swap bytes in 32-bit word */
uint32_t swapBytes(uint32_t value) {
    return ((value & 0x000000FF) << 24) |
           ((value & 0x0000FF00) << 8)  |
           ((value & 0x00FF0000) >> 8)  |
           ((value & 0xFF000000) >> 24);
}

/* ============================================================================
 * SECTION 9: MAIN DEMONSTRATION FUNCTION
 * ============================================================================ */

void demonstrateAdvancedC(void) {
    /* Initialize memory pool */
    embeddedFree();
    
    /* Test circular buffer */
    uint8_t bufferMem[16];
    CircularBuffer_t circBuf;
    circularBufferInit(&circBuf, bufferMem, sizeof(bufferMem));
    
    /* Write test data */
    for (uint8_t i = 0; i < 10; i++) {
        circularBufferWrite(&circBuf, i);
    }
    
    /* Read test data */
    uint8_t readData;
    while (circularBufferRead(&circBuf, &readData)) {
        /* Process data */
        (void)readData;  /* Suppress unused variable warning */
    }
    
    /* Register event callbacks */
    registerEventCallback(EVENT_BUTTON_PRESS, onButtonPress);
    registerEventCallback(EVENT_TIMER_EXPIRED, onTimerExpired);
    
    /* Initialize state machine */
    stateMachineInit();
    
    /* Demonstrate bit manipulation challenges */
    uint32_t testValue = 0x12345678;
    uint32_t reversed = reverseBits(testValue);
    uint32_t bitCount = countSetBits(testValue);
    uint32_t firstBit = findFirstSetBit(testValue);
    uint32_t swapped = swapBytes(testValue);
    
    /* Use results to prevent optimization */
    volatile uint32_t results[] = {reversed, bitCount, firstBit, swapped};
    (void)results;
}

/* ============================================================================
 * TECHNICAL INTERVIEW QUESTIONS COVERED:
 * 
 * 1. "Explain the volatile keyword and when to use it"
 *    - Answer: Line 142-164, hardware register access
 * 
 * 2. "Implement a circular buffer with thread safety"
 *    - Answer: Lines 51-94, atomic operations with interrupts
 * 
 * 3. "How do you manage memory in embedded systems without malloc?"
 *    - Answer: Lines 28-49, static memory pool allocation
 * 
 * 4. "Show bit manipulation techniques for register access"
 *    - Answer: Lines 96-140, SET_BIT, CLEAR_BIT macros
 * 
 * 5. "Implement a state machine using function pointers"
 *    - Answer: Lines 201-275, function pointer arrays
 * 
 * 6. "Design an event callback system"
 *    - Answer: Lines 176-199, function pointer callbacks
 * 
 * 7. "Solve bit manipulation programming challenges"
 *    - Answer: Lines 277-307, common interview algorithms
 * ============================================================================ */