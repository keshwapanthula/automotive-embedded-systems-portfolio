# Module 1 - Lab 1.1: S32K312 Hardware Exploration

## Learning Objectives
Students will understand the fundamental architecture of the S32K312 microcontroller and develop practical debugging skills essential for automotive embedded systems.

## Prerequisites
- Basic C programming knowledge
- Access to S32K312 EVB hardware
- S32DS IDE installation
- Understanding of binary/hexadecimal number systems

## Lab Duration
**3 hours** (including discussion and documentation)

## Equipment Required
- S32K312 EVB (S32K3-SK2-EVB)
- USB cable for OpenSDA connection
- S32DS IDE v3.5 or later
- S32K312 Reference Manual (RM)

---

## Part 1: Pre-Lab Preparation (30 minutes)

### 1.1 Datasheet Study Assignment
Before starting the lab, students must review:

**S32K312 Reference Manual - Key Sections:**
- Chapter 6: Memory Map
- Chapter 8: Clock Generation
- Chapter 14: GPIO
- Chapter 24: ARM Cortex-M7 Core

**Study Questions (Complete before lab):**
1. What is the total Flash memory size of S32K312?
2. List the four main clock sources available
3. How many GPIO ports does S32K312 have?
4. What is the maximum core frequency?

### 1.2 Development Environment Setup
```bash
# Verify S32DS installation
# Import project: File -> Import -> Existing Projects into Workspace
# Browse to: c:\Workspace Embedded\training\
# Select: Module1_Lab1_Hardware_Exploration
```

---

## Part 2: Core Architecture Exploration (45 minutes)

### 2.1 ARM Cortex-M7 Investigation

**Objective:** Understand the processor core features and capabilities.

**Instructions:**
1. Build and flash `Module1_Lab1_Hardware_Exploration.c`
2. Start debugging session
3. Set breakpoint at `Lab1_ExploreCortexM7Core()`
4. Step through the function and inspect variables

**Debug Tasks:**
```c
// In debugger, inspect these values:
lab1_core_info.core_frequency     // Expected: 160000000 (160 MHz)
lab1_core_info.fpu_enabled        // Expected: 1 (FPU available)
lab1_core_info.instruction_cache  // Check I-Cache status
lab1_core_info.data_cache         // Check D-Cache status
```

**Questions to Answer:**
1. What is the CPU ID register value? (`SCB->CPUID`)
2. Is the FPU enabled by default?
3. What is the SysTick reload value for 1ms timing?

### 2.2 Register Analysis Exercise

**Manual Register Reading:**
```c
// Add these lines in debugger console:
// Read CPU ID Register
p/x SCB->CPUID
// Read Cache Size ID Register  
p/x SCB->CCSIDR
// Read MPU Type Register
p/x MPU->TYPE
```

**Documentation Task:**
Create a register analysis table:

| Register | Address | Value | Meaning |
|----------|---------|--------|---------|
| CPUID | 0xE000ED00 | 0x411FC270 | ARM Cortex-M7 r1p0 |
| CCSIDR | 0xE000ED80 | [Student fills] | Cache characteristics |
| MPU_TYPE | 0xE000ED90 | [Student fills] | MPU regions available |

---

## Part 3: Memory Organization Study (45 minutes)

### 3.1 Memory Map Exploration

**Objective:** Understand S32K312 memory layout and access patterns.

**Practical Exercise:**
1. Set breakpoint at `Lab1_ExploreMemoryOrganization()`
2. Examine memory regions using debugger Memory Browser

**Memory Browser Tasks:**
```bash
# In S32DS Memory Browser, navigate to:
0x00400000  # Flash memory start - observe program code
0x20400000  # SRAM start - observe variable storage  
0x4004B000  # PORTC base - observe peripheral registers
0xE0000000  # System region - observe ARM core peripherals
```

### 3.2 Memory Access Patterns

**Flash Memory Analysis:**
- Navigate to flash start address
- Identify vector table
- Locate your main() function

**SRAM Analysis:**  
- Locate `sram_test_data` variable
- Observe stack pointer location
- Check heap area availability

**Peripheral Memory:**
- Examine GPIO register layout
- Understand memory-mapped I/O concept

**Documentation:**
Draw memory map diagram showing:
- Flash region (size, purpose)
- SRAM region (stack, heap, variables)
- Peripheral region examples
- System region (ARM core)

---

## Part 4: Clock System Investigation (45 minutes)

### 4.1 Clock Source Analysis

**Objective:** Understand S32K312 clocking architecture.

**Investigation Steps:**
1. Set breakpoint at `Lab1_ExploreClockSystems()`
2. Examine `lab1_clock_config` structure
3. Use debugger to read SCG (System Clock Generator) registers

**Clock Exploration Tasks:**
```c
// In debugger, examine clock configuration:
lab1_clock_config.firc_frequency  // Fast IRC: 48 MHz
lab1_clock_config.sirc_frequency  // Slow IRC: 8 MHz  
lab1_clock_config.sosc_frequency  // System oscillator: 8 MHz
lab1_clock_config.spll_frequency  // PLL output: 160 MHz
```

### 4.2 Clock Measurement Exercise

**SysTick Timing Verification:**
1. Enable SysTick interrupt
2. Count interrupts over known time period
3. Calculate actual frequency

**Measurement Code:**
```c
// Add to main loop for timing measurement:
static uint32_t start_count = 0;
static uint32_t end_count = 0;
static bool timing_started = false;

if (!timing_started) {
    start_count = lab1_interrupt_status.systick_count;
    timing_started = true;
    // Wait exactly 10 seconds, then check end_count
}
```

**Calculate:** 
- Expected SysTick count in 10 seconds: 10,000
- Actual count: [Student measures]
- Frequency accuracy: (Actual/Expected) × 100%

---

## Part 5: Interrupt System Practice (30 minutes)

### 5.1 NVIC Configuration

**Objective:** Understand interrupt priority and handling.

**Tasks:**
1. Monitor `lab1_interrupt_status` during execution
2. Observe SysTick interrupt behavior
3. Check interrupt priority settings

**Interrupt Monitoring:**
```c
// Watch these variables in live debug:
lab1_interrupt_status.systick_count     // Increments every 1ms
lab1_interrupt_status.total_interrupts  // Total interrupt count
lab1_interrupt_status.nvic_active      // Current active interrupt
```

### 5.2 Priority System Investigation

**Priority Analysis:**
- SysTick priority: 15 (lowest)
- Available priority levels: 0-15
- Nested interrupt capability

**Experiment:**
1. Change SysTick priority to 0 (highest)
2. Observe behavior difference
3. Restore to priority 15

---

## Part 6: Practical Exercises (30 minutes)

### 6.1 Register Exploration Challenge

**Task:** Complete the register analysis in `Lab1_Exercise_RegisterExploration()`

**Instructions:**
1. Use debugger to read actual register values
2. Document findings in lab notebook
3. Compare with expected values from reference manual

### 6.2 GPIO Basic Configuration

**Task:** Implement actual GPIO configuration for LEDs

**Challenge:**
```c
// Replace simulated values with real register access:
// 1. Enable PORTC clock
// 2. Configure PTC29 as GPIO output  
// 3. Configure PTC30 as GPIO output
// 4. Set initial LED states
```

**Verification:**
- LED0 (Red) should be controllable
- LED1 (Blue) should be controllable  
- Measure actual pin voltages with multimeter

---

## Assessment Criteria

### Technical Understanding (40%)
- Accurate register value interpretation
- Correct memory map understanding  
- Clock system comprehension
- Interrupt mechanism knowledge

### Practical Skills (40%)
- Effective debugger usage
- Successful code modification
- Hardware measurement accuracy
- Problem-solving approach

### Documentation (20%)
- Complete lab notebook
- Accurate drawings/diagrams
- Professional presentation
- Reflection on learning outcomes

---

## Deliverables

### Lab Report Requirements
1. **Pre-lab questionnaire answers**
2. **Register analysis table** (completed)
3. **Memory map diagram** (hand-drawn or digital)
4. **Clock measurement results** with calculations
5. **GPIO configuration code** (working implementation)
6. **Reflection summary** (200 words maximum)

### Code Deliverable
- Modified `Module1_Lab1_Hardware_Exploration.c` with:
  - Actual GPIO register access
  - Additional measurement code
  - Personal comments explaining understanding

---

## Common Issues & Troubleshooting

### Build Errors
- **Issue:** Missing S32K312.h
- **Solution:** Verify SDK installation and include paths

### Debug Connection  
- **Issue:** Cannot connect to target
- **Solution:** Check OpenSDA driver and USB connection

### Register Access
- **Issue:** BusFault on peripheral access
- **Solution:** Ensure clock is enabled before accessing peripheral

### Timing Inaccuracy
- **Issue:** SysTick count doesn't match expected
- **Solution:** Verify core clock frequency configuration

---

## Next Lab Preview

**Lab 1.2: Advanced Datasheet Analysis**
- Deep dive into S32K312 reference manual
- Pin multiplexing configuration
- Electrical characteristics analysis
- Power management basics

**Preparation Required:**
- Complete datasheet reading assignment
- Practice with pin control register (PCR) calculations
- Review alternating function selection tables

---

## Additional Resources

### Reference Documents
- S32K3XX Reference Manual (NXP)
- ARM Cortex-M7 Technical Reference Manual
- S32DS IDE User Guide
- S32K312 EVB User Guide

### Online Resources
- NXP Community Forums
- ARM Developer Documentation
- Automotive Electronics Tutorials
- AUTOSAR Architecture Guides

**Lab completion time: 3 hours**
**Success criteria: All exercises completed with 80% accuracy**