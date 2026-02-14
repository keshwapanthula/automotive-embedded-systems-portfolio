/**
 * @file Std_Types.h
 * @brief AUTOSAR Standard Types Definition
 * @version 4.3.1
 * @date 2025
 * 
 * AUTOSAR Standard Types according to AUTOSAR_SWS_StandardTypes
 * Provides platform-independent data type definitions
 */

#ifndef STD_TYPES_H
#define STD_TYPES_H

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units  
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Platform_Types.h"
#include "Compiler.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define STD_TYPES_VENDOR_ID                     43U
#define STD_TYPES_MODULE_ID                    197U
#define STD_TYPES_AR_RELEASE_MAJOR_VERSION       4U
#define STD_TYPES_AR_RELEASE_MINOR_VERSION       3U
#define STD_TYPES_AR_RELEASE_REVISION_VERSION    1U
#define STD_TYPES_SW_MAJOR_VERSION               1U
#define STD_TYPES_SW_MINOR_VERSION               0U
#define STD_TYPES_SW_PATCH_VERSION               0U

/*==================================================================================================
*                                          CONSTANTS  
==================================================================================================*/

/* Standard API return type */
#ifndef STATUSTYPEDEFINED
#define STATUSTYPEDEFINED
#define E_OK                        0x00U
#define E_NOT_OK                    0x01U
typedef unsigned char StatusType;
#endif

/* Standard return type */
#define STD_HIGH                    0x01U
#define STD_LOW                     0x00U

#define STD_ACTIVE                  0x01U
#define STD_IDLE                    0x00U

#define STD_ON                      0x01U
#define STD_OFF                     0x00U

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#ifndef TRUE
#define TRUE                        1U
#endif

#ifndef FALSE
#define FALSE                       0U
#endif

#ifndef NULL_PTR
#define NULL_PTR                    ((void*)0)
#endif

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief Standard API return type
 */
typedef uint8 Std_ReturnType;

/**
 * @brief Version information structure
 */
typedef struct {
    uint16 vendorID;                /**< Vendor identifier */
    uint16 moduleID;                /**< Module identifier */  
    uint8 sw_major_version;         /**< Software major version */
    uint8 sw_minor_version;         /**< Software minor version */
    uint8 sw_patch_version;         /**< Software patch version */
} Std_VersionInfoType;

/**
 * @brief Transformer error type
 */
typedef uint8 Std_TransformerError;

/**
 * @brief Message result type for transformer
 */
typedef struct {
    Std_TransformerError errorCode;  /**< Transformer error code */
    uint8 *data;                    /**< Pointer to data */
} Std_MessageResultType;

/**
 * @brief Extract error type for transformer
 */
typedef uint8 Std_ExtractProtocolHeaderFieldsError;

/**
 * @brief Message type identifier
 */
typedef uint32 Std_MessageTypeType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                        INLINE FUNCTIONS
==================================================================================================*/

#endif /* STD_TYPES_H */

/*==================================================================================================
*                                          END OF FILE
==================================================================================================*/