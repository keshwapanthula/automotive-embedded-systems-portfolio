/**
 * @file interview_coding_test.c
 * @brief Timed Coding Challenges - Practice Under Pressure
 * @details Solve these problems sequentially. Time yourself!
 * 
 * TARGET: 45 minutes total for all 5 problems
 * RULE: No Google, no AI - just you and the compiler
 * 
 * Compile: gcc -o coding_test interview_coding_test.c -Wall -Wextra -lm
 * Run: ./coding_test
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

/* ============================================================================
 * PROBLEM 1: CAN Message Parser (10 minutes)
 * 
 * TASK: Parse J1939 CAN extended ID (29-bit)
 * Format: [Priority:3][Reserved:1][PGN:18][Source:8]
 * 
 * Example: 0x0CF00400
 *   Priority = 3 (bits 26-28)
 *   PGN = 0xF004 (bits 8-25)
 *   Source = 0x00 (bits 0-7)
 * ============================================================================ */

typedef struct {
    uint8_t priority;    // 0-7
    uint32_t pgn;        // 0-0x3FFFF (18 bits)
    uint8_t sourceAddr;  // 0-255
} J1939_Message;

/* TODO: Implement this function */
void ParseJ1939_ID(uint32_t canId, J1939_Message* msg) {
    // YOUR CODE HERE
    msg->priority = (canId >> 26) & 0x07;
    msg->pgn = (canId >> 8) & 0x3FFFF;
    msg->sourceAddr = canId & 0xFF;
}

/* TODO: Implement this function */
uint32_t BuildJ1939_ID(uint8_t priority, uint32_t pgn, uint8_t sourceAddr) {
    // YOUR CODE HERE
    return ((uint32_t)priority << 26) | (pgn << 8) | sourceAddr;
}

void Test_Problem1(void) {
    printf("\n=== Problem 1: CAN Message Parser ===\n");
    
    J1939_Message msg;
    uint32_t testId = 0x0CF00400;
    
    ParseJ1939_ID(testId, &msg);
    printf("CAN ID: 0x%08X\n", testId);
    printf("  Priority: %u\n", msg.priority);
    printf("  PGN: 0x%05X\n", msg.pgn);
    printf("  Source: 0x%02X\n", msg.sourceAddr);
    
    // Verify round-trip
    uint32_t rebuilt = BuildJ1939_ID(msg.priority, msg.pgn, msg.sourceAddr);
    assert(rebuilt == testId);
    printf("✓ Test passed (round-trip verified)\n");
}

/* ============================================================================
 * PROBLEM 2: Ring Buffer Implementation (10 minutes)
 * 
 * TASK: Implement thread-safe ring buffer for CAN messages
 * Requirements:
 *   - Fixed size (16 messages)
 *   - Push/Pop operations
 *   - Full/Empty detection
 *   - Overwrite oldest on overflow
 * ============================================================================ */

#define RING_BUFFER_SIZE  16

typedef struct {
    uint32_t data[RING_BUFFER_SIZE];
    uint16_t head;   // Write index
    uint16_t tail;   // Read index
    uint16_t count;  // Number of items
} RingBuffer;

/* TODO: Implement these functions */

void RingBuffer_Init(RingBuffer* rb) {
    // YOUR CODE HERE
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

bool RingBuffer_Push(RingBuffer* rb, uint32_t value) {
    // YOUR CODE HERE
    // Overwrite oldest if full
    rb->data[rb->head] = value;
    rb->head = (rb->head + 1) % RING_BUFFER_SIZE;
    
    if (rb->count < RING_BUFFER_SIZE) {
        rb->count++;
    } else {
        // Overwrite: move tail forward
        rb->tail = (rb->tail + 1) % RING_BUFFER_SIZE;
    }
    
    return true;
}

bool RingBuffer_Pop(RingBuffer* rb, uint32_t* value) {
    // YOUR CODE HERE
    if (rb->count == 0) {
        return false;  // Empty
    }
    
    *value = rb->data[rb->tail];
    rb->tail = (rb->tail + 1) % RING_BUFFER_SIZE;
    rb->count--;
    
    return true;
}

bool RingBuffer_IsEmpty(const RingBuffer* rb) {
    // YOUR CODE HERE
    return (rb->count == 0);
}

bool RingBuffer_IsFull(const RingBuffer* rb) {
    // YOUR CODE HERE
    return (rb->count == RING_BUFFER_SIZE);
}

void Test_Problem2(void) {
    printf("\n=== Problem 2: Ring Buffer ===\n");
    
    RingBuffer rb;
    RingBuffer_Init(&rb);
    
    // Test push
    for (int i = 0; i < 10; i++) {
        RingBuffer_Push(&rb, i * 100);
    }
    printf("Pushed 10 items\n");
    
    // Test pop
    uint32_t value;
    for (int i = 0; i < 5; i++) {
        assert(RingBuffer_Pop(&rb, &value));
        printf("  Popped: %u\n", value);
    }
    
    // Test overflow (should overwrite oldest)
    for (int i = 0; i < 20; i++) {
        RingBuffer_Push(&rb, 1000 + i);
    }
    printf("Pushed 20 more items (overflow)\n");
    
    // Verify count
    assert(RingBuffer_IsFull(&rb));
    printf("✓ Test passed (buffer full as expected)\n");
}

/* ============================================================================
 * PROBLEM 3: Safe String Copy (7 minutes)
 * 
 * TASK: Implement safe string copy with bounds checking
 * Requirements:
 *   - Never overflow destination
 *   - Always null-terminate
 *   - Return number of characters copied (excluding null)
 * ============================================================================ */

/* TODO: Implement this function */
size_t SafeStringCopy(char* dest, const char* src, size_t destSize) {
    // YOUR CODE HERE
    // Handle edge cases
    if (dest == NULL || src == NULL || destSize == 0) {
        return 0;
    }
    
    size_t i;
    for (i = 0; i < destSize - 1 && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';  // Always null-terminate
    
    return i;  // Characters copied (not including null)
}

void Test_Problem3(void) {
    printf("\n=== Problem 3: Safe String Copy ===\n");
    
    char buffer[16];
    
    // Test 1: Normal copy
    size_t len1 = SafeStringCopy(buffer, "Hello", sizeof(buffer));
    printf("Copied: '%s' (%u chars)\n", buffer, (unsigned int)len1);
    assert(len1 == 5);
    assert(strcmp(buffer, "Hello") == 0);
    
    // Test 2: Truncation
    size_t len2 = SafeStringCopy(buffer, "This is a very long string", sizeof(buffer));
    printf("Copied: '%s' (%u chars, truncated)\n", buffer, (unsigned int)len2);
    assert(len2 == 15);  // Buffer size - 1
    assert(buffer[15] == '\0');  // Null-terminated
    
    // Test 3: Empty string
    size_t len3 = SafeStringCopy(buffer, "", sizeof(buffer));
    assert(len3 == 0);
    assert(buffer[0] == '\0');
    
    printf("✓ All tests passed\n");
}

/* ============================================================================
 * PROBLEM 4: Bit Manipulation - Count Bits (5 minutes)
 * 
 * TASK: Count number of set bits (1s) in uint32_t
 * BONUS: Optimize for speed
 * ============================================================================ */

/* TODO: Implement this function */
uint8_t CountSetBits(uint32_t value) {
    // YOUR CODE HERE
    
    // Method 1: Simple loop (slow)
    /*
    uint8_t count = 0;
    while (value) {
        count += value & 1;
        value >>= 1;
    }
    return count;
    */
    
    // Method 2: Brian Kernighan's algorithm (faster)
    uint8_t count = 0;
    while (value) {
        value &= (value - 1);  // Clear lowest set bit
        count++;
    }
    return count;
    
    // Method 3: GCC builtin (fastest)
    // return __builtin_popcount(value);
}

void Test_Problem4(void) {
    printf("\n=== Problem 4: Count Set Bits ===\n");
    
    assert(CountSetBits(0x00000000) == 0);
    assert(CountSetBits(0x00000001) == 1);
    assert(CountSetBits(0x0000000F) == 4);
    assert(CountSetBits(0xFFFFFFFF) == 32);
    assert(CountSetBits(0xAAAAAAAA) == 16);
    
    printf("✓ All tests passed\n");
}

/* ============================================================================
 * PROBLEM 5: Memory Pool Allocator (13 minutes)
 * 
 * TASK: Implement fixed-size block allocator
 * Requirements:
 *   - 8 blocks of 64 bytes each
 *   - O(1) allocation and deallocation
 *   - Detect invalid free()
 *   - Detect double-free
 * ============================================================================ */

#define POOL_BLOCK_SIZE   64
#define POOL_BLOCK_COUNT  8

typedef struct MemBlock {
    struct MemBlock* next;
    uint32_t magic;  // Detect corruption
} MemBlock;

typedef struct {
    uint8_t pool[POOL_BLOCK_SIZE * POOL_BLOCK_COUNT];
    MemBlock* freeList;
    uint32_t allocCount;
    uint32_t freeCount;
} MemoryPool;

#define BLOCK_MAGIC_FREE      0xFEEDF00D
#define BLOCK_MAGIC_ALLOCATED 0xA110C8ED

static MemoryPool pool;

/* TODO: Implement these functions */

void MemPool_Init(void) {
    // YOUR CODE HERE
    memset(&pool, 0, sizeof(pool));
    
    // Link all blocks
    for (int i = 0; i < POOL_BLOCK_COUNT; i++) {
        MemBlock* block = (MemBlock*)&pool.pool[i * POOL_BLOCK_SIZE];
        block->next = pool.freeList;
        block->magic = BLOCK_MAGIC_FREE;
        pool.freeList = block;
    }
}

void* MemPool_Alloc(void) {
    // YOUR CODE HERE
    if (pool.freeList == NULL) {
        return NULL;  // Out of memory
    }
    
    MemBlock* block = pool.freeList;
    pool.freeList = block->next;
    block->magic = BLOCK_MAGIC_ALLOCATED;
    pool.allocCount++;
    
    return (void*)block;
}

bool MemPool_Free(void* ptr) {
    // YOUR CODE HERE
    if (ptr == NULL) {
        return false;
    }
    
    // Validate pointer is within pool
    uintptr_t ptrAddr = (uintptr_t)ptr;
    uintptr_t poolStart = (uintptr_t)pool.pool;
    uintptr_t poolEnd = poolStart + sizeof(pool.pool);
    
    if (ptrAddr < poolStart || ptrAddr >= poolEnd) {
        printf("ERROR: Invalid pointer (out of bounds)\n");
        return false;
    }
    
    // Check alignment
    if ((ptrAddr - poolStart) % POOL_BLOCK_SIZE != 0) {
        printf("ERROR: Misaligned pointer\n");
        return false;
    }
    
    MemBlock* block = (MemBlock*)ptr;
    
    // Detect double-free
    if (block->magic == BLOCK_MAGIC_FREE) {
        printf("ERROR: Double-free detected!\n");
        return false;
    }
    
    if (block->magic != BLOCK_MAGIC_ALLOCATED) {
        printf("ERROR: Corrupted block (bad magic)\n");
        return false;
    }
    
    // Return to free list
    block->next = pool.freeList;
    block->magic = BLOCK_MAGIC_FREE;
    pool.freeList = block;
    pool.freeCount++;
    
    return true;
}

void Test_Problem5(void) {
    printf("\n=== Problem 5: Memory Pool ===\n");
    
    MemPool_Init();
    
    // Allocate all blocks
    void* blocks[POOL_BLOCK_COUNT];
    for (int i = 0; i < POOL_BLOCK_COUNT; i++) {
        blocks[i] = MemPool_Alloc();
        assert(blocks[i] != NULL);
    }
    printf("Allocated %d blocks\n", POOL_BLOCK_COUNT);
    
    // Try to allocate one more (should fail)
    void* extra = MemPool_Alloc();
    assert(extra == NULL);
    printf("Out-of-memory correctly detected\n");
    
    // Free half
    for (int i = 0; i < POOL_BLOCK_COUNT / 2; i++) {
        assert(MemPool_Free(blocks[i]));
    }
    printf("Freed %d blocks\n", POOL_BLOCK_COUNT / 2);
    
    // Test double-free detection
    bool result = MemPool_Free(blocks[0]);
    assert(result == false);  // Should fail
    
    // Test invalid pointer
    int dummy;
    result = MemPool_Free(&dummy);
    assert(result == false);  // Should fail
    
    printf("✓ All tests passed (alloc=%u, free=%u)\n", 
           pool.allocCount, pool.freeCount);
}

/* ============================================================================
 * MAIN TEST RUNNER
 * ============================================================================ */

int main(void) {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════╗\n");
    printf("║   TIMED CODING TEST - 45 MINUTES                       ║\n");
    printf("║   Start timer NOW!                                     ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n");
    
    Test_Problem1();  // 10 min
    Test_Problem2();  // 10 min
    Test_Problem3();  //  7 min
    Test_Problem4();  //  5 min
    Test_Problem5();  // 13 min
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════╗\n");
    printf("║   ALL TESTS PASSED! ✓                                  ║\n");
    printf("║   Time: ___ minutes (target: 45 min)                   ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    return 0;
}

/* ============================================================================
 * SCORING RUBRIC
 * ============================================================================
 * 
 * EXCELLENT (90-100%):
 *   - All tests pass
 *   - Clean, readable code
 *   - Edge cases handled
 *   - Time < 45 minutes
 * 
 * GOOD (70-89%):
 *   - All tests pass
 *   - Minor style issues
 *   - Time 45-60 minutes
 * 
 * ACCEPTABLE (50-69%):
 *   - 4/5 tests pass
 *   - Some bugs fixed with hints
 *   - Time > 60 minutes
 * 
 * NEEDS WORK (<50%):
 *   - < 4 tests pass
 *   - Major conceptual gaps
 * 
 * ============================================================================ */
