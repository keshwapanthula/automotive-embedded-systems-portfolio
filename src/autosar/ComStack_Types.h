/**
 * @file ComStack_Types.h
 * @brief AUTOSAR Communication Stack Types
 * @details Standard type definitions for AUTOSAR communication stack
 * @version 1.0.0
 * @date 2026-01-20
 * 
 * @note This file defines common types used across the AUTOSAR communication stack
 * @note Complies with AUTOSAR R4.0 specification
 */

#ifndef COMSTACK_TYPES_H
#define COMSTACK_TYPES_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/** @brief Communication stack version information */
#define COMSTACK_TYPES_AR_RELEASE_MAJOR_VERSION    (4U)
#define COMSTACK_TYPES_AR_RELEASE_MINOR_VERSION    (0U)
#define COMSTACK_TYPES_AR_RELEASE_PATCH_VERSION    (3U)

/** @brief Network handle invalid value */
#define COMSTACK_INVALID_NETWORK_HANDLE    (0xFFU)

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief Variables of this type shall be used to store the basic information 
 *        about a PDU of any type
 */
typedef struct
{
    uint8* SduDataPtr;      /**< Pointer to the data buffer */
    PduLengthType SduLength; /**< Length of the SDU in bytes */
} PduInfoType;

/**
 * @brief Variables of this type shall be used to store the identifier of a communication channel
 */
typedef uint8 NetworkHandleType;

/**
 * @brief The type defines the result of the reception of a single PDU
 */
typedef enum
{
    BUFREQ_OK = 0U,         /**< Buffer request successful */
    BUFREQ_E_NOT_OK,        /**< Buffer request failed */
    BUFREQ_E_BUSY,          /**< Temporarily not possible */
    BUFREQ_E_OVFL           /**< Buffer size cannot be met */
} BufReq_ReturnType;

/**
 * @brief Status of the buffer that the service requests
 */
typedef enum
{
    TP_DATACONF = 0U,       /**< Indicates confirmation of data transmission */
    TP_DATARETRY,           /**< Indicates request for data retry */
    TP_CONFPENDING          /**< Indicates a confirmation is pending */
} TpDataStateType;

/**
 * @brief This type is used to encode the different notification result types
 */
typedef enum
{
    NTFRSLT_OK = 0U,        /**< Notification result OK */
    NTFRSLT_E_NOT_OK,       /**< Notification result NOT OK */
    NTFRSLT_E_TIMEOUT_A,    /**< Timeout A occurred */
    NTFRSLT_E_TIMEOUT_BS,   /**< Timeout BS occurred */
    NTFRSLT_E_TIMEOUT_CR,   /**< Timeout CR occurred */
    NTFRSLT_E_WRONG_SN,     /**< Wrong sequence number */
    NTFRSLT_E_INVALID_FS,   /**< Invalid flow status */
    NTFRSLT_E_UNEXP_PDU,    /**< Unexpected PDU received */
    NTFRSLT_E_WFT_OVRN,     /**< Wait frame overflow */
    NTFRSLT_E_ABORT,        /**< Transfer aborted */
    NTFRSLT_E_NO_BUFFER     /**< No buffer available */
} NotifResultType;

/**
 * @brief Variables of this type shall be used to store the state of the TP buffer
 */
typedef struct
{
    TpDataStateType TpDataState; /**< Current TP data state */
    PduLengthType TxTpDataCnt;   /**< Transmitted TP data count */
} RetryInfoType;

/**
 * @brief The type describes the parameter ID in a configuration set
 */
typedef uint16 ParameterIdType;

/**
 * @brief The type describes the parameter value
 */
typedef uint32 ParameterValueType;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#endif /* COMSTACK_TYPES_H */
