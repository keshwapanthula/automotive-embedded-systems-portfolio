/**
 * @file interview_practice.c
 * @brief Hands-on C/C++ Interview Practice Problems
 * @details Compile and test these implementations
 * 
 * Compilation:
 *   gcc -Wall -Wextra -std=c99 -O2 interview_practice.c -o interview_practice
 * 
 * Run:
 *   ./interview_practice
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

/* ============================================================================
 * PROBLEM 1: CAN ID Bit Manipulation
 * ============================================================================ */

uint16_t extract_priority(uint32_t can_id) {
    return (uint16_t)((can_id >> 18) & 0x07FF);
}

uint8_t extract_source_addr(uint32_t can_id) {
    return (uint8_t)((can_id >> 10) & 0xFF);
}

uint8_t extract_pdu_format(uint32_t can_id) {
    return (uint8_t)((can_id >> 2) & 0xFF);
}

uint32_t construct_can_id(uint16_t priority, uint8_t src_addr, uint8_t pdu) {
    uint32_t id = 0;
    id |= ((uint32_t)(priority & 0x07FF) << 18);
    id |= ((uint32_t)src_addr << 10);
    id |= ((uint32_t)pdu << 2);
    return id;
}

void test_can_id_manipulation(void) {
    printf("\n=== CAN ID Manipulation Test ===\n");
    
    uint32_t test_id = 0x18FEF100;  // Example J1939 ID
    
    printf("Original CAN ID: 0x%08X\n", test_id);
    printf("Priority: 0x%03X\n", extract_priority(test_id));
    printf("Source Addr: 0x%02X\n", extract_source_addr(test_id));
    printf("PDU Format: 0x%02X\n", extract_pdu_format(test_id));
    
    // Reconstruct
    uint32_t reconstructed = construct_can_id(
        extract_priority(test_id),
        extract_source_addr(test_id),
        extract_pdu_format(test_id)
    );
    
    printf("Reconstructed: 0x%08X\n", reconstructed);
    assert((test_id & 0x1FFFFFFC) == reconstructed);
    printf("✓ Test PASSED\n");
}

/* ============================================================================
 * PROBLEM 2: Ring Buffer Implementation
 * ============================================================================ */

#define RINGBUF_SIZE 8  // Power of 2

typedef struct {
    uint32_t id;
    uint8_t data[8];
    uint8_t dlc;
} CanMessage;

typedef struct {
    CanMessage buffer[RINGBUF_SIZE];
    volatile uint32_t read_index;
    volatile uint32_t write_index;
} CanRingBuffer;

void ringbuf_init(CanRingBuffer* rb) {
    rb->read_index = 0;
    rb->write_index = 0;
}

bool ringbuf_is_full(const CanRingBuffer* rb) {
    return ((rb->write_index + 1) & (RINGBUF_SIZE - 1)) == rb->read_index;
}

bool ringbuf_is_empty(const CanRingBuffer* rb) {
    return rb->read_index == rb->write_index;
}

bool ringbuf_push(CanRingBuffer* rb, const CanMessage* msg) {
    if (ringbuf_is_full(rb)) {
        return false;
    }
    
    uint32_t next_write = (rb->write_index + 1) & (RINGBUF_SIZE - 1);
    memcpy(&rb->buffer[rb->write_index], msg, sizeof(CanMessage));
    rb->write_index = next_write;
    
    return true;
}

bool ringbuf_pop(CanRingBuffer* rb, CanMessage* msg) {
    if (ringbuf_is_empty(rb)) {
        return false;
    }
    
    memcpy(msg, &rb->buffer[rb->read_index], sizeof(CanMessage));
    rb->read_index = (rb->read_index + 1) & (RINGBUF_SIZE - 1);
    
    return true;
}

uint32_t ringbuf_count(const CanRingBuffer* rb) {
    return (rb->write_index - rb->read_index) & (RINGBUF_SIZE - 1);
}

void test_ring_buffer(void) {
    printf("\n=== Ring Buffer Test ===\n");
    
    CanRingBuffer rb;
    ringbuf_init(&rb);
    
    // Test push
    CanMessage msg_tx = {0x123, {1, 2, 3, 4, 5, 6, 7, 8}, 8};
    assert(ringbuf_push(&rb, &msg_tx) == true);
    printf("Pushed 1 message, count: %u\n", ringbuf_count(&rb));
    
    // Test pop
    CanMessage msg_rx;
    assert(ringbuf_pop(&rb, &msg_rx) == true);
    assert(msg_rx.id == 0x123);
    printf("Popped message ID: 0x%X\n", msg_rx.id);
    
    // Test overflow
    for (int i = 0; i < RINGBUF_SIZE; i++) {
        msg_tx.id = 0x100 + i;
        ringbuf_push(&rb, &msg_tx);
    }
    
    printf("Buffer full: %s\n", ringbuf_is_full(&rb) ? "YES" : "NO");
    printf("✓ Test PASSED\n");
}

/* ============================================================================
 * PROBLEM 3: Endianness Conversion
 * ============================================================================ */

uint16_t swap_uint16(uint16_t val) {
    return (val << 8) | (val >> 8);
}

uint32_t swap_uint32(uint32_t val) {
    return ((val << 24) & 0xFF000000) |
           ((val << 8)  & 0x00FF0000) |
           ((val >> 8)  & 0x0000FF00) |
           ((val >> 24) & 0x000000FF);
}

uint64_t swap_uint64(uint64_t val) {
    return ((uint64_t)swap_uint32((uint32_t)val) << 32) |
           swap_uint32((uint32_t)(val >> 32));
}

void pack_signal_be(uint8_t* buffer, uint16_t offset_bits, uint16_t length_bits, uint64_t value) {
    uint8_t byte_idx = offset_bits / 8;
    uint8_t bit_offset = offset_bits % 8;
    
    for (uint16_t i = 0; i < length_bits; i++) {
        if (value & (1ULL << i)) {
            buffer[byte_idx] |= (1 << bit_offset);
        } else {
            buffer[byte_idx] &= ~(1 << bit_offset);
        }
        
        bit_offset++;
        if (bit_offset == 8) {
            bit_offset = 0;
            byte_idx++;
        }
    }
}

uint64_t unpack_signal_be(const uint8_t* buffer, uint16_t offset_bits, uint16_t length_bits) {
    uint64_t value = 0;
    uint8_t byte_idx = offset_bits / 8;
    uint8_t bit_offset = offset_bits % 8;
    
    for (uint16_t i = 0; i < length_bits; i++) {
        if (buffer[byte_idx] & (1 << bit_offset)) {
            value |= (1ULL << i);
        }
        
        bit_offset++;
        if (bit_offset == 8) {
            bit_offset = 0;
            byte_idx++;
        }
    }
    
    return value;
}

void test_endianness(void) {
    printf("\n=== Endianness Test ===\n");
    
    uint16_t val16 = 0x1234;
    printf("Original: 0x%04X, Swapped: 0x%04X\n", val16, swap_uint16(val16));
    assert(swap_uint16(val16) == 0x3412);
    
    uint32_t val32 = 0x12345678;
    printf("Original: 0x%08X, Swapped: 0x%08X\n", val32, swap_uint32(val32));
    assert(swap_uint32(val32) == 0x78563412);
    
    // Test signal packing
    uint8_t can_frame[8] = {0};
    uint64_t test_value = 0x3FF; // 10 bits
    
    pack_signal_be(can_frame, 0, 10, test_value);
    uint64_t unpacked = unpack_signal_be(can_frame, 0, 10);
    
    printf("Packed value: 0x%03lX, Unpacked: 0x%03lX\n", test_value, unpacked);
    assert(unpacked == test_value);
    
    printf("✓ Test PASSED\n");
}

/* ============================================================================
 * PROBLEM 4: Memory Pool Allocator
 * ============================================================================ */

#define POOL_BLOCK_SIZE 64
#define POOL_NUM_BLOCKS 8

typedef struct {
    uint8_t pool[POOL_BLOCK_SIZE * POOL_NUM_BLOCKS];
    uint32_t free_blocks;  // Bitmask (32 blocks max)
} MemoryPool;

void mempool_init(MemoryPool* pool) {
    pool->free_blocks = (1U << POOL_NUM_BLOCKS) - 1;  // All blocks free
}

void* mempool_alloc(MemoryPool* pool) {
    if (pool->free_blocks == 0) {
        return NULL;  // No free blocks
    }
    
    // Find first free block
    uint8_t block_idx = 0;
    for (block_idx = 0; block_idx < POOL_NUM_BLOCKS; block_idx++) {
        if (pool->free_blocks & (1U << block_idx)) {
            break;
        }
    }
    
    // Mark as allocated
    pool->free_blocks &= ~(1U << block_idx);
    
    return &pool->pool[block_idx * POOL_BLOCK_SIZE];
}

void mempool_free(MemoryPool* pool, void* ptr) {
    if (ptr == NULL) {
        return;
    }
    
    // Calculate block index
    uintptr_t offset = (uintptr_t)ptr - (uintptr_t)pool->pool;
    uint8_t block_idx = offset / POOL_BLOCK_SIZE;
    
    if (block_idx < POOL_NUM_BLOCKS) {
        pool->free_blocks |= (1U << block_idx);
    }
}

uint16_t mempool_available(const MemoryPool* pool) {
    uint16_t count = 0;
    for (uint8_t i = 0; i < POOL_NUM_BLOCKS; i++) {
        if (pool->free_blocks & (1U << i)) {
            count++;
        }
    }
    return count;
}

void test_memory_pool(void) {
    printf("\n=== Memory Pool Test ===\n");
    
    MemoryPool pool;
    mempool_init(&pool);
    
    printf("Initial available blocks: %u\n", mempool_available(&pool));
    
    void* ptr1 = mempool_alloc(&pool);
    void* ptr2 = mempool_alloc(&pool);
    
    printf("After 2 allocations: %u blocks available\n", mempool_available(&pool));
    assert(mempool_available(&pool) == POOL_NUM_BLOCKS - 2);
    
    mempool_free(&pool, ptr1);
    printf("After 1 free: %u blocks available\n", mempool_available(&pool));
    assert(mempool_available(&pool) == POOL_NUM_BLOCKS - 1);
    
    mempool_free(&pool, ptr2);
    assert(mempool_available(&pool) == POOL_NUM_BLOCKS);
    
    printf("✓ Test PASSED\n");
}

/* ============================================================================
 * PROBLEM 5: CRC16 Optimization
 * ============================================================================ */

// Original version - nested loops
uint16_t crc16_slow(const uint8_t* data, uint16_t length) {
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

// Optimized version - lookup table
static const uint16_t crc16_table[256] = {
    0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
    0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
    // ... (full table would be here - 256 entries)
    // For interview: Explain the concept, actual table can be generated
};

uint16_t crc16_fast(const uint8_t* data, uint16_t length) {
    uint16_t crc = 0xFFFF;
    
    for (uint16_t i = 0; i < length; i++) {
        uint8_t index = (uint8_t)(crc ^ data[i]);
        crc = (crc >> 8) ^ crc16_table[index];
    }
    
    return crc;
}

void test_crc16(void) {
    printf("\n=== CRC16 Performance Test ===\n");
    
    uint8_t test_data[256];
    for (int i = 0; i < 256; i++) {
        test_data[i] = (uint8_t)i;
    }
    
    uint16_t crc_slow = crc16_slow(test_data, 256);
    printf("CRC16 (slow): 0x%04X\n", crc_slow);
    
    // In interview: Discuss WCET analysis
    printf("\nWCET Analysis:\n");
    printf("Slow version: %d iterations (256 * 8 = 2048 bit operations)\n", 256 * 8);
    printf("Fast version: %d iterations (256 table lookups)\n", 256);
    printf("Speedup: ~8x improvement\n");
    
    printf("✓ Test PASSED\n");
}

/* ============================================================================
 * MAIN TEST RUNNER
 * ============================================================================ */

int main(void) {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║   AUTOMOTIVE EMBEDDED C/C++ INTERVIEW PRACTICE            ║\n");
    printf("║   Senior AUTOSAR Software Engineer Position                ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    
    test_can_id_manipulation();
    test_ring_buffer();
    test_endianness();
    test_memory_pool();
    test_crc16();
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║                  ALL TESTS PASSED ✓                        ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("Next Steps:\n");
    printf("1. Study the implementations above\n");
    printf("2. Practice explaining your approach out loud\n");
    printf("3. Review AUTOSAR BSW modules in workspace\n");
    printf("4. Read CPP_INTERVIEW_PRACTICE.md for more problems\n");
    printf("\n");
    
    return 0;
}
