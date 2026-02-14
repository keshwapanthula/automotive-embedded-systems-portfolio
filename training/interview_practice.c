/*
 * Embedded Software Engineer Interview Practice
 * Practical C Programming Examples
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* Interview Question: Reverse digits of a number */
void print_digits_reverse(int x) 
{
    int temp[10];  /* Support up to 10 digits */
    int count = 0;
    
    /* Handle zero case */
    if (x == 0) {
        printf("0");
        return;
    }
    
    /* Extract digits */
    while (x > 0 && count < 10) {
        temp[count] = x % 10;
        x = x / 10;
        count++;
    }
    
    /* Print digits in reverse order */
    for (int i = 0; i < count; i++) {
        printf("%d", temp[i]);
    }
}

/* Interview Question: Reverse bits in a 32-bit integer */
uint32_t reverse_bits(uint32_t value) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        if (value & (1U << i)) {
            result |= (1U << (31 - i));
        }
    }
    return result;
}

/* Interview Question: Count set bits (population count) */
int count_set_bits(uint32_t value) {
    int count = 0;
    while (value) {
        count += value & 1;
        value >>= 1;
    }
    return count;
}

/* Interview Question: Find first set bit position */
int find_first_set_bit(uint32_t value) {
    if (value == 0) return -1;  /* No bits set */
    
    int position = 0;
    while (!(value & 1)) {
        value >>= 1;
        position++;
    }
    return position;
}

/* Interview Question: Check if number is power of 2 */
bool is_power_of_2(uint32_t value) {
    return (value != 0) && ((value & (value - 1)) == 0);
}

/* Interview Question: Swap bytes in 32-bit word (endian conversion) */
uint32_t swap_bytes(uint32_t value) {
    return ((value & 0x000000FF) << 24) |
           ((value & 0x0000FF00) << 8)  |
           ((value & 0x00FF0000) >> 8)  |
           ((value & 0xFF000000) >> 24);
}

/* Interview Question: Circular buffer implementation */
#define BUFFER_SIZE 8

typedef struct {
    uint8_t buffer[BUFFER_SIZE];
    int head;
    int tail;
    int count;
} circular_buffer_t;

void buffer_init(circular_buffer_t *cb) {
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

bool buffer_write(circular_buffer_t *cb, uint8_t data) {
    if (cb->count >= BUFFER_SIZE) {
        return false;  /* Buffer full */
    }
    
    cb->buffer[cb->head] = data;
    cb->head = (cb->head + 1) % BUFFER_SIZE;
    cb->count++;
    return true;
}

bool buffer_read(circular_buffer_t *cb, uint8_t *data) {
    if (cb->count == 0) {
        return false;  /* Buffer empty */
    }
    
    *data = cb->buffer[cb->tail];
    cb->tail = (cb->tail + 1) % BUFFER_SIZE;
    cb->count--;
    return true;
}

/* Interview Question: Simple memory pool allocator */
#define POOL_SIZE 256
#define BLOCK_SIZE 16
#define NUM_BLOCKS (POOL_SIZE / BLOCK_SIZE)

static uint8_t memory_pool[POOL_SIZE];
static bool block_used[NUM_BLOCKS] = {false};

void* pool_alloc(void) {
    for (int i = 0; i < NUM_BLOCKS; i++) {
        if (!block_used[i]) {
            block_used[i] = true;
            return &memory_pool[i * BLOCK_SIZE];
        }
    }
    return NULL;  /* No free blocks */
}

void pool_free(void* ptr) {
    if (ptr == NULL) return;
    
    /* Calculate block index */
    int block_index = ((uint8_t*)ptr - memory_pool) / BLOCK_SIZE;
    
    /* Validate block index */
    if (block_index >= 0 && block_index < NUM_BLOCKS) {
        block_used[block_index] = false;
    }
}

/* Main function demonstrating embedded programming concepts */
int main(void) {
    printf("Embedded Software Engineer Interview Practice\n");
    printf("============================================\n\n");
    
    /* Test 1: Digit reversal */
    int test_num = 255;
    printf("1. Digit Reversal:\n");
    printf("   Original number: %d\n", test_num);
    printf("   Digits reversed: ");
    print_digits_reverse(test_num);
    printf("\n\n");
    
    /* Test 2: Bit manipulation */
    uint32_t test_bits = 0x12345678;
    printf("2. Bit Manipulation (0x%08X):\n", test_bits);
    printf("   Reversed bits:     0x%08X\n", reverse_bits(test_bits));
    printf("   Set bit count:     %d\n", count_set_bits(test_bits));
    printf("   First set bit pos: %d\n", find_first_set_bit(test_bits));
    printf("   Is power of 2:     %s\n", is_power_of_2(test_bits) ? "Yes" : "No");
    printf("   Byte swapped:      0x%08X\n", swap_bytes(test_bits));
    printf("\n");
    
    /* Test 3: Power of 2 examples */
    printf("3. Power of 2 Tests:\n");
    uint32_t pow2_tests[] = {1, 2, 4, 8, 16, 15, 17, 32};
    for (int i = 0; i < 8; i++) {
        printf("   %d is power of 2: %s\n", pow2_tests[i], 
               is_power_of_2(pow2_tests[i]) ? "Yes" : "No");
    }
    printf("\n");
    
    /* Test 4: Circular buffer */
    printf("4. Circular Buffer Test:\n");
    circular_buffer_t cb;
    buffer_init(&cb);
    
    /* Write test data */
    printf("   Writing data: ");
    for (uint8_t i = 1; i <= 10; i++) {
        bool success = buffer_write(&cb, i);
        printf("%d%s ", i, success ? "" : "(failed)");
    }
    printf("\n");
    
    /* Read test data */
    printf("   Reading data: ");
    uint8_t data;
    while (buffer_read(&cb, &data)) {
        printf("%d ", data);
    }
    printf("\n\n");
    
    /* Test 5: Memory pool allocator */
    printf("5. Memory Pool Allocator:\n");
    void* ptrs[5];
    printf("   Allocating 5 blocks: ");
    for (int i = 0; i < 5; i++) {
        ptrs[i] = pool_alloc();
        printf("%p ", ptrs[i]);
    }
    printf("\n");
    
    printf("   Freeing blocks 1 and 3...\n");
    pool_free(ptrs[1]);
    pool_free(ptrs[3]);
    
    printf("   Allocating 2 more: ");
    void* ptr1 = pool_alloc();
    void* ptr2 = pool_alloc();
    printf("%p %p\n\n", ptr1, ptr2);
    
    /* Test 6: Data type sizes (important for embedded) */
    printf("6. Data Type Sizes (important for embedded):\n");
    printf("   sizeof(char):     %zu byte\n", sizeof(char));
    printf("   sizeof(short):    %zu bytes\n", sizeof(short));
    printf("   sizeof(int):      %zu bytes\n", sizeof(int));
    printf("   sizeof(long):     %zu bytes\n", sizeof(long));
    printf("   sizeof(float):    %zu bytes\n", sizeof(float));
    printf("   sizeof(double):   %zu bytes\n", sizeof(double));
    printf("   sizeof(uint8_t):  %zu byte\n", sizeof(uint8_t));
    printf("   sizeof(uint16_t): %zu bytes\n", sizeof(uint16_t));
    printf("   sizeof(uint32_t): %zu bytes\n", sizeof(uint32_t));
    printf("   sizeof(void*):    %zu bytes\n", sizeof(void*));
    
    printf("\nInterview preparation complete!\n");
    printf("Key topics covered:\n");
    printf("- Bit manipulation and register access\n");
    printf("- Memory management without malloc/free\n");
    printf("- Circular buffers for embedded systems\n");
    printf("- Data type awareness for memory optimization\n");
    printf("- Algorithms with embedded constraints\n");
    
    return 0;
}

/*
 * INTERVIEW QUESTIONS THIS CODE DEMONSTRATES:
 * 
 * 1. "Reverse the digits of a number" - print_digits_reverse()
 * 2. "Reverse bits in a 32-bit integer" - reverse_bits() 
 * 3. "Count number of set bits" - count_set_bits()
 * 4. "Find position of first set bit" - find_first_set_bit()
 * 5. "Check if number is power of 2" - is_power_of_2()
 * 6. "Convert big-endian to little-endian" - swap_bytes()
 * 7. "Implement a circular buffer" - circular_buffer_t functions
 * 8. "Memory management without malloc" - pool allocator
 * 9. "Explain data type sizes in embedded" - sizeof demonstrations
 * 10. "Show bit manipulation techniques" - Throughout all functions
 */