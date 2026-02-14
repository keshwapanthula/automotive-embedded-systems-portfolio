/**
 * @file DiagnosticManager.h
 * @brief Advanced Diagnostic Manager - Live Example Implementation
 * @details Production-ready diagnostic services with UDS protocol support
 * @version 1.0.0
 * @date 2026-01-19
 * 
 * @note Implements ISO 14229-1 UDS specification
 * @note Safety classification: ASIL-C
 * @note Real-time fault detection and management
 */

#ifndef DIAGNOSTIC_MANAGER_H
#define DIAGNOSTIC_MANAGER_H

#include "Std_Types.h"
#include "ComStack_Types.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/** @brief Diagnostic Manager module ID */
#define DIAG_MGR_MODULE_ID              (99U)

/** @brief Maximum number of DTCs */
#define DIAG_MAX_DTCS                   (256U)

/** @brief Maximum DID data length */
#define DIAG_MAX_DID_LENGTH             (4095U)

/** @brief Maximum routine data length */
#define DIAG_MAX_ROUTINE_DATA_LENGTH    (4092U)

/** @brief DTC status mask bits */
#define DTC_STATUS_TEST_FAILED          (0x01U)
#define DTC_STATUS_TEST_FAILED_THIS_OP  (0x02U)
#define DTC_STATUS_PENDING_DTC          (0x04U)
#define DTC_STATUS_CONFIRMED_DTC        (0x08U)
#define DTC_STATUS_TEST_NOT_COMPLETED   (0x10U)
#define DTC_STATUS_TEST_FAILED_SINCE_LAST_CLEAR (0x20U)
#define DTC_STATUS_TEST_NOT_COMPLETED_SINCE_LAST_CLEAR (0x40U)
#define DTC_STATUS_WARNING_INDICATOR    (0x80U)

/** @brief UDS Service IDs */
#define UDS_SERVICE_DIAGNOSTIC_SESSION_CONTROL      (0x10U)
#define UDS_SERVICE_ECU_RESET                       (0x11U)
#define UDS_SERVICE_CLEAR_DIAGNOSTIC_INFORMATION    (0x14U)
#define UDS_SERVICE_READ_DTC_INFORMATION            (0x19U)
#define UDS_SERVICE_READ_DATA_BY_IDENTIFIER         (0x22U)
#define UDS_SERVICE_READ_MEMORY_BY_ADDRESS          (0x23U)
#define UDS_SERVICE_READ_SCALING_DATA_BY_IDENTIFIER (0x24U)
#define UDS_SERVICE_SECURITY_ACCESS                 (0x27U)
#define UDS_SERVICE_COMMUNICATION_CONTROL           (0x28U)
#define UDS_SERVICE_WRITE_DATA_BY_IDENTIFIER        (0x2EU)
#define UDS_SERVICE_INPUT_OUTPUT_CONTROL            (0x2FU)
#define UDS_SERVICE_ROUTINE_CONTROL                 (0x31U)
#define UDS_SERVICE_REQUEST_DOWNLOAD                (0x34U)
#define UDS_SERVICE_REQUEST_UPLOAD                  (0x35U)
#define UDS_SERVICE_TRANSFER_DATA                   (0x36U)
#define UDS_SERVICE_REQUEST_TRANSFER_EXIT           (0x37U)
#define UDS_SERVICE_TESTER_PRESENT                  (0x3EU)

/** @brief Diagnostic Session Types */
#define DIAG_SESSION_DEFAULT                        (0x01U)
#define DIAG_SESSION_PROGRAMMING                    (0x02U)
#define DIAG_SESSION_EXTENDED_DIAGNOSTIC            (0x03U)
#define DIAG_SESSION_SAFETY_SYSTEM_DIAGNOSTIC       (0x04U)

/** @brief Security Access Levels */
#define DIAG_SECURITY_LEVEL_LOCKED                  (0x00U)
#define DIAG_SECURITY_LEVEL_1                       (0x01U)
#define DIAG_SECURITY_LEVEL_2                       (0x02U)
#define DIAG_SECURITY_LEVEL_SERVICE                 (0x03U)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/**
 * @brief Diagnostic session states
 */
typedef enum
{
    DIAG_SESSION_DEFAULT_SESSION = 0x01U,           /**< Default diagnostic session */
    DIAG_SESSION_PROGRAMMING_SESSION = 0x02U,       /**< Programming session */
    DIAG_SESSION_EXTENDED_DIAGNOSTIC_SESSION = 0x03U, /**< Extended diagnostic session */
    DIAG_SESSION_SAFETY_SYSTEM_DIAGNOSTIC_SESSION = 0x04U /**< Safety system diagnostic session */
} Diag_SessionType;

/**
 * @brief Security access states
 */
typedef enum
{
    DIAG_SECURITY_LOCKED = 0x00U,                   /**< Security locked */
    DIAG_SECURITY_SEED_REQUESTED = 0x01U,           /**< Seed requested */
    DIAG_SECURITY_UNLOCKED_LEVEL_1 = 0x02U,         /**< Unlocked level 1 */
    DIAG_SECURITY_UNLOCKED_LEVEL_2 = 0x03U,         /**< Unlocked level 2 */
    DIAG_SECURITY_UNLOCKED_SERVICE = 0x04U          /**< Service level unlocked */
} Diag_SecurityStateType;

/**
 * @brief DTC format identifier
 */
typedef enum
{
    DTC_FORMAT_OBD = 0x00U,                         /**< OBD-II DTC format */
    DTC_FORMAT_SAE_J1939_73 = 0x01U,               /**< SAE J1939-73 format */
    DTC_FORMAT_ISO_14229_1 = 0x02U,                /**< ISO 14229-1 format */
    DTC_FORMAT_SAE_J2012_DA_DTCFormat_00 = 0x03U   /**< SAE J2012 DA format */
} Diag_DTCFormatType;

/**
 * @brief DTC severity levels
 */
typedef enum
{
    DTC_SEVERITY_NO_SEVERITY = 0x00U,               /**< No severity information */
    DTC_SEVERITY_MAINTENANCE_ONLY = 0x20U,          /**< Maintenance only */
    DTC_SEVERITY_CHECK_AT_NEXT_HALT = 0x40U,        /**< Check at next halt */
    DTC_SEVERITY_CHECK_IMMEDIATELY = 0x80U          /**< Check immediately */
} Diag_DTCSeverityType;

/**
 * @brief Routine control states
 */
typedef enum
{
    ROUTINE_CONTROL_STOP = 0x00U,                   /**< Stop routine */
    ROUTINE_CONTROL_START = 0x01U,                  /**< Start routine */
    ROUTINE_CONTROL_REQUEST_RESULTS = 0x03U         /**< Request routine results */
} Diag_RoutineControlStateType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief DTC (Diagnostic Trouble Code) structure
 */
typedef struct
{
    uint32 DTCNumber;                               /**< DTC number (3 bytes) */
    uint8 DTCStatus;                                /**< DTC status byte */
    Diag_DTCSeverityType Severity;                  /**< DTC severity */
    uint8 FaultOccurrenceCounter;                   /**< Occurrence counter */
    uint8 AgingCounter;                             /**< Aging counter */
    uint32 TimeStamp;                               /**< Fault occurrence timestamp */
    uint16 FreezeFrameDataLength;                   /**< Freeze frame data length */
    uint8* FreezeFrameData;                         /**< Pointer to freeze frame data */
    boolean IsActive;                               /**< DTC active flag */
} Diag_DTCInfoType;

/**
 * @brief Data Identifier (DID) structure
 */
typedef struct
{
    uint16 DataIdentifier;                          /**< DID identifier */
    uint16 DataLength;                              /**< Data length in bytes */
    boolean IsReadable;                             /**< Read access permission */
    boolean IsWritable;                             /**< Write access permission */
    Diag_SessionType RequiredSession;               /**< Required diagnostic session */
    uint8 RequiredSecurityLevel;                    /**< Required security level */
    Std_ReturnType (*ReadDataFunction)(uint8* Data, uint16* DataLength); /**< Read function */
    Std_ReturnType (*WriteDataFunction)(const uint8* Data, uint16 DataLength); /**< Write function */
} Diag_DIDInfoType;

/**
 * @brief Routine information structure
 */
typedef struct
{
    uint16 RoutineIdentifier;                       /**< Routine identifier */
    Diag_RoutineControlStateType State;             /**< Current routine state */
    Diag_SessionType RequiredSession;               /**< Required diagnostic session */
    uint8 RequiredSecurityLevel;                    /**< Required security level */
    uint16 RequestDataLength;                       /**< Request data length */
    uint16 ResponseDataLength;                      /**< Response data length */
    Std_ReturnType (*StartRoutineFunction)(const uint8* RequestData, uint16 RequestLength,
                                          uint8* ResponseData, uint16* ResponseLength); /**< Start function */
    Std_ReturnType (*StopRoutineFunction)(const uint8* RequestData, uint16 RequestLength,
                                         uint8* ResponseData, uint16* ResponseLength); /**< Stop function */
    Std_ReturnType (*GetResultsFunction)(uint8* ResponseData, uint16* ResponseLength); /**< Results function */
} Diag_RoutineInfoType;

/**
 * @brief Diagnostic request structure
 */
typedef struct
{
    uint8 ServiceId;                                /**< UDS service identifier */
    uint8* RequestData;                             /**< Request data buffer */
    uint16 RequestLength;                           /**< Request data length */
    uint8* ResponseData;                            /**< Response data buffer */
    uint16 ResponseLength;                          /**< Response data length */
    uint16 MaxResponseLength;                       /**< Maximum response length */
    PduIdType RxPduId;                              /**< Receive PDU ID */
    PduIdType TxPduId;                              /**< Transmit PDU ID */
    uint32 P2ServerMax;                             /**< P2 server maximum timing */
    uint32 P2StarServerMax;                         /**< P2* server maximum timing */
} Diag_RequestType;

/**
 * @brief Diagnostic context structure
 */
typedef struct
{
    Diag_SessionType CurrentSession;                /**< Current diagnostic session */
    Diag_SecurityStateType SecurityState;           /**< Current security state */
    uint8 CurrentSecurityLevel;                     /**< Current security access level */
    uint32 SessionTimeout;                          /**< Session timeout counter */
    uint32 SecurityTimeout;                         /**< Security timeout counter */
    uint32 P2Timer;                                 /**< P2 timing timer */
    uint32 P2StarTimer;                             /**< P2* timing timer */
    boolean TesterPresent;                          /**< Tester present flag */
    boolean SuppressResponse;                       /**< Suppress positive response */
    uint32 SecuritySeed;                            /**< Generated security seed */
    uint8 SecurityAttempts;                         /**< Failed security attempts */
    uint32 LastRequestTime;                         /**< Last request timestamp */
} Diag_ContextType;

/**
 * @brief Diagnostic manager configuration
 */
typedef struct
{
    const Diag_DIDInfoType* DIDTable;               /**< DID configuration table */
    const Diag_RoutineInfoType* RoutineTable;       /**< Routine configuration table */
    uint16 NumDIDs;                                 /**< Number of configured DIDs */
    uint16 NumRoutines;                             /**< Number of configured routines */
    uint32 DefaultSessionTimeout;                   /**< Default session timeout (ms) */
    uint32 SecurityTimeout;                         /**< Security timeout (ms) */
    uint32 P2ServerMax;                             /**< P2 server maximum (ms) */
    uint32 P2StarServerMax;                         /**< P2* server maximum (ms) */
    uint8 MaxSecurityAttempts;                      /**< Maximum security attempts */
} Diag_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/** @brief Diagnostic Manager configuration */
extern const Diag_ConfigType Diag_Config;

/** @brief Diagnostic context */
extern Diag_ContextType Diag_Context;

/** @brief DTC storage array */
extern Diag_DTCInfoType Diag_DTCs[DIAG_MAX_DTCS];

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize Diagnostic Manager
 * @details Initialize the diagnostic manager with configuration
 * @param[in] ConfigPtr Pointer to configuration
 * @return void
 * @pre None
 * @post Diagnostic Manager is initialized
 */
void Diag_Init(const Diag_ConfigType* ConfigPtr);

/**
 * @brief Process diagnostic request
 * @details Main function to process incoming diagnostic requests
 * @param[in] Request Diagnostic request structure
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Diagnostic Manager is initialized
 * @post Request is processed
 */
Std_ReturnType Diag_ProcessRequest(const Diag_RequestType* Request);

/**
 * @brief Set DTC status
 * @details Set or update DTC status information
 * @param[in] DTCNumber DTC number
 * @param[in] Status New DTC status
 * @param[in] Severity DTC severity level
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Diagnostic Manager is initialized
 * @post DTC status is updated
 */
Std_ReturnType Diag_SetDTCStatus(uint32 DTCNumber, uint8 Status, Diag_DTCSeverityType Severity);

/**
 * @brief Clear DTC information
 * @details Clear single or multiple DTCs
 * @param[in] DTCNumber DTC number (0xFFFFFF for all DTCs)
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Diagnostic Manager is initialized
 * @post DTC(s) are cleared
 */
Std_ReturnType Diag_ClearDTC(uint32 DTCNumber);

/**
 * @brief Get DTC status
 * @details Retrieve current status of a DTC
 * @param[in] DTCNumber DTC number
 * @param[out] Status Pointer to status variable
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Diagnostic Manager is initialized
 * @post DTC status is retrieved
 */
Std_ReturnType Diag_GetDTCStatus(uint32 DTCNumber, uint8* Status);

/**
 * @brief Read Data by Identifier service (0x22)
 * @details UDS service 0x22 implementation
 * @param[in] DataIdentifier DID to read
 * @param[out] Data Data buffer
 * @param[in,out] DataLength Data length
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Valid diagnostic session and security level
 * @post DID data is read
 */
Std_ReturnType Diag_ReadDataByIdentifier(uint16 DataIdentifier, uint8* Data, uint16* DataLength);

/**
 * @brief Write Data by Identifier service (0x2E)
 * @details UDS service 0x2E implementation
 * @param[in] DataIdentifier DID to write
 * @param[in] Data Data to write
 * @param[in] DataLength Data length
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Valid diagnostic session and security level
 * @post DID data is written
 */
Std_ReturnType Diag_WriteDataByIdentifier(uint16 DataIdentifier, const uint8* Data, uint16 DataLength);

/**
 * @brief Routine Control service (0x31)
 * @details UDS service 0x31 implementation
 * @param[in] SubFunction Routine control sub-function
 * @param[in] RoutineIdentifier Routine identifier
 * @param[in] RequestData Request data
 * @param[in] RequestLength Request length
 * @param[out] ResponseData Response data
 * @param[in,out] ResponseLength Response length
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Valid diagnostic session and security level
 * @post Routine operation performed
 */
Std_ReturnType Diag_RoutineControl(uint8 SubFunction, uint16 RoutineIdentifier,
                                  const uint8* RequestData, uint16 RequestLength,
                                  uint8* ResponseData, uint16* ResponseLength);

/**
 * @brief Security Access service (0x27)
 * @details UDS service 0x27 implementation
 * @param[in] SubFunction Security access sub-function
 * @param[in] SecurityKey Security key (for key verification)
 * @param[out] SecuritySeed Generated seed (for seed request)
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Valid diagnostic session
 * @post Security state updated
 */
Std_ReturnType Diag_SecurityAccess(uint8 SubFunction, uint32 SecurityKey, uint32* SecuritySeed);

/**
 * @brief Diagnostic Session Control service (0x10)
 * @details UDS service 0x10 implementation
 * @param[in] SessionType Requested diagnostic session
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Diagnostic Manager is initialized
 * @post Diagnostic session changed
 */
Std_ReturnType Diag_SessionControl(Diag_SessionType SessionType);

/**
 * @brief ECU Reset service (0x11)
 * @details UDS service 0x11 implementation
 * @param[in] ResetType Type of reset to perform
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Valid diagnostic session and security level
 * @post ECU reset initiated
 */
Std_ReturnType Diag_ECUReset(uint8 ResetType);

/**
 * @brief Tester Present service (0x3E)
 * @details UDS service 0x3E implementation
 * @param[in] SuppressResponse Suppress positive response flag
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Valid diagnostic session
 * @post Session timeout refreshed
 */
Std_ReturnType Diag_TesterPresent(boolean SuppressResponse);

/**
 * @brief Main diagnostic function
 * @details Cyclic function for diagnostic timing and state management
 * @param void
 * @return void
 * @pre Diagnostic Manager is initialized
 * @post Diagnostic timers updated
 */
void Diag_MainFunction(void);

/**
 * @brief Generate security seed
 * @details Generate cryptographic seed for security access
 * @param[in] SecurityLevel Requested security level
 * @param[out] Seed Generated seed value
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Valid diagnostic session
 * @post Security seed generated
 */
Std_ReturnType Diag_GenerateSecuritySeed(uint8 SecurityLevel, uint32* Seed);

/**
 * @brief Verify security key
 * @details Verify provided security key against generated seed
 * @param[in] SecurityLevel Security level
 * @param[in] Seed Original seed value
 * @param[in] Key Provided security key
 * @return Std_ReturnType E_OK or E_NOT_OK
 * @pre Security seed was generated
 * @post Security key verified
 */
Std_ReturnType Diag_VerifySecurityKey(uint8 SecurityLevel, uint32 Seed, uint32 Key);

#endif /* DIAGNOSTIC_MANAGER_H */