# C/C++ Programming Guide for Automotive Embedded Systems

## Table of Contents
1. [C Programming Fundamentals](#c-programming-fundamentals)
2. [Data Types and Memory](#data-types-and-memory)
3. [Control Structures](#control-structures)
4. [Advanced Data Types](#advanced-data-types)
5. [Functions and Scope](#functions-and-scope)
6. [Pointers and Memory Management](#pointers-and-memory-management)
7. [Hardware Communication Protocols](#hardware-communication-protocols)
8. [C++ Object-Oriented Programming](#c-object-oriented-programming)
9. [Automotive Examples](#automotive-examples)

---

## C Programming Fundamentals

### Data Types - Think of them as containers

Data types are like different sized boxes for storing different kinds of information:

```c
// Like different sized boxes for different items
int temperature = 25;        // 4-byte box for whole numbers (-40°C to 125°C)
char gear = 'P';            // 1-byte box for single character (Park, Reverse, Drive)
float speed = 65.5;         // 4-byte box for decimal numbers (65.5 km/h)
unsigned char brightness = 200; // 1-byte box for values 0-255 (LED brightness)
```

#### Data Type Sizes and Ranges
- **int** - 32 bit: -2³¹ to 2³¹-1
- **char** - 8 bit: -128 to +127 (signed) or 0-255 (unsigned)
- **short int** - 16 bit
- **long int** - 32/64 bit
- **float** - 32 bit
- **double** - 64 bit

### Variables vs Constants

```c
// Variables can change (like your speedometer reading)
int current_speed = 60;     // Speed changes as you drive
current_speed = 80;         // Now going faster

// Constants never change (like the max speed limit)
const int SPEED_LIMIT = 120;    // This never changes
const char ENGINE_ID = 'V';     // Engine type never changes
```

### Variable Naming Rules
1. Names can have [a-z], [A-Z]
2. Can have numbers [0-9] 
3. Can have special characters like "-", "_" only
4. Variable name cannot only have numbers
5. Should start with alphabet

---

## Data Types and Memory

### Primary Data Types
```c
unsigned char a;    // 0-255
signed char a;      // -128 to +127
unsigned int;       // 0 to 2³²-1  
signed int;         // -2³¹ to 2³¹-1
```

### Secondary/User-Defined Data Types

#### Arrays - Collection of similar elements
```c
// Like having 4 identical tire pressure sensors
int tire_pressure[4] = {32, 30, 31, 29}; // Front-left, front-right, rear-left, rear-right

// Check each tire
for(int i = 0; i < 4; i++) {
    if(tire_pressure[i] < 25) {
        printf("Tire %d is low!\n", i+1);
    }
}

// 2D Arrays - Matrix representation
char metro[4][10] = {
    {"Delhi"},
    {"Mumbai"}, 
    {"Kolkata"},
    {"Chennai"}
};

int matrix[2][2] = {{0,1}, {2,3}};
```

#### Structures - Grouping related data
```c
// Like a car's complete information in one package
struct Car {
    char make[20];      // "Toyota"
    char model[20];     // "Camry" 
    int year;          // 2023
    float mileage;     // 15000.5
    char color[10];    // "Blue"
};

struct Car my_car = {"Toyota", "Camry", 2023, 15000.5, "Blue"};
printf("I drive a %d %s %s\n", my_car.year, my_car.make, my_car.model);

// Student Record example
struct student {
    int roll;
    char name[100];
};
struct student student_rec[10];
```

#### Unions - Same memory, different interpretations
```c
// Like a dashboard display that can show different information in the same space
union Dashboard_Display {
    int speed;          // Show speed (65 km/h)
    float fuel;         // Show fuel level (45.5%)
    char gear;          // Show current gear ('D')
};

union Dashboard_Display display;
display.speed = 65;     // Display shows speed
// Now if you set display.fuel = 45.5, speed value is overwritten

// Memory size is limited to biggest data type
union my_union {
    int a;      // 4 bytes
    char b;     // 1 byte  
    float c;    // 4 bytes
};
// Total union size = 4 bytes (largest member)
```

#### Enumeration - Named constants
```c
#define REG_ADD1 0x8000
#define REG_ADD2 0x8001
#define PI 3.14

enum my_enum {
    REG_ADDR1 = 0x8000,
    REG_ADDR2
};

enum data {
    data1,          // 0
    data2,          // 1  
    data3 = 10,     // 10
    data4,          // 11
    data_n
};
```

---

## Control Structures

### Loops - Repetitive tasks

#### For Loop
```c
// Check all 4 tires (for loop - when you know how many times)
for(int tire = 1; tire <= 4; tire++) {
    printf("Checking tire %d pressure\n", tire);
}

// Infinite loop with break
for(int i = 0; ; i++) {
    printf("%d\n", i);
    if(!(i < 10))
        break;
}
```

#### While Loop
```c
// Keep engine running until ignition is off (while loop - condition based)
while(ignition_on == TRUE) {
    run_engine();
    check_sensors();
}

int loop = 0;
while(loop < 10) {
    printf("%d\n", loop++);
}
```

#### Do-While Loop
```c
int a = 2;
do {
    printf("Hello");
    a--;
} while(a <= 0);  // Executes at least once
```

### Conditional Execution

#### If-Else Statements
```c
// Traffic light decision
if(light_color == 'R') {
    stop_vehicle();
} else if(light_color == 'Y') {
    slow_down();
} else if(light_color == 'G') {
    proceed();
}

// Grade system using if-else ladder
if(marks >= 80)
    printf("Excellent");
else if(marks >= 60)
    printf("Good");
else if(marks >= 40)
    printf("Fair");
else
    printf("Fail");
```

#### Switch Statement
```c
switch(gear_position) {
    case 'P':
        printf("Park mode");
        break;
    case 'R':
        printf("Reverse mode");
        break;
    case 'N':
        printf("Neutral mode");
        break;
    case 'D':
        printf("Drive mode");
        break;
    default:
        printf("Unknown gear");
}
```

#### Break and Continue
```c
// Break - exit loop immediately
for(i = 0; i < 100; i++) {
    if((i % n) == 0) {
        printf("Got the right number");
        break;  // Exit the loop
    }
}

// Continue - skip to next iteration
for(i = 0; i < 100; i++) {
    if((i % 2) == 0) {
        continue;  // Skip even numbers
    }
    printf("Odd number: %d\n", i);
}
```

---

## Functions and Scope

### Function Basics
```c
// Function prototype
return_type function_name(type arg1, type arg2, ..., type argn);

// Like having a mechanic who can check any car's oil
int check_oil_level(char car_type) {
    if(car_type == 'S') {  // Sedan
        return 4;  // 4 liters
    } else if(car_type == 'T') {  // Truck  
        return 8;  // 8 liters
    }
    return 0;
}

// Use the function
int my_car_oil = check_oil_level('S');  // Returns 4
int truck_oil = check_oil_level('T');   // Returns 8
```

### Call by Value vs Call by Reference
```c
// Call by Value - function gets copy of data
int add(int a, int b) {
    return a + b;
}
int result = add(10, 30);

// Call by Reference - function gets address
void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int x = 5, y = 10;
printf("Before: x=%d, y=%d\n", x, y);  // x=5, y=10
swap(&x, &y);
printf("After: x=%d, y=%d\n", x, y);   // x=10, y=5
```

### Storage Classes and Variable Scope

#### Memory Sections
1. **Text** - Program code
2. **Stack** - Local variables
3. **Heap** - Dynamic allocation (malloc/calloc)
4. **Data** - Initialized global variables
5. **BSS** - Uninitialized global variables

```c
// Global variables
extern int global = 1;      // Initialized data section
static int data = 0;        // Initialized data section

int main() {
    int result;             // Local variable (stack)
    static int count = 0;   // Static local variable
    
    count++;                // Retains value between function calls
    return 0;
}

// Static variables - remember their value
void count_engine_starts() {
    static int start_count = 0;  // Initialized only once
    start_count++;
    printf("Engine started %d times\n", start_count);
}
```

---

## Pointers and Memory Management

### Pointer Basics
```c
// Like having someone's home address instead of visiting them
int fuel_level = 50;            // Fuel tank has 50 liters
int *fuel_pointer = &fuel_level; // Pointer holds the "address" of fuel_level

printf("Fuel: %d", *fuel_pointer); // Go to that address and get the value (50)

// Real automotive example: ECU communicating with sensors
int *sensor_address = (int*)0x8000;  // Address of temperature sensor register
int temp = *sensor_address;          // Read temperature from that memory location
```

### Pointer Arithmetic
```c
int x[10] = {1,2,3,4,5,6,7,8,9,0};
// x points to base address (0x1000)

printf("x = %p\n", x);          // 0x1000 (base address)
printf("x+1 = %p\n", x+1);      // 0x1004 (next int)
printf("&x[2] = %p\n", &x[2]);  // 0x1008

printf("*(x+4) = %d\n", *(x+4)); // Value at x[4] = 5

char *p = &a;  // a at location 1000
p++;           // Now points to 1001 (next byte)
p+1;           // Points to 1001 (for char, increment by 1)
```

### Arrays and Pointers
```c
char array[2];
// array name represents base address
// array == &array[0]
// array + 1 == &array[1]

// String handling
char *mystring = "Hi";          // String literal (constant)
char myarray[10] = "Hi";        // Array of characters
strcpy(myarray, "Hello");       // Copy string to array
```

### Pointer to Pointer
```c
int a = 10;                     // Value
int *ptr = &a;                  // Pointer to int (holds address of a)
int **p = &ptr;                 // Pointer to pointer (holds address of ptr)

printf("%d\n", a);              // 10 (value)
printf("%p\n", ptr);            // Address of a
printf("%d\n", *ptr);           // 10 (value through pointer)
printf("%p\n", p);              // Address of ptr
printf("%p\n", *p);             // Address of a (through pointer to pointer)
printf("%d\n", **p);            // 10 (value through pointer to pointer)
```

### Structure Pointers
```c
struct Engine {
    int rpm;
    char status;
};

struct Engine *engine_ptr;
struct Engine my_engine;

engine_ptr = &my_engine;

// Two ways to access structure members through pointer
my_engine.rpm = 3000;           // Direct access
engine_ptr->rpm = 3000;         // Pointer access (equivalent to (*engine_ptr).rpm)

printf("RPM: %d\n", engine_ptr->rpm);
```

---

## Hardware Communication Protocols

### UART - Simple two-wire communication
```c
// Like walkie-talkies between ECUs
// ECU1 talks to ECU2 using two wires: TX (transmit) and RX (receive)
char message[] = "Engine temp: 90C";
uart_send(message);  // Send temperature data to dashboard

// Flow control manages data transmission rate
```

### I2C - Two-wire protocol
```c
// Inter-Integrated Circuit
// SCL - Serial Clock
// SDA - Serial Data
// Half duplex, works at 100kHz & 400kHz

void read_temperature_sensor() {
    i2c_start();
    i2c_write_address(TEMP_SENSOR_ADDR);
    int temperature = i2c_read();
    i2c_stop();
}
```

### SPI - Serial Peripheral Interface
```c
// 4-wire communication protocol
// CLK  - Clock
// MOSI - Master Out Slave In
// MISO - Master In Slave Out  
// CS   - Chip Select
// Bidirectional communication

void spi_write_to_display(char data) {
    spi_select_device(DISPLAY_CS);
    spi_transfer(data);
    spi_deselect_device(DISPLAY_CS);
}
```

### CAN Bus - Controller Area Network
```c
// Like a conference call where multiple ECUs can talk
struct CAN_Message {
    int id;          // 0x123 (Engine ECU identifier)
    char data[8];    // "TEMP:90C" (actual message)
    int length;      // 8 (message length)
};

// Engine ECU broadcasts temperature
struct CAN_Message temp_msg = {0x123, "TEMP:90C", 8};
can_send(temp_msg);
```

---

## C++ Object-Oriented Programming

### Classes and Objects

#### Basic Class Structure
```cpp
// Like a blueprint for making cars
class Car {
private:
    int speed;          // Only Car's methods can change this
    bool engine_on;

public:
    void start_engine() {
        engine_on = true;
        cout << "Engine started!\n";
    }
    
    void set_speed(int new_speed) {
        if(new_speed >= 0 && new_speed <= 200) {  // Safety check
            speed = new_speed;
        }
    }
    
    int get_speed() {
        return speed;
    }
};

// Create actual cars from the blueprint
Car my_toyota;
Car my_honda;

my_toyota.start_engine();    // Start Toyota's engine
my_toyota.set_speed(60);     // Set Toyota's speed
```

#### Access Specifiers
- **public**: Anyone can access (like structure members)
- **private**: Only member functions of that class can access
- **protected**: Similar to private, but derived classes can access

### Constructor and Destructor
```cpp
class Engine {
private:
    int cylinders;
    bool running;

public:
    // Constructor - called when object is created
    Engine(int num_cylinders) : cylinders(num_cylinders), running(false) {
        printf("Engine with %d cylinders created\n", cylinders);
    }
    
    // Destructor - called when object is destroyed
    ~Engine() {
        printf("Engine destroyed\n");
        running = false;
    }
    
    void start() {
        running = true;
        printf("Engine started\n");
    }
};

Engine v6_engine(6);  // Constructor called
// Destructor called automatically when object goes out of scope
```

### Function Overloading
```cpp
class Calculator {
public:
    int add(int a, int b) {
        printf("Adding integers\n");
        return a + b;
    }
    
    float add(float a, float b) {
        printf("Adding floats\n");
        return a + b;
    }
    
    int add(int a, int b, int c) {
        printf("Adding three integers\n");
        return a + b + c;
    }
};

Calculator calc;
calc.add(5, 3);        // Calls int version
calc.add(5.5f, 3.2f);  // Calls float version
calc.add(1, 2, 3);     // Calls three-parameter version
```

### Inheritance
```cpp
// Base class - common features of all vehicles
class Vehicle {
protected:
    int wheels;
    string color;
public:
    void honk() { cout << "Beep beep!\n"; }
    void set_color(string c) { color = c; }
};

// Car inherits from Vehicle
class Car : public Vehicle {
public:
    Car() { wheels = 4; }  // Cars always have 4 wheels
    void open_trunk() { cout << "Trunk opened\n"; }
};

// Motorcycle inherits from Vehicle  
class Motorcycle : public Vehicle {
public:
    Motorcycle() { wheels = 2; }  // Motorcycles always have 2 wheels
    void pop_wheelie() { cout << "Wheelie!\n"; }
};

Car sedan;
Motorcycle bike;
sedan.honk();        // Both can honk (inherited)
bike.honk();         
sedan.open_trunk();  // Only car can open trunk
bike.pop_wheelie();  // Only motorcycle can pop wheelie
```

#### Types of Inheritance
1. **Single**: A → B
2. **Multiple**: A, B → C
3. **Multilevel**: A → B → C  
4. **Hierarchical**: A → B, A → C
5. **Hybrid**: Combination of above

### Virtual Functions and Polymorphism
```cpp
class Vehicle {
public:
    virtual void start() {  // Virtual allows override
        cout << "Vehicle starting...\n";
    }
};

class Car : public Vehicle {
public:
    void start() override {  // Override parent's method
        cout << "Car engine starting...\n";
    }
};

class ElectricCar : public Vehicle {
public:
    void start() override {
        cout << "Electric motor starting silently...\n";
    }
};

// Polymorphism - same code, different behavior
Vehicle* vehicles[] = {new Car(), new ElectricCar()};

for(int i = 0; i < 2; i++) {
    vehicles[i]->start();  // Calls the correct start() method for each type
}
// Output:
// Car engine starting...
// Electric motor starting silently...
```

---

## Automotive Examples

### Heated Seat Controller
```c
// From your HeatedSeat component
struct HeatedSeat {
    int temperature;        // Current temp (20-40°C)
    bool heating_enabled;   // On/off state
    int target_temp;        // Desired temperature
    int seat_position;      // Driver=1, Passenger=2
    int power_level;        // 1=Low, 2=Medium, 3=High
};

void update_heated_seat(struct HeatedSeat* seat) {
    if(seat->heating_enabled && seat->temperature < seat->target_temp) {
        // Turn on heating element
        turn_on_heater(seat->seat_position);
        seat->temperature++;
    } else if(seat->temperature >= seat->target_temp) {
        // Turn off heating element  
        turn_off_heater(seat->seat_position);
    }
}

// Usage
struct HeatedSeat driver_seat = {22, true, 25, 1, 2};
struct HeatedSeat passenger_seat = {20, false, 0, 2, 0};

update_heated_seat(&driver_seat);
```

### Engine Control Unit (ECU)
```c
struct EngineData {
    int rpm;                // Engine speed
    float temperature;      // Coolant temperature
    float fuel_flow;        // Fuel consumption rate
    bool ignition_on;       // Ignition status
    char error_codes[10];   // Diagnostic trouble codes
};

void process_engine_data(struct EngineData* engine) {
    // Safety checks
    if(engine->temperature > 100.0) {
        // Overheating protection
        reduce_power();
        activate_cooling_fan();
        strcpy(engine->error_codes, "P0217");  // Coolant temp high
    }
    
    if(engine->rpm > 6000) {
        // Rev limiter
        cut_fuel_injection();
        strcpy(engine->error_codes, "P0506");  // RPM too high
    }
}
```

### CAN Bus Message Processing
```c
#define ENGINE_ECU_ID    0x7E0
#define BRAKE_ECU_ID     0x7E1
#define AIRBAG_ECU_ID    0x7E2

struct CANMessage {
    uint16_t id;
    uint8_t data[8];
    uint8_t length;
    uint32_t timestamp;
};

void process_can_message(struct CANMessage* msg) {
    switch(msg->id) {
        case ENGINE_ECU_ID:
            // Extract engine RPM from bytes 0-1
            int rpm = (msg->data[0] << 8) | msg->data[1];
            printf("Engine RPM: %d\n", rpm);
            break;
            
        case BRAKE_ECU_ID:
            // Extract brake pressure from byte 2
            int pressure = msg->data[2];
            if(pressure > 200) {
                printf("Hard braking detected!\n");
                activate_abs();
            }
            break;
            
        case AIRBAG_ECU_ID:
            // Extract crash sensor data
            bool crash_detected = msg->data[0] & 0x01;
            if(crash_detected) {
                deploy_airbags();
            }
            break;
    }
}
```

### Safety-Critical Code Example
```c
// Following MISRA-C guidelines for automotive safety
typedef enum {
    SYSTEM_INIT = 0,
    SYSTEM_NORMAL,
    SYSTEM_WARNING, 
    SYSTEM_FAULT,
    SYSTEM_SHUTDOWN
} SystemState_t;

typedef struct {
    SystemState_t current_state;
    uint32_t fault_count;
    bool watchdog_fed;
    uint32_t last_heartbeat;
} SafetyMonitor_t;

// Defensive programming - always check inputs
SafetyResult_t check_system_safety(SafetyMonitor_t* monitor) {
    // Input validation
    if(monitor == NULL) {
        return SAFETY_ERROR_NULL_POINTER;
    }
    
    // Watchdog check
    if(!monitor->watchdog_fed) {
        monitor->fault_count++;
        return SAFETY_ERROR_WATCHDOG;
    }
    
    // Fault threshold check  
    if(monitor->fault_count > MAX_FAULT_COUNT) {
        monitor->current_state = SYSTEM_SHUTDOWN;
        return SAFETY_ERROR_TOO_MANY_FAULTS;
    }
    
    return SAFETY_OK;
}
```

### Bitwise Operations for Hardware Control
```c
// Control register manipulation
#define ENGINE_ENABLE_BIT    (1 << 0)   // Bit 0
#define FUEL_PUMP_BIT        (1 << 1)   // Bit 1  
#define IGNITION_BIT         (1 << 2)   // Bit 2
#define FAN_CONTROL_BIT      (1 << 3)   // Bit 3

uint32_t* CONTROL_REG = (uint32_t*)0x40000000;  // Memory-mapped register

void start_engine() {
    // Read current register value
    uint32_t reg_val = *CONTROL_REG;
    
    // Set engine enable bit
    reg_val |= ENGINE_ENABLE_BIT;
    
    // Set fuel pump bit
    reg_val |= FUEL_PUMP_BIT;
    
    // Set ignition bit
    reg_val |= IGNITION_BIT;
    
    // Write back to register
    *CONTROL_REG = reg_val;
}

void stop_engine() {
    uint32_t reg_val = *CONTROL_REG;
    
    // Clear engine enable bit
    reg_val &= ~ENGINE_ENABLE_BIT;
    
    // Clear ignition bit  
    reg_val &= ~IGNITION_BIT;
    
    *CONTROL_REG = reg_val;
}

// Check if cooling fan is on
bool is_fan_running() {
    return (*CONTROL_REG & FAN_CONTROL_BIT) != 0;
}
```

### Memory Management Best Practices
```c
// Dynamic memory allocation for sensor data
typedef struct {
    float* temperature_readings;
    float* pressure_readings;
    uint16_t sample_count;
    uint16_t max_samples;
} SensorDataBuffer_t;

SensorDataBuffer_t* create_sensor_buffer(uint16_t max_samples) {
    SensorDataBuffer_t* buffer = malloc(sizeof(SensorDataBuffer_t));
    if(buffer == NULL) {
        return NULL;  // Memory allocation failed
    }
    
    buffer->temperature_readings = malloc(max_samples * sizeof(float));
    buffer->pressure_readings = malloc(max_samples * sizeof(float));
    
    if(buffer->temperature_readings == NULL || buffer->pressure_readings == NULL) {
        // Clean up on failure
        free(buffer->temperature_readings);
        free(buffer->pressure_readings);
        free(buffer);
        return NULL;
    }
    
    buffer->sample_count = 0;
    buffer->max_samples = max_samples;
    
    return buffer;
}

void destroy_sensor_buffer(SensorDataBuffer_t* buffer) {
    if(buffer != NULL) {
        free(buffer->temperature_readings);
        free(buffer->pressure_readings);
        free(buffer);
    }
}
```

---

## Key Takeaways for Automotive Embedded Programming

1. **Safety First**: Always validate inputs and handle error conditions
2. **Memory Management**: Be careful with pointers and dynamic allocation
3. **Hardware Interface**: Use bitwise operations for register manipulation
4. **Communication**: Understand protocols like CAN, UART, I2C, SPI
5. **Real-time Constraints**: Code must execute within strict timing requirements
6. **Standards Compliance**: Follow MISRA-C guidelines and ISO 26262 safety standards

This guide provides the foundation for understanding C/C++ programming concepts essential for automotive embedded software development, with practical examples relevant to your vehicle control systems project.