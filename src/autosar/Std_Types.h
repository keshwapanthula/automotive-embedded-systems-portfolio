/**
 * @file Std_Types.h
 * @brief AUTOSAR Standard Types
 * @details Platform-independent standard type definitions per AUTOSAR
 * @version 1.0
 */

#ifndef STD_TYPES_H
#define STD_TYPES_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include <stdint.h>
#include <stdbool.h>

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#ifndef TRUE
#define TRUE    1U
#endif

#ifndef FALSE  
#define FALSE   0U
#endif

#ifndef NULL_PTR
#define NULL_PTR    ((void*)0)
#endif

#define STD_ON      1U
#define STD_OFF     0U

#define E_OK        0U
#define E_NOT_OK    1U

/* Development Error Detection */
#define STD_ON      1U
#define STD_OFF     0U

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef uint8_t     uint8;
typedef uint16_t    uint16;
typedef uint32_t    uint32;
typedef uint64_t    uint64;

typedef int8_t      sint8;
typedef int16_t     sint16;
typedef int32_t     sint32;
typedef int64_t     sint64;

typedef float       float32;
typedef double      float64;

typedef bool        boolean;

typedef uint8       Std_ReturnType;

typedef uint16      PduIdType;
typedef uint16      PduLengthType;

/* Version information structure */
typedef struct
{
    uint16 vendorID;
    uint16 moduleID;
    uint8  sw_major_version;
    uint8  sw_minor_version;
    uint8  sw_patch_version;
} Std_VersionInfoType;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#endif /* STD_TYPES_H */