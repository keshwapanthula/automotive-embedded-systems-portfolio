/*
 * Mock S32K312 definitions for x86 simulation
 * This file provides PC-compatible definitions for S32K312 registers
 * allowing compilation and testing without ARM toolchain
 */

#ifndef S32K312_MOCK_H
#define S32K312_MOCK_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

/* Mock ARM intrinsics for x86 compilation */
#define __disable_irq()     do { printf("[SIM] Interrupts disabled\n"); } while(0)
#define __set_MSP(val)      do { printf("[SIM] MSP set to 0x%08X\n", (unsigned int)(val)); } while(0)

/* Complete S32K312 register structures for compilation */
typedef struct { 
    volatile uint32_t FIRCCSR; 
    volatile uint32_t RCCR;
    volatile uint32_t CSR;
} SCG_Type;

typedef struct { 
    volatile uint32_t VTOR; 
} SCB_Type;

typedef struct { 
    volatile uint32_t CTRL; 
    volatile uint32_t LOAD; 
    volatile uint32_t VAL; 
} SysTick_Type;

typedef struct { 
    volatile uint32_t PCCn[128]; 
} PCC_Type;

typedef struct { 
    volatile uint32_t PDOR; 
    volatile uint32_t PSOR; 
    volatile uint32_t PCOR; 
    volatile uint32_t PTOR; 
    volatile uint32_t PDIR; 
    volatile uint32_t PDDR; 
} GPIO_Type;

typedef struct { 
    volatile uint32_t PCR[32]; 
} PORT_Type;

/* Mock peripheral base addresses */
#define SCG_BASE            0x40064000UL
#define SCB_BASE            0xE000ED00UL
#define SysTick_BASE        0xE000E010UL
#define PCC_BASE            0x40065000UL
#define GPIOB_BASE          0x400F0040UL
#define GPIOC_BASE          0x400F0080UL
#define PORTB_BASE          0x4004B000UL
#define PORTC_BASE          0x4004C000UL

/* Mock peripheral instances */
extern SCG_Type* const SCG;
extern SCB_Type* const SCB;
extern SysTick_Type* const SysTick;
extern PCC_Type* const PCC;
extern GPIO_Type* const GPIOB;
extern GPIO_Type* const GPIOC;
extern PORT_Type* const PORTB;
extern PORT_Type* const PORTC;
extern GPIO_Type* const PTB;    /* Alias for compatibility */
extern GPIO_Type* const PTC;    /* Alias for compatibility */

/* Mock register field definitions */
#define SCG_FIRCCSR_FIRCEN_MASK     0x1U
#define SCG_FIRCCSR_FIRCVLD_MASK    0x2U
#define SCG_RCCR_SCS(x)             ((x) << 24)
#define SCG_RCCR_DIVCORE(x)         ((x) << 16)
#define SCG_RCCR_DIVBUS(x)          ((x) << 4)
#define SCG_CSR_SCS_MASK            0x0F000000U
#define SCG_CSR_SCS(x)              ((x) << 24)
#define PORT_PCR_MUX(x)             ((x) << 8)
#define PORT_PCR_PE_MASK            0x2U
#define PORT_PCR_PS_MASK            0x1U
#define PCC_PCCn_CGC_MASK           0x40000000U
#define PCC_PORTB_INDEX             43
#define PCC_PORTC_INDEX             44

/* Mock application addresses for simulation */
#ifndef APPLICATION_START_ADDR
#define APPLICATION_START_ADDR      0x00010000UL
#endif

#endif /* S32K312_MOCK_H */