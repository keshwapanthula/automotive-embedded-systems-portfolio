# 🎯 CRITICAL C PROGRAMMING INTERVIEW QUESTIONS
## Senior AUTOSAR Integration Engineer - February 10, 2026

---

## 🔗 **POINTERS - CRITICAL INTERVIEW QUESTIONS**

### **Q1: Basic Pointer Concepts**
**Question:** "Explain the difference between `int *p` and `int **p`. Give an automotive example."

**Answer:**
```c
// Single pointer - points to an integer
int motor_speed = 2500;
int *speed_ptr = &motor_speed;

// Double pointer - points to a pointer
int *speed_sensor_ptr = &motor_speed;
int **speed_ptr_ptr = &speed_sensor_ptr;

// Automotive context: ECU address mapping
uint32_t *motor_control_register = (uint32_t*)0x40001000;  // Points to hardware register
uint32_t **register_table = &motor_control_register;       // Points to register pointer table
```

---

### **Q2: Pointer Arithmetic in Memory-Mapped IO**
**Question:** "How would you access consecutive PWM registers using pointer arithmetic?"

**Answer:**
```c
// PWM register base address  
#define PWM_BASE_ADDR    0x40002000
#define NUM_PWM_CHANNELS 3

typedef struct {
    volatile uint32_t duty_cycle;
    volatile uint32_t frequency; 
    volatile uint32_t control;
    volatile uint32_t status;
} PWM_Channel_t;

// Access PWM channels using pointer arithmetic
PWM_Channel_t *pwm_base = (PWM_Channel_t*)PWM_BASE_ADDR;

void configure_3phase_motor(uint16_t duty_u, uint16_t duty_v, uint16_t duty_w) {
    // Channel 0 (U phase)
    pwm_base[0].duty_cycle = duty_u;
    
    // Channel 1 (V phase) - pointer arithmetic
    (pwm_base + 1)->duty_cycle = duty_v;
    
    // Channel 2 (W phase)
    pwm_base[2].duty_cycle = duty_w;
}
```

---

### **Q3: Function Pointers for AUTOSAR Callbacks**
**Question:** "How would you implement callback functions for CAN message handling?"

**Answer:**
```c
// Function pointer type for CAN message callbacks
typedef void (*CAN_MsgCallback_t)(uint32_t msg_id, uint8_t *data, uint8_t length);

// CAN message handler structure
typedef struct {
    uint32_t msg_id;
    CAN_MsgCallback_t callback;
} CAN_Handler_t;

// Callback implementations
void motor_control_callback(uint32_t msg_id, uint8_t *data, uint8_t length) {
    if (msg_id == 0x100) {  // Motor control command
        uint16_t torque = (data[1] << 8) | data[0];
        uint16_t speed = (data[3] << 8) | data[2];
        // Process motor control
    }
}

void battery_status_callback(uint32_t msg_id, uint8_t *data, uint8_t length) {
    if (msg_id == 0x200) {  // Battery status
        uint16_t voltage = (data[1] << 8) | data[0];
        uint16_t current = (data[3] << 8) | data[2];
        // Process battery data
    }
}

// Handler table
CAN_Handler_t can_handlers[] = {
    {0x100, motor_control_callback},
    {0x200, battery_status_callback}
};

// Message dispatch using function pointers
void CAN_ProcessMessage(uint32_t msg_id, uint8_t *data, uint8_t length) {
    for (int i = 0; i < sizeof(can_handlers)/sizeof(CAN_Handler_t); i++) {
        if (can_handlers[i].msg_id == msg_id) {
            can_handlers[i].callback(msg_id, data, length);  // Call via function pointer
            break;
        }
    }
}
```

---

### **Q4: Const Pointers vs Pointer to Const**
**Question:** "Explain the difference and give AUTOSAR examples."

**Answer:**
```c
// 1. Pointer to constant data (can't modify data, can change pointer)
const int *safety_limits = &max_temperature;
safety_limits = &max_voltage;     // OK - can point to different variable
// *safety_limits = 100;          // ERROR - can't modify the data

// 2. Constant pointer (can't change pointer, can modify data)  
int * const current_sensor = &battery_current;
*current_sensor = 25;             // OK - can modify data
// current_sensor = &motor_current; // ERROR - can't change pointer

// 3. Constant pointer to constant data (can't change either)
const int * const SAFETY_THRESHOLD = &max_safe_temp;
// *SAFETY_THRESHOLD = 80;        // ERROR - can't modify data
// SAFETY_THRESHOLD = &other_val; // ERROR - can't change pointer

// AUTOSAR example: Configuration data
const AUTOSAR_Config_t * const ECU_CONFIG = &ecu_configuration;
```

---

### **Q5: Wild/Dangling Pointers in Safety-Critical Code**
**Question:** "How do you prevent dangling pointers in safety-critical automotive code?"

**Answer:**
```c
// Problem: Dangling pointer
void unsafe_function(void) {
    int local_var = 42;
    int *ptr = &local_var;
    // When function exits, ptr becomes dangling
}

// Solution 1: Always initialize pointers
int *motor_status_ptr = NULL;

// Solution 2: Check before use
void safe_motor_control(int *speed_ptr) {
    if (speed_ptr != NULL) {
        *speed_ptr = calculate_motor_speed();
    } else {
        // Handle error - report to diagnostic system
        report_safety_fault(POINTER_NULL_ERROR);
    }
}

// Solution 3: Use static/global for persistent data
static uint16_t motor_speed_data = 0;
int *get_motor_speed_ptr(void) {
    return &motor_speed_data;  // Safe - static variable persists
}

// ISO 26262 compliant pointer validation
#define VALIDATE_PTR(ptr, error_code) \
    do { \
        if ((ptr) == NULL) { \
            report_safety_error(error_code); \
            return SAFETY_ERROR; \
        } \
    } while(0)
```

---

## 🔄 **NUMBER REVERSAL ALGORITHMS**

### **Q6: Reverse Integer (Multiple Methods)**
**Question:** "Reverse a 32-bit integer. Handle overflow and show multiple approaches."

**Answer:**
```c
#include <limits.h>

// Method 1: Mathematical approach (most efficient for embedded)
int reverse_integer_math(int x) {
    int result = 0;
    
    while (x != 0) {
        int digit = x % 10;
        
        // Check for overflow before multiplication
        if (result > INT_MAX/10 || (result == INT_MAX/10 && digit > 7)) {
            return 0;  // Overflow
        }
        if (result < INT_MIN/10 || (result == INT_MIN/10 && digit < -8)) {
            return 0;  // Underflow  
        }
        
        result = result * 10 + digit;
        x /= 10;
    }
    
    return result;
}

// Method 2: String approach (shows string manipulation skills)
#include <string.h>

int reverse_integer_string(int x) {
    if (x == 0) return 0;
    
    char buffer[12];  // Enough for 32-bit int
    int is_negative = (x < 0);
    
    if (is_negative) x = -x;
    
    sprintf(buffer, "%d", x);
    
    // Reverse string
    int len = strlen(buffer);
    for (int i = 0; i < len/2; i++) {
        char temp = buffer[i];
        buffer[i] = buffer[len-1-i];
        buffer[len-1-i] = temp;
    }
    
    long result = atol(buffer);
    
    // Check overflow
    if (result > INT_MAX) return 0;
    
    return is_negative ? -result : result;
}

// Method 3: Automotive-specific (CAN message byte reversal)
uint32_t reverse_can_message_bytes(uint32_t can_data) {
    uint32_t result = 0;
    
    // Reverse byte order for different endianness
    result |= ((can_data & 0x000000FF) << 24);
    result |= ((can_data & 0x0000FF00) << 8);
    result |= ((can_data & 0x00FF0000) >> 8);
    result |= ((can_data & 0xFF000000) >> 24);
    
    return result;
}
```

---

### **Q7: Reverse Array In-Place**
**Question:** "Reverse an array of motor sensor readings without using extra memory."

**Answer:**
```c
// Reverse array in-place (O(1) space complexity)
void reverse_sensor_array(uint16_t *sensor_data, int size) {
    if (sensor_data == NULL || size <= 1) {
        return;  // Safety check
    }
    
    int start = 0;
    int end = size - 1;
    
    while (start < end) {
        // Swap using temporary variable
        uint16_t temp = sensor_data[start];
        sensor_data[start] = sensor_data[end];
        sensor_data[end] = temp;
        
        start++;
        end--;
    }
}

// Alternative: Swap without temporary variable (bit manipulation)
void reverse_array_bitwise(uint16_t *data, int size) {
    int start = 0, end = size - 1;
    
    while (start < end) {
        data[start] = data[start] ^ data[end];
        data[end] = data[start] ^ data[end];
        data[start] = data[start] ^ data[end];
        start++;
        end--;
    }
}

// AUTOSAR context: Reverse CAN message buffer
void reverse_can_buffer(uint8_t *can_msg, uint8_t length) {
    if (can_msg != NULL && length > 1) {
        for (int i = 0; i < length/2; i++) {
            uint8_t temp = can_msg[i];
            can_msg[i] = can_msg[length - 1 - i];
            can_msg[length - 1 - i] = temp;
        }
    }
}
```

---

## 💾 **STORAGE CLASS SPECIFIERS**

### **Q8: Storage Class Comparison**
**Question:** "Compare auto, static, extern, register storage classes in embedded context."

**Answer:**
```c
// 1. AUTO (default, stack-allocated, function scope)
void motor_control_task(void) {
    auto int local_counter = 0;  // 'auto' keyword optional
    // Allocated on stack, destroyed when function exits
    // Fast access, limited lifetime
}

// 2. STATIC (persistent, limited scope)
uint32_t get_motor_revolution_count(void) {
    static uint32_t revolution_count = 0;  // Initialized once, persists between calls
    revolution_count++;
    return revolution_count;
    // Stored in data segment, zero-initialized if not specified
}

// 3. EXTERN (global linkage, declared elsewhere)
extern volatile uint32_t system_tick_count;  // Defined in another file
extern void CAN_SendMessage(uint32_t id, uint8_t *data);  // Function declaration

// 4. REGISTER (hint for processor register)
void high_speed_calculation(void) {
    register uint32_t loop_counter;  // Hint to store in CPU register
    register float angle_rad;        // For frequently used variables
    // Compiler may ignore hint, no address operator (&) allowed
}

// AUTOSAR Examples:
// Global configuration (extern)
extern const AUTOSAR_Config_t ECU_Configuration;

// Module-internal state (static)
static CAN_State_t can_module_state = CAN_UNINIT;

// Interrupt counter (automatic)
void motor_position_interrupt(void) {
    uint16_t encoder_value = read_encoder();  // Auto storage
    process_position(encoder_value);
}
```

---

### **Q9: Static Variables in Multi-Threading**
**Question:** "How do static variables behave in AUTOSAR OS tasks?"

**Answer:**
```c
// Static variable shared between task calls
static uint8_t task_call_count = 0;

// Task implementation
TASK(MotorControlTask) {
    static uint32_t last_execution_time = 0;  // Persists between task activations
    
    uint32_t current_time = GetSystemTime();
    uint32_t delta_time = current_time - last_execution_time;
    
    // Static variables maintain state
    task_call_count++;
    
    // Critical section for shared static data
    DisableAllInterrupts();
    static float motor_angle_integral = 0.0f;
    motor_angle_integral += calculate_angle_delta(delta_time);
    EnableAllInterrupts();
    
    last_execution_time = current_time;
    
    TerminateTask();
}

// Thread-safe static initialization
uint32_t* get_error_counter(void) {
    static uint32_t error_count = 0;  // Thread-safe in most implementations
    static bool initialized = false;
    
    if (!initialized) {
        // One-time initialization
        error_count = read_error_count_from_eeprom();
        initialized = true;
    }
    
    return &error_count;
}
```

---

### **Q10: Register Storage Class Optimization**
**Question:** "When would you use register storage class in time-critical motor control?"

**Answer:**
```c
// High-frequency motor control ISR
void __attribute__((interrupt)) PWM_UpdateISR(void) {
    // Critical: This ISR runs every 50μs (20kHz PWM)
    
    register float angle_rad;           // CPU register for speed
    register uint32_t sector_calc;      // Frequently accessed
    register uint16_t duty_u, duty_v, duty_w;  // PWM outputs
    
    // Read motor position (register variable for speed)
    angle_rad = read_motor_angle_fast();
    
    // SVPWM calculation - time critical
    sector_calc = (uint32_t)(angle_rad * 3.0f / M_PI);
    
    switch (sector_calc % 6) {
        case 0:  // Sector 1
            duty_u = calculate_duty_cycle(angle_rad, 0);
            duty_v = calculate_duty_cycle(angle_rad, 2);
            duty_w = 0;
            break;
        // ... other sectors
    }
    
    // Update PWM registers (hardware)
    PWM_DUTY_U_REG = duty_u;
    PWM_DUTY_V_REG = duty_v;  
    PWM_DUTY_W_REG = duty_w;
    
    // Clear interrupt flag
    PWM_INT_FLAG = 1;
}

// When NOT to use register
void can_message_handler(void) {
    uint8_t message_buffer[8];  // Don't use register for arrays
    // register uint8_t *ptr;   // Don't use register for pointers you'll take address of
}
```

---

## 🎯 **RAPID FIRE POINTER QUESTIONS (30 seconds each)**

### **Q11-15: Quick Technical Questions**

**Q11:** "What does `char *p` vs `char* p` mean?"
**A:** "Both are identical - pointer to char. Spacing doesn't matter. `char *p, q;` makes p a pointer, q a char."

**Q12:** "What's the output: `int arr[5] = {1,2,3,4,5}; printf("%d", *(arr+2));`?"
**A:** "Output: 3. arr+2 points to third element, *(arr+2) dereferences it."

**Q13:** "How do you declare a pointer to a function returning int and taking int parameter?"
**A:** "`int (*func_ptr)(int);` or for callback: `int (*callback)(int param);`"

**Q14:** "What's wrong: `int *p; *p = 5;`?"
**A:** "p is uninitialized - undefined behavior. Should be: `int x; int *p = &x; *p = 5;`"

**Q15:** "Difference between `malloc()` and `calloc()`?"
**A:** "`malloc()` allocates uninitialized memory. `calloc()` allocates zero-initialized memory. In embedded: avoid both, use static allocation."

---

## 📝 **INTERVIEW TIPS**

### **For Pointer Questions:**
✅ **Always mention safety** - null pointer checks, bounds checking
✅ **Show embedded context** - memory-mapped registers, hardware access  
✅ **Mention MISRA-C** - automotive coding standards
✅ **Include const correctness** - readonly data protection

### **For Algorithm Questions:**
✅ **Discuss complexity** - O(n), O(1) space, time constraints
✅ **Show multiple methods** - demonstrates breadth of knowledge
✅ **Handle edge cases** - overflow, null inputs, boundary conditions
✅ **Connect to automotive** - sensor data, CAN messages, real-time constraints

### **For Storage Class Questions:**  
✅ **Memory segments** - stack, heap, data, BSS sections
✅ **AUTOSAR context** - task variables, shared data, configuration
✅ **Performance impact** - register optimization, cache effects
✅ **Thread safety** - static variables in multi-tasking environment

---

**🎯 PRACTICE THESE TONIGHT! TOMORROW YOU'LL DEMONSTRATE BOTH THEORETICAL KNOWLEDGE AND PRACTICAL AUTOMOTIVE APPLICATION! 🚗⚡**