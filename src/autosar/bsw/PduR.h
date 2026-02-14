/**
 * @file PduR.h
 * @brief AUTOSAR PDU Router Interface
 * @details Protocol Data Unit Router for routing PDUs between communication interfaces
 * @version 1.0.0
 * @date 2026-01-20
 * 
 * @note AUTOSAR 4.2.1 compliant
 * @note Supports CAN, CAN-FD, and internal routing
 * 
 * PDU Router provides:
 * - Routing between communication interfaces (CAN, LIN, FlexRay, etc.)
 * - Gateway functionality between different networks
 * - Buffering for transmission
 * - Multicast/Unicast routing
 */

#ifndef PDUR_H
#define PDUR_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"
#include "ComStack_Types.h"

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/** @brief PDU Router Module ID */
#define PDUR_MODULE_ID                      51U

/** @brief PDU Router Instance ID */
#define PDUR_INSTANCE_ID                    0U

/** @brief AUTOSAR Version */
#define PDUR_AR_RELEASE_MAJOR_VERSION       4U
#define PDUR_AR_RELEASE_MINOR_VERSION       2U
#define PDUR_AR_RELEASE_REVISION_VERSION    1U

/** @brief Software Version */
#define PDUR_SW_MAJOR_VERSION               1U
#define PDUR_SW_MINOR_VERSION               0U
#define PDUR_SW_PATCH_VERSION               0U

/** @brief API Service IDs */
#define PDUR_INIT_ID                        0x00U
#define PDUR_GET_VERSION_INFO_ID            0x01U
#define PDUR_TRANSMIT_ID                    0x03U
#define PDUR_CANCEL_TRANSMIT_ID             0x04U
#define PDUR_CANCEL_RECEIVE_ID              0x05U

/** @brief DET Error Codes */
#define PDUR_E_INVALID_REQUEST              0x01U
#define PDUR_E_INIT_FAILED                  0x02U
#define PDUR_E_UNINIT                       0x03U
#define PDUR_E_PDU_ID_INVALID               0x04U
#define PDUR_E_TP_TX_REQ_REJECTED           0x05U
#define PDUR_E_PARAM_POINTER                0x06U
#define PDUR_E_CONFIG_PTR_INVALID           0x07U
#define PDUR_E_ROUTING_PATH_GROUP_ID_INVALID 0x08U

/** @brief Maximum Configuration Values */
#define PDUR_MAX_ROUTING_PATHS              64U
#define PDUR_MAX_GATEWAY_PATHS              16U
#define PDUR_MAX_MULTICAST_PATHS            8U
#define PDUR_MAX_TX_BUFFERS                 32U

/** @brief Invalid PDU ID */
#define PDUR_INVALID_PDU_ID                 0xFFFFU

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/** @brief PDU Router States */
#define PDUR_UNINIT                         0U
#define PDUR_ONLINE                         1U
#define PDUR_REDUCED                        2U

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/**
 * @brief PDU Router routing path type
 */
typedef enum
{
    PDUR_DIRECT        = 0,  /**< Direct routing (IF to IF) */
    PDUR_GATEWAY       = 1,  /**< Gateway routing (network A to network B) */
    PDUR_MULTICAST     = 2,  /**< Multicast to multiple destinations */
    PDUR_TP_BUFFERED   = 3,  /**< Transport protocol with buffering */
    PDUR_TP_LOOPBACK   = 4   /**< Loopback for testing */
} PduR_RoutingPathType;

/**
 * @brief PDU transmission confirmation status
 */
typedef enum
{
    PDUR_TX_CONFIRMATION_PENDING = 0,
    PDUR_TX_CONFIRMATION_SUCCESS = 1,
    PDUR_TX_CONFIRMATION_FAILED  = 2
} PduR_TxConfirmationStatusType;

/**
 * @brief PDU buffer status
 */
typedef enum
{
    PDUR_BUFFER_FREE      = 0,
    PDUR_BUFFER_ALLOCATED = 1,
    PDUR_BUFFER_LOCKED    = 2
} PduR_BufferStatusType;

/**
 * @brief Gateway operation type
 */
typedef enum
{
    PDUR_GATEWAY_DIRECT_FORWARD  = 0,  /**< Forward without modification */
    PDUR_GATEWAY_ID_TRANSLATION  = 1,  /**< Translate PDU ID */
    PDUR_GATEWAY_DATA_TRANSFORM  = 2,  /**< Transform data (endianness, etc.) */
    PDUR_GATEWAY_FILTERING       = 3   /**< Filter based on conditions */
} PduR_GatewayOperationType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief PDU routing path configuration
 */
typedef struct
{
    PduIdType SourcePduId;                    /**< Source PDU ID */
    PduIdType DestinationPduId;               /**< Destination PDU ID */
    PduR_RoutingPathType RoutingPathType;     /**< Type of routing path */
    boolean Enabled;                          /**< Path enabled flag */
    uint16 Priority;                          /**< Routing priority (0=highest) */
} PduR_RoutingPathConfigType;

/**
 * @brief Gateway routing configuration
 */
typedef struct
{
    PduIdType SourcePduId;                    /**< Source PDU ID */
    PduIdType DestinationPduId;               /**< Destination PDU ID */
    PduR_GatewayOperationType Operation;      /**< Gateway operation type */
    boolean DataTransformationRequired;        /**< Data transformation needed */
    uint8 SourceNetworkId;                    /**< Source network ID (e.g., CAN1) */
    uint8 DestinationNetworkId;               /**< Destination network ID (e.g., CAN2) */
    uint32 FilterMask;                        /**< Filter mask for conditional forwarding */
} PduR_GatewayPathConfigType;

/**
 * @brief Multicast routing configuration
 */
typedef struct
{
    PduIdType SourcePduId;                    /**< Source PDU ID */
    uint8 NumberOfDestinations;               /**< Number of multicast destinations */
    PduIdType DestinationPduIds[PDUR_MAX_MULTICAST_PATHS]; /**< Destination PDU IDs */
} PduR_MulticastConfigType;

/**
 * @brief Transmission buffer configuration
 */
typedef struct
{
    PduIdType PduId;                          /**< PDU ID using this buffer */
    uint8* BufferPtr;                         /**< Pointer to buffer memory */
    PduLengthType BufferSize;                 /**< Size of buffer */
    PduR_BufferStatusType Status;             /**< Buffer status */
    boolean SingleFrame;                      /**< Single frame vs. segmented */
} PduR_TxBufferConfigType;

/**
 * @brief PDU Router runtime information
 */
typedef struct
{
    PduIdType PduId;                          /**< PDU ID */
    PduLengthType PduLength;                  /**< PDU length */
    uint32 TimestampMs;                       /**< Transmission timestamp */
    PduR_TxConfirmationStatusType TxStatus;   /**< Transmission status */
    uint8 RetryCount;                         /**< Retry counter */
} PduR_RuntimeInfoType;

/**
 * @brief PDU Router statistics
 */
typedef struct
{
    uint32 TotalPdusRouted;                   /**< Total PDUs routed */
    uint32 DirectRoutingCount;                /**< Direct routing operations */
    uint32 GatewayRoutingCount;               /**< Gateway routing operations */
    uint32 MulticastCount;                    /**< Multicast operations */
    uint32 RoutingErrors;                     /**< Routing errors */
    uint32 BufferOverflows;                   /**< Buffer overflow events */
    uint32 InvalidPduIds;                     /**< Invalid PDU ID requests */
    uint32 TransmissionFailures;              /**< Transmission failures */
} PduR_StatisticsType;

/**
 * @brief Complete PDU Router configuration
 */
typedef struct
{
    const PduR_RoutingPathConfigType* RoutingPaths;       /**< Routing path table */
    uint16 NumberOfRoutingPaths;                          /**< Number of routing paths */
    
    const PduR_GatewayPathConfigType* GatewayPaths;       /**< Gateway path table */
    uint16 NumberOfGatewayPaths;                          /**< Number of gateway paths */
    
    const PduR_MulticastConfigType* MulticastPaths;       /**< Multicast path table */
    uint16 NumberOfMulticastPaths;                        /**< Number of multicast paths */
    
    PduR_TxBufferConfigType* TxBuffers;                   /**< Transmission buffers */
    uint16 NumberOfTxBuffers;                             /**< Number of TX buffers */
    
    boolean GatewayEnabled;                               /**< Gateway functionality enabled */
    boolean StatisticsEnabled;                            /**< Collect statistics */
    boolean DevErrorDetect;                               /**< Development error detection */
} PduR_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/** @brief Default PDU Router Configuration */
extern const PduR_ConfigType PduR_Config;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize PDU Router module
 * @param[in] ConfigPtr Pointer to configuration structure
 * @return None
 * 
 * @note Call this function once during ECU initialization
 * @note ConfigPtr must not be NULL
 */
void PduR_Init(const PduR_ConfigType* ConfigPtr);

/**
 * @brief Get version information
 * @param[out] versioninfo Pointer to version structure
 * @return None
 */
void PduR_GetVersionInfo(Std_VersionInfoType* versioninfo);

/**
 * @brief Request transmission of a PDU
 * @param[in] TxPduId ID of the PDU to transmit
 * @param[in] PduInfoPtr Pointer to PDU data and length
 * @return E_OK: Transmission request accepted
 *         E_NOT_OK: Transmission request failed
 * 
 * @note This function performs routing table lookup and forwards to destination
 */
Std_ReturnType PduR_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr);

/**
 * @brief Cancel ongoing transmission
 * @param[in] TxPduId ID of the PDU to cancel
 * @return E_OK: Cancellation successful
 *         E_NOT_OK: Cancellation failed
 */
Std_ReturnType PduR_CancelTransmit(PduIdType TxPduId);

/**
 * @brief Indication of successful reception (called by lower layer)
 * @param[in] RxPduId ID of received PDU
 * @param[in] PduInfoPtr Pointer to received data
 * @return None
 */
void PduR_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);

/**
 * @brief Confirmation of successful transmission (called by lower layer)
 * @param[in] TxPduId ID of transmitted PDU
 * @return None
 */
void PduR_TxConfirmation(PduIdType TxPduId);

/**
 * @brief Enable/disable routing path
 * @param[in] PathId Routing path ID
 * @param[in] Enable TRUE to enable, FALSE to disable
 * @return E_OK: Success
 *         E_NOT_OK: Invalid path ID
 */
Std_ReturnType PduR_EnableRoutingPath(uint16 PathId, boolean Enable);

/**
 * @brief Enable/disable gateway path
 * @param[in] GatewayId Gateway path ID
 * @param[in] Enable TRUE to enable, FALSE to disable
 * @return E_OK: Success
 *         E_NOT_OK: Invalid gateway ID
 */
Std_ReturnType PduR_EnableGateway(uint16 GatewayId, boolean Enable);

/**
 * @brief Get routing statistics
 * @param[out] Stats Pointer to statistics structure
 * @return E_OK: Statistics retrieved
 *         E_NOT_OK: Statistics not available
 */
Std_ReturnType PduR_GetStatistics(PduR_StatisticsType* Stats);

/**
 * @brief Reset routing statistics
 * @return E_OK: Statistics reset
 *         E_NOT_OK: Reset failed
 */
Std_ReturnType PduR_ResetStatistics(void);

/**
 * @brief Get runtime information for a PDU
 * @param[in] PduId PDU ID
 * @param[out] RuntimeInfo Pointer to runtime info structure
 * @return E_OK: Information retrieved
 *         E_NOT_OK: Invalid PDU ID or not available
 */
Std_ReturnType PduR_GetRuntimeInfo(PduIdType PduId, PduR_RuntimeInfoType* RuntimeInfo);

/**
 * @brief Main processing function (cyclic call)
 * @return None
 * 
 * @note Call this function periodically (e.g., 10ms) for gateway operations
 * @note Handles buffered transmissions and retries
 */
void PduR_MainFunction(void);

/*==================================================================================================
*                              PREDEFINED PDU IDs FOR THIS PROJECT
==================================================================================================*/

/* Battery Management System PDUs */
#define PDUR_PDU_BMS_STATUS                 0x100U  /**< BMS status message */
#define PDUR_PDU_BMS_CELL_VOLTAGES          0x101U  /**< Cell voltage data */
#define PDUR_PDU_BMS_TEMPERATURES           0x102U  /**< Temperature data */
#define PDUR_PDU_BMS_SOC_SOH                0x103U  /**< SOC/SOH information */
#define PDUR_PDU_BMS_POWER_LIMITS           0x104U  /**< Power limits */

/* Body Control Module PDUs */
#define PDUR_PDU_BCM_LIGHTING               0x200U  /**< Lighting status */
#define PDUR_PDU_BCM_DOORS                  0x201U  /**< Door lock status */
#define PDUR_PDU_BCM_WIPERS                 0x202U  /**< Wiper status */
#define PDUR_PDU_BCM_HVAC                   0x203U  /**< HVAC status */

/* Safety System PDUs */
#define PDUR_PDU_SAFETY_ABS_STATUS          0x300U  /**< ABS status */
#define PDUR_PDU_SAFETY_ESC_STATUS          0x301U  /**< ESC status */
#define PDUR_PDU_SAFETY_AIRBAG_STATUS       0x302U  /**< Airbag system status */
#define PDUR_PDU_SAFETY_CRASH_DATA          0x303U  /**< Crash event data */

/* Diagnostic PDUs */
#define PDUR_PDU_DIAG_REQUEST               0x7DFU  /**< UDS diagnostic request */
#define PDUR_PDU_DIAG_RESPONSE              0x7E8U  /**< UDS diagnostic response */

/* Gateway PDUs (between CAN1 and CAN2) */
#define PDUR_GATEWAY_BMS_TO_DISPLAY         0x400U  /**< BMS data to instrument cluster */
#define PDUR_GATEWAY_SAFETY_TO_DISPLAY      0x401U  /**< Safety data to display */

#endif /* PDUR_H */
