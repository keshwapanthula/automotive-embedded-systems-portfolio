/**
 * @file Compiler.h
 * @brief AUTOSAR Compiler Abstraction
 * @version 4.3.1
 * @date 2025
 * 
 * AUTOSAR Compiler-specific definitions and abstractions
 * Provides compiler-independent interface for memory management and function calls
 */

#ifndef COMPILER_H
#define COMPILER_H

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define COMPILER_VENDOR_ID                     43U
#define COMPILER_MODULE_ID                    198U
#define COMPILER_AR_RELEASE_MAJOR_VERSION       4U
#define COMPILER_AR_RELEASE_MINOR_VERSION       3U
#define COMPILER_AR_RELEASE_REVISION_VERSION    1U
#define COMPILER_SW_MAJOR_VERSION               1U
#define COMPILER_SW_MINOR_VERSION               0U
#define COMPILER_SW_PATCH_VERSION               0U

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/* Compiler identification */
#define _COMPILER_GCC                0x40U  
#define _COMPILER_IAR                0x41U
#define _COMPILER_ARM                0x42U
#define _COMPILER_COSMIC             0x43U
#define _COMPILER_DIAB               0x44U

/* Current compiler (GCC for this implementation) */
#define COMPILER                     _COMPILER_GCC

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/* Memory classes for variables */
#define AUTOMATIC                   /* Automatic storage duration */
#define STATIC                      static
#define NULL_PTR                    ((void*)0)

/* Memory classes for constants */
#define CONST(type, memclass)       const type

/* Memory classes for pointers */
#define P2VAR(ptrtype, memclass, ptrclass) \
                                    ptrtype *

#define P2CONST(ptrtype, memclass, ptrclass) \
                                    const ptrtype *
                                    
#define P2FUNC(rettype, ptrclass, fctname) \
                                    rettype (*fctname)

/* Variable definitions */
#define VAR(type, memclass)         type

/* Function definitions */
#define FUNC(rettype, memclass)     rettype

/* Function parameter definitions */  
#define PARAM(type, memclass)       type

/* Inline function definition */
#define INLINE                      static inline

/* Local inline function */
#define LOCAL_INLINE                static inline

/* Compiler abstraction for unused parameters */
#define COMPILER_UNUSED_PARAMETER(x)  ((void)(x))

/* Compiler abstraction for pragma */
#ifdef __GNUC__
    #define COMPILER_PACK_PUSH      __attribute__((packed))
    #define COMPILER_PACK_POP       
    #define COMPILER_ALIGN(x)       __attribute__((aligned(x)))
    #define COMPILER_NOINLINE       __attribute__((noinline))
    #define COMPILER_ALWAYS_INLINE  __attribute__((always_inline))
    #define COMPILER_WEAK           __attribute__((weak))
    #define COMPILER_NORETURN       __attribute__((noreturn))
    #define COMPILER_PURE           __attribute__((pure))
    #define COMPILER_CONST          __attribute__((const))
#else
    #define COMPILER_PACK_PUSH      
    #define COMPILER_PACK_POP       
    #define COMPILER_ALIGN(x)       
    #define COMPILER_NOINLINE       
    #define COMPILER_ALWAYS_INLINE  
    #define COMPILER_WEAK           
    #define COMPILER_NORETURN       
    #define COMPILER_PURE           
    #define COMPILER_CONST          
#endif

/* ISR category definitions */
#define ISR_CAT1                    1U
#define ISR_CAT2                    2U

/* ISR definition macro */
#define ISR(IsrName)                void IsrName(void)

/* Interrupt disable/enable */
#define DISABLE_ALL_INTERRUPTS()    __asm volatile("cpsid i" ::: "memory")
#define ENABLE_ALL_INTERRUPTS()     __asm volatile("cpsie i" ::: "memory")

#define SUSPEND_ALL_INTERRUPTS()    DISABLE_ALL_INTERRUPTS()
#define RESUME_ALL_INTERRUPTS()     ENABLE_ALL_INTERRUPTS()

/* Critical section macros */
#define SchM_Enter_ExclusiveArea()  DISABLE_ALL_INTERRUPTS()
#define SchM_Exit_ExclusiveArea()   ENABLE_ALL_INTERRUPTS()

/* Memory barrier */
#define MEMORY_BARRIER()            __asm volatile("" ::: "memory")

/* Data synchronization barrier */
#define DATA_SYNC_BARRIER()         __asm volatile("dsb" ::: "memory")

/* Instruction synchronization barrier */
#define INSTRUCTION_SYNC_BARRIER()  __asm volatile("isb" ::: "memory")

/* No operation */
#define NOP()                       __asm volatile("nop")

/* Breakpoint for debugging */
#define BREAKPOINT()                __asm volatile("bkpt #0")

/* Reset processor */
#define RESET_PROCESSOR()           __asm volatile("dsb; isb; svc #0")

/* Compiler version check */
#if defined(__GNUC__)
    #define COMPILER_VERSION_MAJOR  __GNUC__
    #define COMPILER_VERSION_MINOR  __GNUC_MINOR__
    #define COMPILER_VERSION_PATCH  __GNUC_PATCHLEVEL__
#else
    #define COMPILER_VERSION_MAJOR  0U
    #define COMPILER_VERSION_MINOR  0U
    #define COMPILER_VERSION_PATCH  0U
#endif

/* Section definitions for memory mapping */
#define START_SEC_CODE              /* Code section start */
#define STOP_SEC_CODE               /* Code section stop */
#define START_SEC_CONST             /* Const section start */  
#define STOP_SEC_CONST              /* Const section stop */
#define START_SEC_VAR               /* Variable section start */
#define STOP_SEC_VAR                /* Variable section stop */

/* Fast access memory sections */  
#define START_SEC_VAR_FAST_INIT     
#define STOP_SEC_VAR_FAST_INIT      
#define START_SEC_VAR_FAST_NO_INIT  
#define STOP_SEC_VAR_FAST_NO_INIT   

/* Safety-critical memory sections */ 
#define START_SEC_VAR_SAFETY_ASIL_D 
#define STOP_SEC_VAR_SAFETY_ASIL_D  

/* Shared memory sections */
#define START_SEC_VAR_SHARED        
#define STOP_SEC_VAR_SHARED         

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/* Function prototypes */

/**
 * @brief Get compiler version information
 * @param VersionInfo Pointer to version info structure
 */
/* Note: Std_VersionInfoType is defined in Std_Types.h */

/*==================================================================================================
*                                        INLINE FUNCTIONS
==================================================================================================*/

/**
 * @brief Inline function for compiler barrier
 */
INLINE void Compiler_Barrier(void)
{
    MEMORY_BARRIER();
}

/**
 * @brief Inline function for data synchronization barrier
 */  
INLINE void Compiler_DataSyncBarrier(void)
{
    DATA_SYNC_BARRIER();
}

/**
 * @brief Inline function for instruction synchronization barrier
 */
INLINE void Compiler_InstructionSyncBarrier(void)
{
    INSTRUCTION_SYNC_BARRIER();
}

#endif /* COMPILER_H */

/*==================================================================================================
*                                          END OF FILE
==================================================================================================*/