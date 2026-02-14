/**
 * @file Std_Types.h
 * @brief Standard AUTOSAR type definitions for S32K312 Bootloader
 * @version 1.0
 * @date 2026-02-04
 * 
 * AUTOSAR-compliant type definitions for automotive bootloader
 */

#ifndef STD_TYPES_H
#define STD_TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/*==================================================================================================
*                                    AUTOSAR STANDARD TYPES
==================================================================================================*/

/** AUTOSAR integer types */
typedef uint8_t     uint8;      /* Unsigned 8-bit integer */
typedef uint16_t    uint16;     /* Unsigned 16-bit integer */
typedef uint32_t    uint32;     /* Unsigned 32-bit integer */
typedef uint64_t    uint64;     /* Unsigned 64-bit integer */

typedef int8_t      sint8;      /* Signed 8-bit integer */
typedef int16_t     sint16;     /* Signed 16-bit integer */
typedef int32_t     sint32;     /* Signed 32-bit integer */
typedef int64_t     sint64;     /* Signed 64-bit integer */

/** AUTOSAR boolean type */
typedef bool        boolean;    /* Boolean type */

/** AUTOSAR boolean values */
#ifndef TRUE
#define TRUE        ((boolean)true)
#endif

#ifndef FALSE  
#define FALSE       ((boolean)false)
#endif

/** AUTOSAR standard return type */
typedef uint8 Std_ReturnType;

/** Standard return values */
#define E_OK        ((Std_ReturnType)0x00U)
#define E_NOT_OK    ((Std_ReturnType)0x01U)

/** NULL pointer definition */
#ifndef NULL_PTR
#define NULL_PTR    ((void*)0)
#endif

/*==================================================================================================
*                                    BOOTLOADER SPECIFIC TYPES
==================================================================================================*/

/** Bootloader result enumeration */
typedef enum {
    BL_RESULT_OK = 0U,
    BL_RESULT_ERROR = 1U,
    BL_RESULT_BUSY = 2U,
    BL_RESULT_INVALID_PARAM = 3U,
    BL_RESULT_TIMEOUT = 4U,
    BL_RESULT_FLASH_ERROR = 5U,
    BL_RESULT_CRC_ERROR = 6U,
    BL_RESULT_INVALID_ADDRESS = 7U,
    BL_RESULT_INVALID_SIZE = 8U
} BL_ResultType;

/*==================================================================================================
*                                    COMPILER ABSTRACTIONS
==================================================================================================*/

/** Function attribute macros */
#define STATIC      static
#define INLINE      inline

/** Memory attribute macros */
#define AUTOMATIC   /* Automatic storage */
#define TYPEDEF     typedef

/*==================================================================================================
*                                    PLATFORM SPECIFIC DEFINITIONS  
==================================================================================================*/

/** Platform endianness */
#define CPU_BYTE_ORDER          CPU_LITTLE_ENDIAN
#define CPU_BIT_ORDER           CPU_MSB_FIRST

/** CPU type definitions */
#define CPU_TYPE_8              8U
#define CPU_TYPE_16             16U  
#define CPU_TYPE_32             32U
#define CPU_TYPE_64             64U

#define CPU_TYPE                CPU_TYPE_32

/** Platform specific optimizations */
#define PLATFORM_SUPPORT_SINT64_UINT64     TRUE
#define CPU_WORD_SIZE                       32U

#endif /* STD_TYPES_H */