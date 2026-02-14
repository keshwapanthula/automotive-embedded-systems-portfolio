/**
 * @file Platform_Types.h
 * @brief AUTOSAR Platform Types Definition
 * @version 4.3.1
 * @date 2025
 * 
 * AUTOSAR Platform-specific type definitions
 * Contains CPU and platform dependent type definitions and macros
 */

#ifndef PLATFORM_TYPES_H
#define PLATFORM_TYPES_H

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define PLATFORM_VENDOR_ID                     43U
#define PLATFORM_MODULE_ID                    199U  
#define PLATFORM_AR_RELEASE_MAJOR_VERSION       4U
#define PLATFORM_AR_RELEASE_MINOR_VERSION       3U
#define PLATFORM_AR_RELEASE_REVISION_VERSION    1U
#define PLATFORM_SW_MAJOR_VERSION               1U
#define PLATFORM_SW_MINOR_VERSION               0U
#define PLATFORM_SW_PATCH_VERSION               0U

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/* CPU types */
#define CPU_TYPE_8          8U
#define CPU_TYPE_16         16U
#define CPU_TYPE_32         32U
#define CPU_TYPE_64         64U

/* Bit order */
#define MSB_FIRST           0U      /* Big endian bit ordering */
#define LSB_FIRST           1U      /* Little endian bit ordering */

/* Byte order */
#define HIGH_BYTE_FIRST     0U      /* Big endian byte ordering */
#define LOW_BYTE_FIRST      1U      /* Little endian byte ordering */

/* Platform configuration (S32K312 ARM Cortex-M4) */
#define CPU_TYPE            CPU_TYPE_32
#define CPU_BIT_ORDER       LSB_FIRST
#define CPU_BYTE_ORDER      LOW_BYTE_FIRST

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#ifndef TRUE
#define TRUE    1U
#endif

#ifndef FALSE  
#define FALSE   0U
#endif

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS  
==================================================================================================*/

/* Boolean data type */
typedef unsigned char       boolean;

/* 8-bit data types */
typedef signed char         sint8;          /**< -128 .. +127 */
typedef unsigned char       uint8;          /**< 0 .. 255 */

/* 16-bit data types */
typedef signed short        sint16;         /**< -32768 .. +32767 */  
typedef unsigned short      uint16;         /**< 0 .. 65535 */

/* 32-bit data types */
typedef signed int          sint32;         /**< -2147483648 .. +2147483647 */
typedef unsigned int        uint32;         /**< 0 .. 4294967295 */

/* 64-bit data types (if supported) */
#ifdef PLATFORM_SUPPORT_SINT64_UINT64
typedef signed long long    sint64;         /**< -9223372036854775808 .. 9223372036854775807 */
typedef unsigned long long  uint64;         /**< 0 .. 18446744073709551615 */
#endif

/* Floating point types */
typedef float               float32;
typedef double              float64;

/* Pointer types */ 
typedef uint8*              uint8_ptr;
typedef uint16*             uint16_ptr;  
typedef uint32*             uint32_ptr;
typedef sint8*              sint8_ptr;
typedef sint16*             sint16_ptr;
typedef sint32*             sint32_ptr;

/* AUTOSAR integer type with defined range */
typedef sint8               sint8_least;    /**< At least 8 bit */
typedef uint8               uint8_least;    /**< At least 8 bit */
typedef sint16              sint16_least;   /**< At least 16 bit */
typedef uint16              uint16_least;   /**< At least 16 bit */ 
typedef sint32              sint32_least;   /**< At least 32 bit */
typedef uint32              uint32_least;   /**< At least 32 bit */

/* AUTOSAR pointer to void type */
typedef void*               VoidPtr;

/* AUTOSAR pointer to const void type */
typedef const void*         ConstVoidPtr;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#endif /* PLATFORM_TYPES_H */

/*==================================================================================================
*                                          END OF FILE
==================================================================================================*/