/**
 * @file Module2_Lab1_Embedded_C_Fundamentals.c
 * @brief Module 2 - Lab 2.1: Advanced Embedded C Programming for Automotive Systems
 * @version 1.0
 * @date 2026-02-03
 * 
 * AUTOSAR Training Module 2 - Week 3
 * Lab Exercise: Embedded C Programming with MISRA-C Compliance
 * 
 * Learning Objectives:
 * - Master embedded C programming techniques
 * - Apply MISRA-C guidelines for safety-critical code
 * - Implement efficient memory management
 * - Practice interrupt-safe programming
 * - Develop automotive-grade error handling
 */

/* Standard includes for embedded systems */
#include "S32K312.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/*==================================================================================================
*                                    MISRA-C COMPLIANCE TRAINING
==================================================================================================*/

/*
 * TRAINING SECTION 2.1: MISRA-C FUNDAMENTAL RULES
 * 
 * Key MISRA-C Rules for Automotive Software:
 * - Rule 1.3: No undefined behavior
 * - Rule 8.2: Function types shall be in prototype form with named parameters
 * - Rule 9.1: The value of an object with automatic storage duration shall not be read before assignment
 * - Rule 10.1: Operands shall not be of an inappropriate essential type
 * - Rule 11.3: A cast shall not be performed between a pointer to object type and a pointer to a different object type
 * - Rule 17.8: A function parameter should not be modified
 * - Rule 21.3: The memory allocation and deallocation functions of stdlib.h shall not be used
 */

/* MISRA-C compliant type definitions */
typedef uint8_t  Automotive_U8;    /* Unsigned 8-bit integer */
typedef uint16_t Automotive_U16;   /* Unsigned 16-bit integer */
typedef uint32_t Automotive_U32;   /* Unsigned 32-bit integer */
typedef int8_t   Automotive_S8;    /* Signed 8-bit integer */
typedef int16_t  Automotive_S16;   /* Signed 16-bit integer */
typedef int32_t  Automotive_S32;   /* Signed 32-bit integer */
typedef bool     Automotive_Bool;  /* Boolean type */

/* MISRA-C compliant constants */
#define AUTOMOTIVE_TRUE     ((Automotive_Bool)true)
#define AUTOMOTIVE_FALSE    ((Automotive_Bool)false)
#define AUTOMOTIVE_NULL     ((void*)0)

/* Return status enumeration - MISRA-C Rule 8.2 compliant */
typedef enum {
    AUTOMOTIVE_E_OK = 0U,
    AUTOMOTIVE_E_NOT_OK = 1U,
    AUTOMOTIVE_E_PARAM_INVALID = 2U,
    AUTOMOTIVE_E_TIMEOUT = 3U,
    AUTOMOTIVE_E_BUSY = 4U
} Automotive_ResultType;

/**
 * @brief MISRA-C compliant function example
 * @param[in] input_value Input parameter (Rule 17.8: not modified)
 * @param[out] output_value Pointer to output result
 * @return Automotive_ResultType Operation result
 */
static Automotive_ResultType Lab2_MisraCompliantFunction(
    const Automotive_U16 input_value,
    Automotive_U32* const output_value
)
{
    Automotive_ResultType result = AUTOMOTIVE_E_OK;
    
    /* MISRA-C Rule 1.3: Check for null pointer before use */
    if (AUTOMOTIVE_NULL != output_value) {
        /* MISRA-C Rule 10.1: Appropriate essential type operations */
        *output_value = (Automotive_U32)input_value * 2U;
    } else {
        result = AUTOMOTIVE_E_PARAM_INVALID;
    }
    
    return result;
}

/*
 * TRAINING SECTION 2.2: MEMORY MANAGEMENT FOR EMBEDDED SYSTEMS
 * 
 * Automotive Memory Management Principles:
 * - No dynamic allocation (malloc/free prohibited)
 * - Static allocation with compile-time size determination
 * - Stack usage monitoring and control
 * - Memory protection and bounds checking
 */

/* Static memory pools - no dynamic allocation */
#define AUTOMOTIVE_BUFFER_SIZE_SMALL    (64U)
#define AUTOMOTIVE_BUFFER_SIZE_MEDIUM   (256U)
#define AUTOMOTIVE_BUFFER_SIZE_LARGE    (1024U)

/* Static buffer pool structure */
typedef struct {
    Automotive_U8 data[AUTOMOTIVE_BUFFER_SIZE_MEDIUM];
    Automotive_U16 used_size;
    Automotive_Bool is_allocated;
    Automotive_U32 allocation_timestamp;
} AutomotiveBuffer_Type;

/* Static buffer pool - MISRA-C Rule 21.3 compliant */
static AutomotiveBuffer_Type lab2_static_buffers[4] = {
    {{0}, 0U, AUTOMOTIVE_FALSE, 0U},
    {{0}, 0U, AUTOMOTIVE_FALSE, 0U},
    {{0}, 0U, AUTOMOTIVE_FALSE, 0U},
    {{0}, 0U, AUTOMOTIVE_FALSE, 0U}
};

/**
 * @brief Allocate buffer from static pool
 * @param[in] requested_size Required buffer size in bytes
 * @param[out] buffer_handle Pointer to allocated buffer handle
 * @return Automotive_ResultType Allocation result
 */
static Automotive_ResultType Lab2_AllocateStaticBuffer(
    const Automotive_U16 requested_size,
    AutomotiveBuffer_Type** const buffer_handle
)
{
    Automotive_ResultType result = AUTOMOTIVE_E_NOT_OK;
    Automotive_U8 buffer_index;
    
    /* Validate input parameters */
    if ((AUTOMOTIVE_NULL != buffer_handle) && (requested_size <= AUTOMOTIVE_BUFFER_SIZE_MEDIUM)) {
        /* Search for available buffer */
        for (buffer_index = 0U; buffer_index < 4U; buffer_index++) {
            if (AUTOMOTIVE_FALSE == lab2_static_buffers[buffer_index].is_allocated) {
                /* Allocate buffer */
                lab2_static_buffers[buffer_index].is_allocated = AUTOMOTIVE_TRUE;
                lab2_static_buffers[buffer_index].used_size = requested_size;
                lab2_static_buffers[buffer_index].allocation_timestamp = SysTick->VAL; /* Simple timestamp */
                
                *buffer_handle = &lab2_static_buffers[buffer_index];
                result = AUTOMOTIVE_E_OK;
                break; /* Exit loop after successful allocation */
            }
        }
    } else {
        result = AUTOMOTIVE_E_PARAM_INVALID;
    }
    
    return result;
}

/**
 * @brief Release buffer back to static pool
 * @param[in] buffer_handle Handle to buffer to be released
 * @return Automotive_ResultType Release result
 */
static Automotive_ResultType Lab2_ReleaseStaticBuffer(
    AutomotiveBuffer_Type* const buffer_handle
)
{
    Automotive_ResultType result = AUTOMOTIVE_E_PARAM_INVALID;
    
    if (AUTOMOTIVE_NULL != buffer_handle) {
        /* Clear buffer data for security */
        for (Automotive_U16 i = 0U; i < AUTOMOTIVE_BUFFER_SIZE_MEDIUM; i++) {
            buffer_handle->data[i] = 0U;
        }
        
        /* Release buffer */
        buffer_handle->is_allocated = AUTOMOTIVE_FALSE;
        buffer_handle->used_size = 0U;
        buffer_handle->allocation_timestamp = 0U;
        
        result = AUTOMOTIVE_E_OK;
    }
    
    return result;
}

/*
 * TRAINING SECTION 2.3: INTERRUPT-SAFE PROGRAMMING
 * 
 * Automotive Interrupt Safety Requirements:
 * - Atomic operations for shared data
 * - Critical section protection
 * - Interrupt priority management
 * - Re-entrant function design
 */

/* Shared data structure requiring atomic access */
typedef struct {
    volatile Automotive_U32 counter;
    volatile Automotive_U16 error_flags;
    volatile Automotive_Bool system_active;
} AutomotiveSharedData_Type;

static AutomotiveSharedData_Type lab2_shared_data = {
    .counter = 0U,
    .error_flags = 0U,
    .system_active = AUTOMOTIVE_FALSE
};

/* Critical section macros for interrupt safety */
#define AUTOMOTIVE_ENTER_CRITICAL()  __disable_irq()
#define AUTOMOTIVE_EXIT_CRITICAL()   __enable_irq()

/**
 * @brief Atomic increment operation
 * @param[in,out] counter_ptr Pointer to counter variable
 */
static void Lab2_AtomicIncrement(volatile Automotive_U32* const counter_ptr)
{
    if (AUTOMOTIVE_NULL != counter_ptr) {
        AUTOMOTIVE_ENTER_CRITICAL();
        (*counter_ptr)++;
        AUTOMOTIVE_EXIT_CRITICAL();
    }
}

/**
 * @brief Thread-safe data update function
 * @param[in] new_error_flags New error flag values
 * @param[in] system_state New system state
 */
static void Lab2_UpdateSharedDataSafely(
    const Automotive_U16 new_error_flags,
    const Automotive_Bool system_state
)
{
    AUTOMOTIVE_ENTER_CRITICAL();
    
    /* Update multiple shared variables atomically */
    lab2_shared_data.error_flags = new_error_flags;
    lab2_shared_data.system_active = system_state;
    lab2_shared_data.counter++;
    
    AUTOMOTIVE_EXIT_CRITICAL();
}

/**
 * @brief Re-entrant function example for interrupt context
 * @param[in] input_data Input data to process
 * @return Automotive_U16 Processed result
 */
static Automotive_U16 Lab2_ReentrantFunction(const Automotive_U8 input_data)
{
    /* Local variables only - no static or global data modification */
    Automotive_U16 local_result;
    Automotive_U8 local_temp;
    
    /* Process input using only local variables */
    local_temp = input_data * 2U;
    local_result = (Automotive_U16)local_temp + 100U;
    
    return local_result;
}

/*
 * TRAINING SECTION 2.4: ERROR HANDLING AND DEFENSIVE PROGRAMMING
 * 
 * Automotive Error Handling Strategies:
 * - Comprehensive input validation
 * - Graceful degradation on errors
 * - Error logging and reporting
 * - Recovery mechanisms
 */

/* Error logging structure */
typedef struct {
    Automotive_U32 timestamp;
    Automotive_U16 error_code;
    Automotive_U8 module_id;
    Automotive_U8 function_id;
    const char* error_description;
} AutomotiveErrorLog_Type;

/* Static error log array */
#define AUTOMOTIVE_ERROR_LOG_SIZE   (16U)
static AutomotiveErrorLog_Type lab2_error_log[AUTOMOTIVE_ERROR_LOG_SIZE];
static volatile Automotive_U8 lab2_error_log_index = 0U;

/* Module and function identifiers for error tracking */
#define AUTOMOTIVE_MODULE_MAIN      (1U)
#define AUTOMOTIVE_MODULE_BUFFER    (2U)
#define AUTOMOTIVE_MODULE_INTERRUPT (3U)

#define AUTOMOTIVE_FUNCTION_INIT        (1U)
#define AUTOMOTIVE_FUNCTION_PROCESS     (2U)
#define AUTOMOTIVE_FUNCTION_ALLOCATE    (3U)

/**
 * @brief Log error with context information
 * @param[in] error_code Specific error code
 * @param[in] module_id Module where error occurred
 * @param[in] function_id Function where error occurred
 * @param[in] description Error description string
 */
static void Lab2_LogError(
    const Automotive_U16 error_code,
    const Automotive_U8 module_id,
    const Automotive_U8 function_id,
    const char* const description
)
{
    if (lab2_error_log_index < AUTOMOTIVE_ERROR_LOG_SIZE) {
        AUTOMOTIVE_ENTER_CRITICAL();
        
        /* Log error information */
        lab2_error_log[lab2_error_log_index].timestamp = SysTick->VAL;
        lab2_error_log[lab2_error_log_index].error_code = error_code;
        lab2_error_log[lab2_error_log_index].module_id = module_id;
        lab2_error_log[lab2_error_log_index].function_id = function_id;
        lab2_error_log[lab2_error_log_index].error_description = description;
        
        lab2_error_log_index++;
        
        AUTOMOTIVE_EXIT_CRITICAL();
    }
}

/**
 * @brief Defensive programming example with comprehensive validation
 * @param[in] data_array Pointer to input data array
 * @param[in] array_size Size of input array
 * @param[out] result_sum Pointer to result storage
 * @return Automotive_ResultType Operation result
 */
static Automotive_ResultType Lab2_DefensiveProgrammingExample(
    const Automotive_U16* const data_array,
    const Automotive_U8 array_size,
    Automotive_U32* const result_sum
)
{
    Automotive_ResultType function_result = AUTOMOTIVE_E_OK;
    Automotive_U32 local_sum = 0U;
    Automotive_U8 array_index;
    
    /* Comprehensive input validation */
    if (AUTOMOTIVE_NULL == data_array) {
        Lab2_LogError(0x0001U, AUTOMOTIVE_MODULE_MAIN, AUTOMOTIVE_FUNCTION_PROCESS, "Null data array pointer");
        function_result = AUTOMOTIVE_E_PARAM_INVALID;
    } else if (AUTOMOTIVE_NULL == result_sum) {
        Lab2_LogError(0x0002U, AUTOMOTIVE_MODULE_MAIN, AUTOMOTIVE_FUNCTION_PROCESS, "Null result pointer");
        function_result = AUTOMOTIVE_E_PARAM_INVALID;
    } else if (0U == array_size) {
        Lab2_LogError(0x0003U, AUTOMOTIVE_MODULE_MAIN, AUTOMOTIVE_FUNCTION_PROCESS, "Zero array size");
        function_result = AUTOMOTIVE_E_PARAM_INVALID;
    } else if (array_size > 100U) {
        Lab2_LogError(0x0004U, AUTOMOTIVE_MODULE_MAIN, AUTOMOTIVE_FUNCTION_PROCESS, "Array size too large");
        function_result = AUTOMOTIVE_E_PARAM_INVALID;
    } else {
        /* Process data with overflow protection */
        for (array_index = 0U; array_index < array_size; array_index++) {
            /* Check for potential overflow */
            if (local_sum > (0xFFFFFFFFU - (Automotive_U32)data_array[array_index])) {
                Lab2_LogError(0x0005U, AUTOMOTIVE_MODULE_MAIN, AUTOMOTIVE_FUNCTION_PROCESS, "Sum overflow detected");
                function_result = AUTOMOTIVE_E_NOT_OK;
                break; /* Exit loop on overflow */
            } else {
                local_sum += (Automotive_U32)data_array[array_index];
            }
        }
        
        /* Store result only if no errors occurred */
        if (AUTOMOTIVE_E_OK == function_result) {
            *result_sum = local_sum;
        }
    }
    
    return function_result;
}

/*==================================================================================================
*                                    PRACTICAL EXERCISES
==================================================================================================*/

/**
 * @brief Exercise 1: MISRA-C Rule Implementation
 */
static void Lab2_Exercise_MisraCompliance(void)
{
    /*
     * EXERCISE: Fix MISRA-C violations in the following code
     * Students must identify and correct violations
     */
    
    /* Original code with MISRA violations (for demonstration) */
    /*
    int example_function(int x) {  // Rule 8.2 violation: no const qualifier
        int y;                     // Rule 9.1 violation: uninitialized variable
        y = x + 5;
        return y;
    }
    */
    
    /* MISRA-C compliant version */
    const Automotive_S16 input_value = 42;
    Automotive_S16 output_value = 0; /* Rule 9.1: Initialize before use */
    
    output_value = input_value + 5;
    
    /* Students implement additional MISRA-C compliant functions */
    (void)output_value; /* Prevent unused variable warning */
}

/**
 * @brief Exercise 2: Memory Pool Management
 */
static void Lab2_Exercise_MemoryManagement(void)
{
    /*
     * EXERCISE: Implement memory pool allocation and deallocation
     * Practice safe memory management without malloc/free
     */
    
    AutomotiveBuffer_Type* buffer_ptr = AUTOMOTIVE_NULL;
    Automotive_ResultType alloc_result;
    Automotive_ResultType release_result;
    
    /* Test buffer allocation */
    alloc_result = Lab2_AllocateStaticBuffer(128U, &buffer_ptr);
    
    if (AUTOMOTIVE_E_OK == alloc_result) {
        /* Use buffer safely */
        if (AUTOMOTIVE_NULL != buffer_ptr) {
            /* Fill buffer with test pattern */
            for (Automotive_U16 i = 0U; i < 128U; i++) {
                buffer_ptr->data[i] = (Automotive_U8)(i & 0xFFU);
            }
        }
        
        /* Release buffer when done */
        release_result = Lab2_ReleaseStaticBuffer(buffer_ptr);
        (void)release_result; /* Use result or log error */
    }
}

/**
 * @brief Exercise 3: Interrupt-Safe Programming Practice
 */
static void Lab2_Exercise_InterruptSafety(void)
{
    /*
     * EXERCISE: Implement interrupt-safe data sharing
     * Practice atomic operations and critical sections
     */
    
    /* Test atomic operations */
    Lab2_AtomicIncrement(&lab2_shared_data.counter);
    
    /* Test safe multi-variable update */
    Lab2_UpdateSharedDataSafely(0x1234U, AUTOMOTIVE_TRUE);
    
    /* Test re-entrant function */
    Automotive_U16 result1 = Lab2_ReentrantFunction(10U);
    Automotive_U16 result2 = Lab2_ReentrantFunction(20U);
    
    /* Verify results are independent */
    if ((result1 != result2) && (result1 == 120U) && (result2 == 140U)) {
        /* Re-entrant function working correctly */
    }
    
    (void)result1;
    (void)result2;
}

/**
 * @brief Exercise 4: Error Handling Implementation
 */
static void Lab2_Exercise_ErrorHandling(void)
{
    /*
     * EXERCISE: Implement comprehensive error handling
     * Practice defensive programming techniques
     */
    
    /* Test data for defensive programming function */
    static const Automotive_U16 test_data[5] = {100U, 200U, 300U, 400U, 500U};
    Automotive_U32 sum_result = 0U;
    Automotive_ResultType test_result;
    
    /* Test 1: Valid data */
    test_result = Lab2_DefensiveProgrammingExample(test_data, 5U, &sum_result);
    if (AUTOMOTIVE_E_OK == test_result) {
        /* Expected sum: 1500 */
    }
    
    /* Test 2: Null pointer */
    test_result = Lab2_DefensiveProgrammingExample(AUTOMOTIVE_NULL, 5U, &sum_result);
    if (AUTOMOTIVE_E_PARAM_INVALID == test_result) {
        /* Error correctly detected and logged */
    }
    
    /* Test 3: Zero size array */
    test_result = Lab2_DefensiveProgrammingExample(test_data, 0U, &sum_result);
    if (AUTOMOTIVE_E_PARAM_INVALID == test_result) {
        /* Error correctly detected and logged */
    }
    
    /* Students implement additional error test cases */
}

/*==================================================================================================
*                                    MAIN LAB FUNCTION
==================================================================================================*/

/**
 * @brief Main function for Lab 2.1 - Embedded C Fundamentals
 */
int main(void)
{
    /* Initialize system */
    SysTick_Config(160000UL); /* 1ms tick at 160MHz */
    
    /* Lab Section 1: MISRA-C Compliance */
    Lab2_Exercise_MisraCompliance();
    
    /* Lab Section 2: Memory Management */
    Lab2_Exercise_MemoryManagement();
    
    /* Lab Section 3: Interrupt Safety */
    Lab2_Exercise_InterruptSafety();
    
    /* Lab Section 4: Error Handling */
    Lab2_Exercise_ErrorHandling();
    
    /* Test MISRA-C compliant function */
    Automotive_U32 test_output = 0U;
    Automotive_ResultType test_result = Lab2_MisraCompliantFunction(1000U, &test_output);
    
    if (AUTOMOTIVE_E_OK == test_result) {
        /* Expected output: 2000 */
    }
    
    /* Main application loop */
    while (1) {
        /* Periodic tasks */
        Lab2_AtomicIncrement(&lab2_shared_data.counter);
        
        /* Monitor system status */
        if (lab2_shared_data.counter > 1000000UL) {
            /* Reset counter to prevent overflow */
            AUTOMOTIVE_ENTER_CRITICAL();
            lab2_shared_data.counter = 0U;
            AUTOMOTIVE_EXIT_CRITICAL();
        }
        
        /* Delay for 1ms */
        for (volatile Automotive_U32 delay = 0U; delay < 16000UL; delay++) {
            /* Software delay loop */
        }
    }
    
    return 0;
}

/*==================================================================================================
*                                    LAB ASSESSMENT CRITERIA
==================================================================================================*/

/*
 * LAB 2.1 LEARNING OUTCOMES:
 * 
 * ✅ MISRA-C Compliance Mastery
 *    □ Can identify common MISRA-C violations
 *    □ Writes compliant code from scratch
 *    □ Understands rationale behind safety rules
 *    □ Uses appropriate automotive data types
 * 
 * ✅ Memory Management Expertise
 *    □ Implements static memory allocation
 *    □ Avoids dynamic memory allocation
 *    □ Manages memory pools efficiently
 *    □ Prevents memory leaks and corruption
 * 
 * ✅ Interrupt-Safe Programming
 *    □ Implements atomic operations correctly
 *    □ Uses critical sections appropriately
 *    □ Writes re-entrant functions
 *    □ Understands race condition prevention
 * 
 * ✅ Defensive Programming Skills
 *    □ Validates all function parameters
 *    □ Implements comprehensive error handling
 *    □ Uses appropriate return codes
 *    □ Logs errors with sufficient context
 * 
 * NEXT LAB: Lab 2.2 - Advanced C Techniques and Optimization
 * Topics: Function pointers, state machines, bit manipulation,
 *         optimization techniques for real-time systems
 */