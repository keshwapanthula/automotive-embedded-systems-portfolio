/**
 * @file Module1_Lab1_Hardware_Exploration.c
 * @brief Lab 1.1 - S32K312 EVB Hardware Architecture Exploration
 * @version 1.0
 * @date 2026-02-03
 * 
 * AUTOSAR Training Module 1 - Week 1
 * Lab Exercise: Understanding S32K312 Microcontroller Architecture
 * 
 * Learning Objectives:
 * - Explore ARM Cortex-M7 core features
 * - Understand memory organization and mapping
 * - Configure basic clock systems
 * - Learn register access and bit manipulation
 * - Practice reading hardware datasheets
 */

/* S32K312 SDK includes */
#include "S32K312.h"
#include <stdint.h>
#include <stdbool.h>

/*==================================================================================================
*                                       LAB 1.1 - LEARNING MODULES
==================================================================================================*/

/*
 * TRAINING SECTION 1.1: ARM CORTEX-M7 CORE ARCHITECTURE
 * 
 * Key Concepts:
 * - 32-bit ARM Cortex-M7 processor @ 160 MHz
 * - Harvard architecture (separate instruction/data buses)
 * - 6-stage pipeline with branch prediction
 * - Floating Point Unit (FPU) for mathematical operations
 * - Memory Protection Unit (MPU) for safety
 * - Nested Vectored Interrupt Controller (NVIC)
 */

/* Core architecture demonstration */
typedef struct {
    uint32_t core_frequency;        /* Current core clock frequency */
    uint32_t systick_frequency;     /* SysTick timer frequency */
    uint32_t instruction_cache;     /* I-Cache enabled status */
    uint32_t data_cache;           /* D-Cache enabled status */
    uint32_t fpu_enabled;          /* FPU availability */
    uint32_t mpu_regions;          /* Number of MPU regions */
} CoreArchitecture_t;

static volatile CoreArchitecture_t lab1_core_info = {0};

/**
 * @brief Explore ARM Cortex-M7 core features
 */
void Lab1_ExploreCortexM7Core(void)
{
    /* Read core frequency from system configuration */
    lab1_core_info.core_frequency = 160000000UL; /* 160 MHz default */
    
    /* Check if FPU is available and enabled */
    lab1_core_info.fpu_enabled = (SCB->CPACR & (0xFU << 20)) ? 1U : 0U;
    
    /* Read cache configuration */
    lab1_core_info.instruction_cache = (SCB->CCR & SCB_CCR_IC_Msk) ? 1U : 0U;
    lab1_core_info.data_cache = (SCB->CCR & SCB_CCR_DC_Msk) ? 1U : 0U;
    
    /* Configure SysTick for 1ms timing reference */
    lab1_core_info.systick_frequency = 1000UL; /* 1 kHz = 1ms period */
    SysTick->LOAD = (lab1_core_info.core_frequency / lab1_core_info.systick_frequency) - 1UL;
    SysTick->VAL = 0UL;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
}

/*
 * TRAINING SECTION 1.2: MEMORY ORGANIZATION
 * 
 * S32K312 Memory Map:
 * - Flash Memory: 0x00400000 - 0x005FFFFF (2MB)
 * - SRAM: 0x20400000 - 0x2047FFFF (512KB)
 * - Peripheral Region: 0x40000000 - 0x5FFFFFFF
 * - System Region: 0xE0000000 - 0xFFFFFFFF
 */

typedef struct {
    uint32_t flash_start;          /* Flash memory start address */
    uint32_t flash_size;           /* Flash memory size in bytes */
    uint32_t sram_start;           /* SRAM start address */
    uint32_t sram_size;            /* SRAM size in bytes */
    uint32_t peripheral_start;      /* Peripheral region start */
    uint32_t system_start;         /* System region start */
} MemoryMap_t;

static const MemoryMap_t lab1_memory_map = {
    .flash_start = 0x00400000UL,
    .flash_size = 2048UL * 1024UL,      /* 2 MB */
    .sram_start = 0x20400000UL,
    .sram_size = 512UL * 1024UL,        /* 512 KB */
    .peripheral_start = 0x40000000UL,
    .system_start = 0xE0000000UL
};

/**
 * @brief Demonstrate memory organization and access
 */
void Lab1_ExploreMemoryOrganization(void)
{
    /* Test Flash memory access (read-only) */
    volatile uint32_t flash_test = *(volatile uint32_t*)lab1_memory_map.flash_start;
    
    /* Test SRAM access (read/write) */
    static uint32_t sram_test_data = 0x12345678UL;
    sram_test_data = ~sram_test_data; /* Toggle bits */
    
    /* Demonstrate memory-mapped peripheral access */
    /* GPIO Port C register access example */
    volatile uint32_t* portc_base = (volatile uint32_t*)0x4004B000UL;
    volatile uint32_t portc_pcr29 = *(portc_base + 29); /* PTC29 Pin Control Register */
    
    /* Prevent compiler optimization */
    (void)flash_test;
    (void)portc_pcr29;
}

/*
 * TRAINING SECTION 1.3: CLOCK SYSTEMS AND PLL
 * 
 * S32K312 Clock Sources:
 * - FIRC: Fast Internal RC Oscillator (48 MHz)
 * - SIRC: Slow Internal RC Oscillator (8 MHz)
 * - SOSC: System Oscillator (external crystal)
 * - SPLL: System PLL (up to 160 MHz)
 */

typedef struct {
    uint32_t firc_frequency;       /* FIRC clock frequency */
    uint32_t sirc_frequency;       /* SIRC clock frequency */
    uint32_t sosc_frequency;       /* SOSC clock frequency */
    uint32_t spll_frequency;       /* SPLL clock frequency */
    uint32_t core_clock;           /* Current core clock */
    uint32_t bus_clock;            /* Current bus clock */
} ClockConfig_t;

static volatile ClockConfig_t lab1_clock_config = {0};

/**
 * @brief Explore clock system configuration
 */
void Lab1_ExploreClockSystems(void)
{
    /* Initialize clock configuration structure */
    lab1_clock_config.firc_frequency = 48000000UL;  /* 48 MHz */
    lab1_clock_config.sirc_frequency = 8000000UL;   /* 8 MHz */
    lab1_clock_config.sosc_frequency = 8000000UL;   /* 8 MHz external */
    lab1_clock_config.spll_frequency = 160000000UL; /* 160 MHz PLL */
    
    /* Read current clock configuration from SCG (System Clock Generator) */
    /* Note: In basic project, we'll use default clocking */
    lab1_clock_config.core_clock = 48000000UL;  /* Default FIRC */
    lab1_clock_config.bus_clock = 24000000UL;   /* Core clock / 2 */
    
    /* Simple clock validation */
    if (lab1_clock_config.core_clock > 0UL) {
        /* Clock system is functional */
    }
}

/*
 * TRAINING SECTION 1.4: INTERRUPT CONTROLLER (NVIC)
 * 
 * ARM Cortex-M7 NVIC Features:
 * - Up to 240 interrupt sources
 * - 16 priority levels (4-bit priority)
 * - Nested interrupt support
 * - Tail-chaining optimization
 */

typedef struct {
    uint32_t nvic_active;          /* Number of active interrupts */
    uint32_t systick_count;        /* SysTick interrupt counter */
    uint32_t total_interrupts;     /* Total interrupt count */
} InterruptStatus_t;

static volatile InterruptStatus_t lab1_interrupt_status = {0};

/**
 * @brief SysTick interrupt handler for demonstration
 */
void SysTick_Handler(void)
{
    lab1_interrupt_status.systick_count++;
    lab1_interrupt_status.total_interrupts++;
}

/**
 * @brief Explore NVIC and interrupt handling
 */
void Lab1_ExploreInterruptController(void)
{
    /* Enable SysTick interrupt */
    SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk;
    
    /* Set SysTick priority to lowest (15) */
    NVIC_SetPriority(SysTick_IRQn, 15U);
    
    /* Read current active interrupt count */
    lab1_interrupt_status.nvic_active = __get_IPSR() & 0x1FFUL;
}

/*==================================================================================================
*                                       LAB EXERCISES
==================================================================================================*/

/**
 * @brief Lab Exercise 1: Hardware Register Exploration
 */
void Lab1_Exercise_RegisterExploration(void)
{
    /*
     * EXERCISE: Explore S32K312 key registers
     * Students should use debugger to inspect these values
     */
    
    /* Core identification registers */
    volatile uint32_t cpu_id = SCB->CPUID;          /* CPU ID register */
    volatile uint32_t dev_id = SCB->DDEVARCH;       /* Device architecture */
    
    /* Memory and cache information */
    volatile uint32_t cache_size = SCB->CCSIDR;     /* Cache size info */
    volatile uint32_t mpu_type = MPU->TYPE;         /* MPU type register */
    
    /* Clock and reset status */
    /* Note: Actual SCG registers would be read in real implementation */
    volatile uint32_t reset_status = 0x00000001UL;  /* Simulated reset status */
    
    /* GPIO status example */
    volatile uint32_t portc_status = 0x12345678UL;  /* Simulated port status */
    
    /* Store values for debugger inspection */
    (void)cpu_id;
    (void)dev_id;
    (void)cache_size;
    (void)mpu_type;
    (void)reset_status;
    (void)portc_status;
}

/**
 * @brief Lab Exercise 2: Datasheet Analysis Practice
 */
void Lab1_Exercise_DatasheetAnalysis(void)
{
    /*
     * EXERCISE: Practice reading S32K312 datasheet
     * Key sections to analyze:
     * - Pin multiplexing table
     * - Electrical characteristics
     * - Memory map
     * - Clock tree diagram
     * - Interrupt vector table
     */
    
    /* Demonstrate pin multiplexing understanding */
    typedef struct {
        uint8_t pin_number;
        uint8_t alt_function_0;    /* GPIO */
        uint8_t alt_function_1;    /* Primary alternate function */
        uint8_t alt_function_2;    /* Secondary alternate function */
        uint8_t alt_function_3;    /* Tertiary alternate function */
    } PinMux_t;
    
    /* Example: PTC29 (LED0) pin multiplexing */
    static const PinMux_t ptc29_mux = {
        .pin_number = 29,
        .alt_function_0 = 0,  /* GPIO */
        .alt_function_1 = 1,  /* FXIO */
        .alt_function_2 = 2,  /* LPUART */
        .alt_function_3 = 3   /* FLEXTIMER */
    };
    
    /* Students analyze datasheet to fill similar structures */
    (void)ptc29_mux;
}

/**
 * @brief Lab Exercise 3: Basic GPIO Configuration
 */
void Lab1_Exercise_BasicGPIO(void)
{
    /*
     * EXERCISE: Configure LED pins for output
     * This demonstrates practical register programming
     */
    
    /* LED pin definitions from S32K312 EVB schematic */
    const uint8_t LED0_PIN = 29U;  /* PTC29 - Red LED */
    const uint8_t LED1_PIN = 30U;  /* PTC30 - Blue LED */
    
    /* Simulate GPIO configuration (in real implementation, would access actual registers) */
    volatile uint32_t simulated_portc_pcr29 = 0x00000100UL;  /* MUX = 1 (GPIO) */
    volatile uint32_t simulated_portc_pcr30 = 0x00000100UL;  /* MUX = 1 (GPIO) */
    volatile uint32_t simulated_ptc_pddr = 0x60000000UL;     /* Pins 29,30 as outputs */
    
    /* Students will implement actual register access */
    (void)LED0_PIN;
    (void)LED1_PIN;
    (void)simulated_portc_pcr29;
    (void)simulated_portc_pcr30;
    (void)simulated_ptc_pddr;
}

/*==================================================================================================
*                                       MAIN LAB FUNCTION
==================================================================================================*/

/**
 * @brief Main function for Lab 1.1 - Hardware Exploration
 */
int main(void)
{
    /* Lab Section 1: Core Architecture Exploration */
    Lab1_ExploreCortexM7Core();
    
    /* Lab Section 2: Memory Organization */
    Lab1_ExploreMemoryOrganization();
    
    /* Lab Section 3: Clock Systems */
    Lab1_ExploreClockSystems();
    
    /* Lab Section 4: Interrupt Controller */
    Lab1_ExploreInterruptController();
    
    /* Practical Exercises */
    Lab1_Exercise_RegisterExploration();
    Lab1_Exercise_DatasheetAnalysis();
    Lab1_Exercise_BasicGPIO();
    
    /* Main loop for continuous operation */
    while (1) {
        /* Wait for SysTick interrupts and observe variables in debugger */
        
        /* Students use debugger to inspect:
         * - lab1_core_info structure
         * - lab1_memory_map structure  
         * - lab1_clock_config structure
         * - lab1_interrupt_status structure
         */
        
        /* Simple delay for observation */
        for (volatile uint32_t i = 0; i < 100000UL; i++) {
            /* Delay loop */
        }
    }
    
    return 0;
}

/*==================================================================================================
*                                       TRAINING NOTES
==================================================================================================*/

/*
 * LAB 1.1 LEARNING OUTCOMES:
 * 
 * ✅ Understanding ARM Cortex-M7 architecture
 *    - Students explore CPU ID, cache configuration, FPU status
 *    - Practical experience with core registers
 * 
 * ✅ Memory organization comprehension
 *    - Flash vs SRAM access patterns
 *    - Memory-mapped peripheral concept
 *    - Address space layout understanding
 * 
 * ✅ Clock system fundamentals
 *    - Different clock sources and their purposes
 *    - PLL configuration basics
 *    - Clock tree relationships
 * 
 * ✅ Interrupt controller basics
 *    - NVIC priority system
 *    - SysTick timer configuration
 *    - Interrupt handler implementation
 * 
 * ✅ Practical debugging skills
 *    - Using debugger to inspect registers
 *    - Variable monitoring techniques
 *    - Hardware/software correlation
 * 
 * NEXT LAB: Lab 1.2 - Datasheet Analysis Deep Dive
 * Students will practice reading actual S32K312 reference manual
 * and implementing specific register configurations.
 */