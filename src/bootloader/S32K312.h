/**
 * @file S32K312.h 
 * @brief Basic S32K312 register definitions for bootloader
 * @version 1.0
 * @date 2026-02-04
 *
 * Minimal register definitions for S32K312 bootloader functionality
 * For full register definitions, use the official NXP SDK
 */

#ifndef S32K312_H
#define S32K312_H

#include "Std_Types.h"

/*==================================================================================================
*                                    ARM CORTEX-M7 CORE REGISTERS
==================================================================================================*/

/** System Control Block (SCB) */
typedef struct {
    volatile uint32 CPUID;      /* 0x000: CPU ID Register */
    volatile uint32 ICSR;       /* 0x004: Interrupt Control and State Register */
    volatile uint32 VTOR;       /* 0x008: Vector Table Offset Register */
    volatile uint32 AIRCR;      /* 0x00C: Application Interrupt and Reset Control Register */
    volatile uint32 SCR;        /* 0x010: System Control Register */
    volatile uint32 CCR;        /* 0x014: Configuration and Control Register */
    volatile uint32 SHPR[3];    /* 0x018-0x020: System Handler Priority Registers */
    volatile uint32 SHCSR;      /* 0x024: System Handler Control and State Register */
    volatile uint32 CFSR;       /* 0x028: Configurable Fault Status Register */
    volatile uint32 HFSR;       /* 0x02C: HardFault Status Register */
    volatile uint32 DFSR;       /* 0x030: Debug Fault Status Register */
    volatile uint32 MMFAR;      /* 0x034: MemManage Fault Address Register */
    volatile uint32 BFAR;       /* 0x038: BusFault Address Register */
} SCB_Type;

#define SCB_BASE            (0xE000ED00UL)
#define SCB                 ((SCB_Type *)SCB_BASE)

/** SysTick Timer */
typedef struct {
    volatile uint32 CTRL;       /* 0x000: Control and Status Register */
    volatile uint32 LOAD;       /* 0x004: Reload Value Register */
    volatile uint32 VAL;        /* 0x008: Current Value Register */
    volatile uint32 CALIB;      /* 0x00C: Calibration Value Register */
} SysTick_Type;

#define SysTick_BASE        (0xE000E010UL)
#define SysTick             ((SysTick_Type *)SysTick_BASE)

/* SysTick Control Register bit definitions */
#define SysTick_CTRL_ENABLE_Msk     (1UL << 0)
#define SysTick_CTRL_TICKINT_Msk    (1UL << 1)
#define SysTick_CTRL_CLKSOURCE_Msk  (1UL << 2)
#define SysTick_CTRL_COUNTFLAG_Msk  (1UL << 16)

/** Memory Protection Unit (MPU) */
typedef struct {
    volatile uint32 TYPE;       /* 0x000: MPU Type Register */
    volatile uint32 CTRL;       /* 0x004: MPU Control Register */
    volatile uint32 RNR;        /* 0x008: MPU Region Number Register */
    volatile uint32 RBAR;       /* 0x00C: MPU Region Base Address Register */
    volatile uint32 RASR;       /* 0x010: MPU Region Attribute and Size Register */
} MPU_Type;

#define MPU_BASE            (0xE000ED90UL)
#define MPU                 ((MPU_Type *)MPU_BASE)

/*==================================================================================================
*                                    S32K312 PERIPHERAL REGISTERS
==================================================================================================*/

/** System Clock Generator (SCG) */
typedef struct {
    volatile uint32 VERID;      /* 0x000: Version ID Register */
    volatile uint32 PARAM;      /* 0x004: Parameter Register */
    uint32 RESERVED0[2];
    volatile uint32 CSR;        /* 0x010: Clock Status Register */
    volatile uint32 RCCR;       /* 0x014: Run Clock Control Register */
    volatile uint32 VCCR;       /* 0x018: VLPR Clock Control Register */
    volatile uint32 HCCR;       /* 0x01C: HSRUN Clock Control Register */
    volatile uint32 CLKOUTCNFG; /* 0x020: SCG CLKOUT Configuration Register */
    uint32 RESERVED1[55];
    volatile uint32 SOSCCSR;    /* 0x100: System OSC Control Status Register */
    volatile uint32 SOSCDIV;    /* 0x104: System OSC Divide Register */
    volatile uint32 SOSCCFG;    /* 0x108: System OSC Configuration Register */
    uint32 RESERVED2[61];
    volatile uint32 SIRCCSR;    /* 0x200: Slow IRC Control Status Register */
    volatile uint32 SIRCDIV;    /* 0x204: Slow IRC Divide Register */
    volatile uint32 SIRCCFG;    /* 0x208: Slow IRC Configuration Register */
    uint32 RESERVED3[61];
    volatile uint32 FIRCCSR;    /* 0x300: Fast IRC Control Status Register */
    volatile uint32 FIRCDIV;    /* 0x304: Fast IRC Divide Register */
    volatile uint32 FIRCCFG;    /* 0x308: Fast IRC Configuration Register */
} SCG_Type;

#define SCG_BASE            (0x40064000UL)
#define SCG                 ((SCG_Type *)SCG_BASE)

/* SCG bit field definitions */
#define SCG_FIRCCSR_FIRCEN_MASK     (1UL << 0)
#define SCG_FIRCCSR_FIRCVLD_MASK    (1UL << 24)
#define SCG_RCCR_SCS(x)             ((x) << 24)
#define SCG_RCCR_DIVCORE(x)         ((x) << 16)
#define SCG_RCCR_DIVBUS(x)          ((x) << 4)
#define SCG_CSR_SCS_MASK            (0xF000000UL)
#define SCG_CSR_SCS(x)              ((x) << 24)

/** Peripheral Clock Control (PCC) */
typedef struct {
    volatile uint32 PCCn[128];  /* Peripheral Clock Control registers */
} PCC_Type;

#define PCC_BASE            (0x40065000UL)
#define PCC                 ((PCC_Type *)PCC_BASE)

/* PCC bit definitions */
#define PCC_PCCn_CGC_MASK           (1UL << 30)
#define PCC_PCCn_PCS(x)             ((x) << 24)

/* PCC indices for peripherals */
#define PCC_PORTB_INDEX             (49)
#define PCC_PORTC_INDEX             (50)

/** Port Control and Interrupts (PORT) */
typedef struct {
    volatile uint32 PCR[32];    /* Pin Control Registers */
    volatile uint32 GPCLR;      /* Global Pin Control Low Register */
    volatile uint32 GPCHR;      /* Global Pin Control High Register */
    uint32 RESERVED0[6];
    volatile uint32 ISFR;       /* Interrupt Status Flag Register */
} PORT_Type;

#define PORTA_BASE          (0x40049000UL)
#define PORTB_BASE          (0x4004A000UL)
#define PORTC_BASE          (0x4004B000UL)
#define PORTD_BASE          (0x4004C000UL)
#define PORTE_BASE          (0x4004D000UL)

#define PORTA               ((PORT_Type *)PORTA_BASE)
#define PORTB               ((PORT_Type *)PORTB_BASE)
#define PORTC               ((PORT_Type *)PORTC_BASE)
#define PORTD               ((PORT_Type *)PORTD_BASE)
#define PORTE               ((PORT_Type *)PORTE_BASE)

/* PORT PCR bit definitions */
#define PORT_PCR_MUX(x)             ((x) << 8)
#define PORT_PCR_PE_MASK            (1UL << 1)
#define PORT_PCR_PS_MASK            (1UL << 0)

/** General Purpose Input/Output (GPIO) */
typedef struct {
    volatile uint32 PSOR;       /* Port Set Output Register */
    volatile uint32 PCOR;       /* Port Clear Output Register */
    volatile uint32 PTOR;       /* Port Toggle Output Register */
    volatile uint32 PDIR;       /* Port Data Input Register */
    volatile uint32 PDDR;       /* Port Data Direction Register */
} GPIO_Type;

#define PTA_BASE            (0x400FF000UL)
#define PTB_BASE            (0x400FF040UL)
#define PTC_BASE            (0x400FF080UL)
#define PTD_BASE            (0x400FF0C0UL)
#define PTE_BASE            (0x400FF100UL)

#define PTA                 ((GPIO_Type *)PTA_BASE)
#define PTB                 ((GPIO_Type *)PTB_BASE)
#define PTC                 ((GPIO_Type *)PTC_BASE)
#define PTD                 ((GPIO_Type *)PTD_BASE)
#define PTE                 ((GPIO_Type *)PTE_BASE)

/** Low Power Universal Asynchronous Receiver/Transmitter (LPUART) */
typedef struct {
    volatile uint32 VERID;      /* Version ID Register */
    volatile uint32 PARAM;      /* Parameter Register */
    volatile uint32 GLOBAL;     /* LPUART Global Register */
    volatile uint32 PINCFG;     /* LPUART Pin Configuration Register */
    volatile uint32 BAUD;       /* LPUART Baud Rate Register */
    volatile uint32 STAT;       /* LPUART Status Register */
    volatile uint32 CTRL;       /* LPUART Control Register */
    volatile uint32 DATA;       /* LPUART Data Register */
    volatile uint32 MATCH;      /* LPUART Match Address Register */
    volatile uint32 MODIR;      /* LPUART Modem IrDA Register */
    volatile uint32 FIFO;       /* LPUART FIFO Register */
    volatile uint32 WATER;      /* LPUART Watermark Register */
} LPUART_Type;

#define LPUART0_BASE        (0x4006A000UL)
#define LPUART1_BASE        (0x4006B000UL)

#define LPUART0             ((LPUART_Type *)LPUART0_BASE)
#define LPUART1             ((LPUART_Type *)LPUART1_BASE)

/*==================================================================================================
*                                    CORE FUNCTIONS
==================================================================================================*/

/** 
 * @brief Disable global interrupts
 * @return Previous interrupt state
 */
static inline uint32 __disable_irq(void) {
    uint32 result;
    __asm volatile ("mrs %0, primask" : "=r" (result));
    __asm volatile ("cpsid i" : : : "memory");
    return result;
}

/**
 * @brief Enable global interrupts
 */
static inline void __enable_irq(void) {
    __asm volatile ("cpsie i" : : : "memory");
}

/**
 * @brief Set Main Stack Pointer
 * @param topOfMainStack New main stack pointer value
 */
static inline void __set_MSP(uint32 topOfMainStack) {
    __asm volatile ("msr msp, %0" : : "r" (topOfMainStack) : "sp");
}

/**
 * @brief Get Main Stack Pointer
 * @return Main stack pointer value
 */
static inline uint32 __get_MSP(void) {
    uint32 result;
    __asm volatile ("mrs %0, msp" : "=r" (result));
    return result;
}

/**
 * @brief Get Interrupt Program Status Register
 * @return IPSR value
 */
static inline uint32 __get_IPSR(void) {
    uint32 result;
    __asm volatile ("mrs %0, ipsr" : "=r" (result));
    return result;
}

/**
 * @brief Data Synchronization Barrier
 */
static inline void __DSB(void) {
    __asm volatile ("dsb 0xF" ::: "memory");
}

/**
 * @brief Instruction Synchronization Barrier  
 */
static inline void __ISB(void) {
    __asm volatile ("isb 0xF" ::: "memory");
}

/**
 * @brief No Operation
 */
static inline void __NOP(void) {
    __asm volatile ("nop");
}

/*==================================================================================================
*                                    SYSTEM FUNCTIONS
==================================================================================================*/

/**
 * @brief Configure SysTick timer
 * @param ticks Number of ticks between interrupts
 * @return 0 if successful, 1 if error
 */
static inline uint32 SysTick_Config(uint32 ticks) {
    if ((ticks - 1UL) > 0xFFFFFFUL) {
        return 1UL;  /* Reload value impossible */
    }
    
    SysTick->LOAD = (uint32)(ticks - 1UL);
    SysTick->VAL = 0UL;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
    return 0UL;
}

#endif /* S32K312_H */