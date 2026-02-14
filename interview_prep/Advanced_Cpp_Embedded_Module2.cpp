/*
 * Advanced C++ for Embedded Systems - Interview Preparation
 * Module 2: Embedded-Friendly C++ Techniques
 * Target: S32K312 (ARM Cortex-M7)
 * 
 * This module demonstrates C++ concepts that are safe and beneficial for embedded systems
 * Focuses on zero-overhead abstractions and deterministic behavior
 */

#include "S32K312.h"
#include <stdint.h>
#include <cstddef>
#include <type_traits>

/* Disable exceptions and RTTI for embedded systems */
#pragma GCC optimize("-fno-exceptions -fno-rtti")

/* ============================================================================
 * SECTION 1: EMBEDDED-SAFE C++ FEATURES
 * ============================================================================ */

/* RAII (Resource Acquisition Is Initialization) for hardware resources */
class GpioPin {
private:
    uint32_t port_;
    uint32_t pin_;
    
public:
    /* Constructor - acquire resource */
    constexpr GpioPin(uint32_t port, uint32_t pin) 
        : port_(port), pin_(pin) {
        /* Enable GPIO clock and configure pin */
        enableGpioClock();
        configureAsOutput();
    }
    
    /* Destructor - release resource automatically */
    ~GpioPin() {
        /* Reset pin to safe state */
        set(false);
    }
    
    /* Delete copy operations to prevent resource duplication */
    GpioPin(const GpioPin&) = delete;
    GpioPin& operator=(const GpioPin&) = delete;
    
    /* Allow move operations for efficiency */
    GpioPin(GpioPin&& other) noexcept 
        : port_(other.port_), pin_(other.pin_) {
        other.port_ = 0;  /* Mark as moved */
        other.pin_ = 0;
    }
    
    /* Set pin state */
    void set(bool state) const {
        volatile uint32_t* gpio_base = reinterpret_cast<volatile uint32_t*>(
            0x400F0000 + port_ * 0x40);
        
        if (state) {
            *gpio_base |= (1U << pin_);
        } else {
            *gpio_base &= ~(1U << pin_);
        }
    }
    
    /* Toggle pin state */
    void toggle() const {
        volatile uint32_t* gpio_base = reinterpret_cast<volatile uint32_t*>(
            0x400F0000 + port_ * 0x40);
        *gpio_base ^= (1U << pin_);
    }
    
private:
    void enableGpioClock() const {
        /* Platform-specific clock enable code */
        /* This would be implemented based on S32K312 clock system */
    }
    
    void configureAsOutput() const {
        /* Configure pin as output with appropriate drive strength */
        /* Platform-specific GPIO configuration */
    }
};

/* ============================================================================
 * SECTION 2: TEMPLATE METAPROGRAMMING FOR COMPILE-TIME OPTIMIZATION
 * ============================================================================ */

/* Template-based register access with compile-time type safety */
template<uint32_t Address, typename T = uint32_t>
class Register {
private:
    volatile T* const reg_;
    
public:
    constexpr Register() : reg_(reinterpret_cast<volatile T*>(Address)) {}
    
    /* Read register value */
    T read() const {
        return *reg_;
    }
    
    /* Write register value */
    void write(T value) const {
        *reg_ = value;
    }
    
    /* Set specific bits */
    void setBits(T mask) const {
        *reg_ |= mask;
    }
    
    /* Clear specific bits */
    void clearBits(T mask) const {
        *reg_ &= ~mask;
    }
    
    /* Modify specific bit field */
    template<uint8_t Pos, uint8_t Width>
    void setField(T value) const {
        static_assert(Width <= sizeof(T) * 8, "Field width too large");
        static_assert(Pos + Width <= sizeof(T) * 8, "Field position invalid");
        
        constexpr T mask = ((1U << Width) - 1) << Pos;
        T reg_val = *reg_;
        reg_val &= ~mask;
        reg_val |= (value << Pos) & mask;
        *reg_ = reg_val;
    }
    
    /* Read specific bit field */
    template<uint8_t Pos, uint8_t Width>
    T getField() const {
        static_assert(Width <= sizeof(T) * 8, "Field width too large");
        static_assert(Pos + Width <= sizeof(T) * 8, "Field position invalid");
        
        constexpr T mask = ((1U << Width) - 1) << Pos;
        return (*reg_ & mask) >> Pos;
    }
};

/* Example register definitions */
using GPIOA_PDOR = Register<0x400F0040>;  /* Port A Data Output Register */
using GPIOA_PDIR = Register<0x400F0050>;  /* Port A Data Input Register */

/* ============================================================================
 * SECTION 3: CONSTEXPR FOR COMPILE-TIME CALCULATIONS
 * ============================================================================ */

/* Compile-time calculations for hardware configuration */
constexpr uint32_t calculateBaudRate(uint32_t clock_freq, uint32_t desired_baud) {
    return (clock_freq + (desired_baud / 2)) / desired_baud;
}

constexpr uint32_t calculateTimerPrescaler(uint32_t clock_freq, uint32_t target_freq) {
    return (clock_freq / target_freq) - 1;
}

/* Compile-time CRC calculation */
constexpr uint32_t crc32_table_entry(uint32_t index) {
    uint32_t crc = index;
    for (int i = 0; i < 8; ++i) {
        crc = (crc >> 1) ^ ((crc & 1) ? 0xEDB88320 : 0);
    }
    return crc;
}

/* Generate CRC table at compile time */
template<size_t N>
constexpr auto generateCrcTable() {
    std::array<uint32_t, N> table{};
    for (size_t i = 0; i < N; ++i) {
        table[i] = crc32_table_entry(i);
    }
    return table;
}

constexpr auto crc_table = generateCrcTable<256>();

/* ============================================================================
 * SECTION 4: TYPE-SAFE PERIPHERAL DRIVERS
 * ============================================================================ */

/* Strongly typed enums for hardware configuration */
enum class SpiMode : uint8_t {
    MODE_0 = 0,  /* CPOL=0, CPHA=0 */
    MODE_1 = 1,  /* CPOL=0, CPHA=1 */
    MODE_2 = 2,  /* CPOL=1, CPHA=0 */
    MODE_3 = 3   /* CPOL=1, CPHA=1 */
};

enum class SpiBitOrder : uint8_t {
    MSB_FIRST = 0,
    LSB_FIRST = 1
};

/* Template-based SPI driver with compile-time configuration */
template<uint32_t SpiBase, SpiMode Mode, SpiBitOrder BitOrder>
class SpiDriver {
private:
    using ControlReg = Register<SpiBase + 0x00>;
    using StatusReg = Register<SpiBase + 0x04>;
    using DataReg = Register<SpiBase + 0x08>;
    
    static constexpr uint32_t SPI_ENABLE = (1U << 0);
    static constexpr uint32_t SPI_MASTER = (1U << 1);
    
public:
    /* Initialize SPI with template parameters */
    static void initialize() {
        ControlReg ctrl_reg;
        
        /* Configure SPI mode at compile time */
        uint32_t config = SPI_ENABLE | SPI_MASTER;
        
        if constexpr (static_cast<uint8_t>(Mode) & 0x01) {
            config |= (1U << 2);  /* CPHA */
        }
        
        if constexpr (static_cast<uint8_t>(Mode) & 0x02) {
            config |= (1U << 3);  /* CPOL */
        }
        
        if constexpr (BitOrder == SpiBitOrder::LSB_FIRST) {
            config |= (1U << 4);  /* LSB first */
        }
        
        ctrl_reg.write(config);
    }
    
    /* Transmit data */
    static uint8_t transfer(uint8_t data) {
        DataReg data_reg;
        StatusReg status_reg;
        
        /* Write data to transmit */
        data_reg.write(data);
        
        /* Wait for transfer complete */
        while (!(status_reg.read() & (1U << 0))) {
            /* Wait for TX complete flag */
        }
        
        /* Return received data */
        return static_cast<uint8_t>(data_reg.read());
    }
};

/* Type aliases for different SPI configurations */
using SPI0_Mode0_MSB = SpiDriver<0x4002C000, SpiMode::MODE_0, SpiBitOrder::MSB_FIRST>;
using SPI1_Mode3_LSB = SpiDriver<0x4002D000, SpiMode::MODE_3, SpiBitOrder::LSB_FIRST>;

/* ============================================================================
 * SECTION 5: SMART POINTERS FOR EMBEDDED SYSTEMS
 * ============================================================================ */

/* Simplified unique_ptr for embedded systems (no dynamic allocation) */
template<typename T>
class unique_resource {
private:
    T* ptr_;
    
public:
    /* Constructor takes ownership */
    explicit unique_resource(T* ptr = nullptr) : ptr_(ptr) {}
    
    /* Destructor releases resource */
    ~unique_resource() {
        reset();
    }
    
    /* Delete copy operations */
    unique_resource(const unique_resource&) = delete;
    unique_resource& operator=(const unique_resource&) = delete;
    
    /* Move operations */
    unique_resource(unique_resource&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }
    
    unique_resource& operator=(unique_resource&& other) noexcept {
        if (this != &other) {
            reset();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }
    
    /* Access operators */
    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }
    T* get() const { return ptr_; }
    
    /* Release ownership */
    T* release() {
        T* temp = ptr_;
        ptr_ = nullptr;
        return temp;
    }
    
    /* Reset with new resource */
    void reset(T* ptr = nullptr) {
        if (ptr_) {
            delete ptr_;  /* Or custom deleter for embedded */
        }
        ptr_ = ptr;
    }
    
    /* Boolean conversion */
    explicit operator bool() const { return ptr_ != nullptr; }
};

/* ============================================================================
 * SECTION 6: EMBEDDED DESIGN PATTERNS
 * ============================================================================ */

/* Singleton pattern for hardware managers */
class SystemClockManager {
private:
    uint32_t core_frequency_;
    uint32_t peripheral_frequency_;
    
    /* Private constructor */
    SystemClockManager() : core_frequency_(80000000), peripheral_frequency_(40000000) {}
    
public:
    /* Delete copy operations */
    SystemClockManager(const SystemClockManager&) = delete;
    SystemClockManager& operator=(const SystemClockManager&) = delete;
    
    /* Get singleton instance */
    static SystemClockManager& getInstance() {
        static SystemClockManager instance;
        return instance;
    }
    
    /* Clock configuration methods */
    void configurePLL(uint32_t frequency) {
        core_frequency_ = frequency;
        /* Configure PLL hardware */
    }
    
    uint32_t getCoreFrequency() const { return core_frequency_; }
    uint32_t getPeripheralFrequency() const { return peripheral_frequency_; }
};

/* Observer pattern for event handling */
template<typename EventType>
class EventObserver {
public:
    virtual ~EventObserver() = default;
    virtual void onEvent(const EventType& event) = 0;
};

template<typename EventType, size_t MaxObservers = 8>
class EventSubject {
private:
    std::array<EventObserver<EventType>*, MaxObservers> observers_{};
    size_t observer_count_{0};
    
public:
    /* Register observer */
    bool addObserver(EventObserver<EventType>* observer) {
        if (observer_count_ < MaxObservers) {
            observers_[observer_count_++] = observer;
            return true;
        }
        return false;
    }
    
    /* Remove observer */
    bool removeObserver(EventObserver<EventType>* observer) {
        for (size_t i = 0; i < observer_count_; ++i) {
            if (observers_[i] == observer) {
                /* Shift remaining observers */
                for (size_t j = i; j < observer_count_ - 1; ++j) {
                    observers_[j] = observers_[j + 1];
                }
                observer_count_--;
                return true;
            }
        }
        return false;
    }
    
    /* Notify all observers */
    void notifyObservers(const EventType& event) {
        for (size_t i = 0; i < observer_count_; ++i) {
            observers_[i]->onEvent(event);
        }
    }
};

/* ============================================================================
 * SECTION 7: TEMPLATE SPECIALIZATION FOR HARDWARE VARIANTS
 * ============================================================================ */

/* Generic timer template */
template<uint32_t TimerBase>
class Timer {
public:
    static void start() {
        Register<TimerBase + 0x00> ctrl_reg;
        ctrl_reg.setBits(1U << 0);  /* Enable timer */
    }
    
    static void stop() {
        Register<TimerBase + 0x00> ctrl_reg;
        ctrl_reg.clearBits(1U << 0);  /* Disable timer */
    }
};

/* Template specialization for specific timer with advanced features */
template<>
class Timer<0x40038000> {  /* FTM0 base address */
public:
    static void start() {
        /* FTM-specific initialization */
        Register<0x40038000> ctrl_reg;
        Register<0x40038004> config_reg;
        
        /* Configure FTM with enhanced features */
        config_reg.write(0x00000001);  /* Enable enhanced features */
        ctrl_reg.setBits(1U << 0);      /* Start timer */
    }
    
    static void configurePWM(uint8_t channel, uint16_t duty_cycle) {
        /* FTM-specific PWM configuration */
        constexpr uint32_t channel_offset = 0x10 + (channel * 0x08);
        Register<0x40038000 + channel_offset> channel_reg;
        
        channel_reg.template setField<0, 16>(duty_cycle);
    }
};

/* ============================================================================
 * SECTION 8: PRACTICAL EMBEDDED C++ EXAMPLE
 * ============================================================================ */

/* Event types for demonstration */
struct ButtonEvent {
    uint8_t button_id;
    bool pressed;
};

struct TimerEvent {
    uint32_t timer_id;
    uint32_t elapsed_ms;
};

/* Example observer implementation */
class LedController : public EventObserver<ButtonEvent> {
private:
    GpioPin led_pin_;
    
public:
    LedController(uint32_t port, uint32_t pin) : led_pin_(port, pin) {}
    
    void onEvent(const ButtonEvent& event) override {
        if (event.button_id == 1) {
            led_pin_.set(event.pressed);
        }
    }
};

/* Main demonstration function */
void demonstrateEmbeddedCpp() {
    /* RAII resource management */
    GpioPin status_led(0, 12);  /* LED on port A, pin 12 */
    
    /* Template-based register access */
    GPIOA_PDOR output_reg;
    output_reg.setBits(1U << 13);  /* Set bit 13 */
    
    /* Compile-time calculations */
    constexpr uint32_t baud_div = calculateBaudRate(80000000, 115200);
    constexpr uint32_t timer_prescaler = calculateTimerPrescaler(80000000, 1000);
    
    /* Type-safe SPI configuration */
    SPI0_Mode0_MSB::initialize();
    uint8_t received = SPI0_Mode0_MSB::transfer(0xAA);
    
    /* Singleton pattern usage */
    auto& clock_mgr = SystemClockManager::getInstance();
    uint32_t freq = clock_mgr.getCoreFrequency();
    
    /* Observer pattern demonstration */
    EventSubject<ButtonEvent> button_events;
    LedController led_ctrl(0, 14);
    button_events.addObserver(&led_ctrl);
    
    /* Trigger event */
    ButtonEvent btn_event{1, true};
    button_events.notifyObservers(btn_event);
    
    /* Template specialization */
    Timer<0x40038000> ftm_timer;  /* Uses specialized version */
    ftm_timer.start();
    
    /* Use variables to prevent optimization */
    volatile uint32_t results[] = {baud_div, timer_prescaler, freq, received};
    (void)results;
}

/* ============================================================================
 * TECHNICAL INTERVIEW QUESTIONS COVERED:
 * 
 * 1. "How do you use C++ in embedded systems safely?"
 *    - Answer: RAII, constexpr, templates, no exceptions/RTTI
 * 
 * 2. "Implement RAII for hardware resource management"
 *    - Answer: Lines 19-76, GpioPin class with constructor/destructor
 * 
 * 3. "Show template metaprogramming for compile-time optimization"
 *    - Answer: Lines 78-133, Register template with compile-time checks
 * 
 * 4. "How do you achieve zero-overhead abstractions?"
 *    - Answer: Templates, constexpr, inline functions throughout
 * 
 * 5. "Design a type-safe peripheral driver"
 *    - Answer: Lines 164-222, SpiDriver template with strong typing
 * 
 * 6. "Implement embedded design patterns"
 *    - Answer: Lines 289-362, Singleton and Observer patterns
 * 
 * 7. "Show template specialization for hardware variants"
 *    - Answer: Lines 364-395, Timer specialization for different hardware
 * 
 * 8. "How do you avoid dynamic allocation in embedded C++?"
 *    - Answer: Stack allocation, placement new, custom allocators
 * ============================================================================ */