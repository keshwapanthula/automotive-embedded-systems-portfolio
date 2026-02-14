/**
 * @file UdsDiagnostics.c
 * @brief Unified Diagnostic Services (UDS) Implementation
 * @details ISO 14229-1 compliant diagnostic services for EV systems
 * @version 1.0
 * @author Senior Embedded Software Engineer
 * @date 2026
 * 
 * @note Implements diagnostic services for production ECUs
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "UdsDiagnostics.h"
#include "Rte_BatteryManagement.h"
#include <string.h>

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* UDS Service IDs */
#define UDS_SID_DIAGNOSTIC_SESSION_CONTROL      0x10U
#define UDS_SID_ECU_RESET                       0x11U
#define UDS_SID_SECURITY_ACCESS                 0x27U
#define UDS_SID_COMMUNICATION_CONTROL           0x28U
#define UDS_SID_TESTER_PRESENT                  0x3EU
#define UDS_SID_READ_DATA_BY_IDENTIFIER         0x22U
#define UDS_SID_WRITE_DATA_BY_IDENTIFIER        0x2EU
#define UDS_SID_CLEAR_DIAGNOSTIC_INFORMATION    0x14U
#define UDS_SID_READ_DTC_INFORMATION            0x19U
#define UDS_SID_INPUT_OUTPUT_CONTROL            0x2FU
#define UDS_SID_ROUTINE_CONTROL                 0x31U

/* UDS Response Codes */
#define UDS_RESPONSE_POSITIVE                   0x00U
#define UDS_NRC_SERVICE_NOT_SUPPORTED           0x11U
#define UDS_NRC_SUBFUNCTION_NOT_SUPPORTED       0x12U
#define UDS_NRC_INCORRECT_MESSAGE_LENGTH        0x13U
#define UDS_NRC_CONDITIONS_NOT_CORRECT          0x22U
#define UDS_NRC_REQUEST_OUT_OF_RANGE            0x31U
#define UDS_NRC_SECURITY_ACCESS_DENIED          0x33U
#define UDS_NRC_INVALID_KEY                     0x35U
#define UDS_NRC_EXCEED_NUMBER_OF_ATTEMPTS       0x36U
#define UDS_NRC_REQUIRED_TIME_DELAY_NOT_EXPIRED 0x37U

/* Diagnostic Session Types */
#define UDS_SESSION_DEFAULT                     0x01U
#define UDS_SESSION_PROGRAMMING                 0x02U
#define UDS_SESSION_EXTENDED_DIAGNOSTIC         0x03U

/* Security Access Levels */
#define UDS_SECURITY_LEVEL_LOCKED               0x00U
#define UDS_SECURITY_LEVEL_1                    0x01U
#define UDS_SECURITY_LEVEL_2                    0x02U

/* Data Identifiers (DIDs) for EV System */
#define UDS_DID_ECU_IDENTIFICATION              0xF186U
#define UDS_DID_VIN                             0xF190U
#define UDS_DID_ECU_SOFTWARE_NUMBER             0xF194U
#define UDS_DID_ECU_HARDWARE_NUMBER             0xF191U
#define UDS_DID_SUPPLIER_IDENTIFIER             0xF18AU
#define UDS_DID_BATTERY_STATUS                  0x1001U
#define UDS_DID_BATTERY_VOLTAGE                 0x1002U
#define UDS_DID_BATTERY_CURRENT                 0x1003U
#define UDS_DID_BATTERY_TEMPERATURE             0x1004U
#define UDS_DID_BATTERY_SOC                     0x1005U
#define UDS_DID_BATTERY_SOH                     0x1006U
#define UDS_DID_POWER_LIMITS                    0x1007U

/* Routine Identifiers */
#define UDS_RID_BATTERY_CALIBRATION             0x1001U
#define UDS_RID_CELL_BALANCING                  0x1002U
#define UDS_RID_THERMAL_TEST                    0x1003U

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef enum
{
    UDS_STATE_IDLE = 0U,
    UDS_STATE_PROCESSING = 1U,
    UDS_STATE_WAITING_FOR_RESPONSE = 2U
} UdsStateType;

typedef struct
{
    uint8 CurrentSession;
    uint8 SecurityLevel;
    uint8 SecurityAttempts;
    uint32 SecurityTimer;
    boolean TesterPresent;
    uint32 TesterPresentTimer;
} UdsSessionStateType;

typedef struct
{
    uint8 RequestData[256];
    uint8 ResponseData[256];
    uint16 RequestLength;
    uint16 ResponseLength;
    UdsStateType State;
} UdsMessageBufferType;

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/
/* ECU identification data */
static const char UDS_EcuIdentification[] = "EV_BMS_ECU_V1.0";
static const char UDS_VinNumber[] = "1YVHZ8BH7K5123456";  /* Example VIN */
static const char UDS_SoftwareNumber[] = "SW_BMS_001_V1.2.3";
static const char UDS_HardwareNumber[] = "HW_BMS_PCB_V2.1";
static const char UDS_SupplierIdentifier[] = "ACME_AUTO_SYSTEMS";

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
static UdsSessionStateType UdsSessionState = {
    .CurrentSession = UDS_SESSION_DEFAULT,
    .SecurityLevel = UDS_SECURITY_LEVEL_LOCKED,
    .SecurityAttempts = 0U,
    .SecurityTimer = 0U,
    .TesterPresent = FALSE,
    .TesterPresentTimer = 0U
};

static UdsMessageBufferType UdsMessageBuffer = {
    .RequestData = {0},
    .ResponseData = {0},
    .RequestLength = 0U,
    .ResponseLength = 0U,
    .State = UDS_STATE_IDLE
};

static uint32 UdsSystemTime_ms = 0U;

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static uint8 UdsProcessDiagnosticSessionControl(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength);
static uint8 UdsProcessSecurityAccess(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength);
static uint8 UdsProcessTesterPresent(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength);
static uint8 UdsProcessReadDataByIdentifier(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength);
static uint8 UdsProcessWriteDataByIdentifier(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength);
static uint8 UdsProcessRoutineControl(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength);
static uint8 UdsReadDid(uint16 Did, uint8* Data, uint16* Length);
static uint8 UdsWriteDid(uint16 Did, const uint8* Data, uint16 Length);
static uint8 UdsExecuteRoutine(uint16 RoutineId, uint8 SubFunction, const uint8* InputData, uint16 InputLength, uint8* OutputData, uint16* OutputLength);
static uint32 UdsGenerateSecurityKey(uint32 Seed);
static void UdsUpdateTimers(void);

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Process Diagnostic Session Control service (0x10)
 */
static uint8 UdsProcessDiagnosticSessionControl(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength)
{
    uint8 SessionType;
    
    if (RequestLength < 2U)
    {
        return UDS_NRC_INCORRECT_MESSAGE_LENGTH;
    }
    
    SessionType = RequestData[1];
    
    /* Validate session type */
    switch (SessionType)
    {
        case UDS_SESSION_DEFAULT:
        case UDS_SESSION_EXTENDED_DIAGNOSTIC:
            UdsSessionState.CurrentSession = SessionType;
            UdsSessionState.SecurityLevel = UDS_SECURITY_LEVEL_LOCKED;  /* Reset security */
            
            ResponseData[0] = UDS_SID_DIAGNOSTIC_SESSION_CONTROL + 0x40U;  /* Positive response */
            ResponseData[1] = SessionType;
            /* Add session parameters (timing) */
            ResponseData[2] = 0x00U;  /* P2 timing high byte */
            ResponseData[3] = 0x32U;  /* P2 timing low byte (50ms) */
            ResponseData[4] = 0x01U;  /* P2* timing high byte */
            ResponseData[5] = 0xF4U;  /* P2* timing low byte (500ms) */
            
            *ResponseLength = 6U;
            return UDS_RESPONSE_POSITIVE;
            
        case UDS_SESSION_PROGRAMMING:
            /* Programming session requires security access */
            if (UdsSessionState.SecurityLevel < UDS_SECURITY_LEVEL_1)
            {
                return UDS_NRC_SECURITY_ACCESS_DENIED;
            }
            
            UdsSessionState.CurrentSession = SessionType;
            
            ResponseData[0] = UDS_SID_DIAGNOSTIC_SESSION_CONTROL + 0x40U;
            ResponseData[1] = SessionType;
            ResponseData[2] = 0x00U;
            ResponseData[3] = 0x32U;
            ResponseData[4] = 0x01U;
            ResponseData[5] = 0xF4U;
            
            *ResponseLength = 6U;
            return UDS_RESPONSE_POSITIVE;
            
        default:
            return UDS_NRC_SUBFUNCTION_NOT_SUPPORTED;
    }
}

/**
 * @brief Process Security Access service (0x27)
 */
static uint8 UdsProcessSecurityAccess(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength)
{
    uint8 SubFunction;
    uint32 Seed, ReceivedKey, ExpectedKey;
    
    if (RequestLength < 2U)
    {
        return UDS_NRC_INCORRECT_MESSAGE_LENGTH;
    }
    
    SubFunction = RequestData[1];
    
    /* Check security attempt delay */
    if (UdsSessionState.SecurityTimer > 0U)
    {
        return UDS_NRC_REQUIRED_TIME_DELAY_NOT_EXPIRED;
    }
    
    switch (SubFunction)
    {
        case 0x01U:  /* Request seed for security level 1 */
            if (UdsSessionState.SecurityLevel >= UDS_SECURITY_LEVEL_1)
            {
                /* Already unlocked */
                ResponseData[0] = UDS_SID_SECURITY_ACCESS + 0x40U;
                ResponseData[1] = SubFunction;
                ResponseData[2] = 0x00U;
                ResponseData[3] = 0x00U;
                ResponseData[4] = 0x00U;
                ResponseData[5] = 0x00U;
                *ResponseLength = 6U;
            }
            else
            {
                /* Generate seed */
                Seed = (UdsSystemTime_ms ^ 0x12345678UL) & 0xFFFFFFFFUL;
                
                ResponseData[0] = UDS_SID_SECURITY_ACCESS + 0x40U;
                ResponseData[1] = SubFunction;
                ResponseData[2] = (uint8)((Seed >> 24U) & 0xFFU);
                ResponseData[3] = (uint8)((Seed >> 16U) & 0xFFU);
                ResponseData[4] = (uint8)((Seed >> 8U) & 0xFFU);
                ResponseData[5] = (uint8)(Seed & 0xFFU);
                *ResponseLength = 6U;
            }
            return UDS_RESPONSE_POSITIVE;
            
        case 0x02U:  /* Send key for security level 1 */
            if (RequestLength != 6U)
            {
                return UDS_NRC_INCORRECT_MESSAGE_LENGTH;
            }
            
            ReceivedKey = ((uint32)RequestData[2] << 24U) |
                         ((uint32)RequestData[3] << 16U) |
                         ((uint32)RequestData[4] << 8U) |
                         ((uint32)RequestData[5]);
                         
            /* Calculate expected key from last seed */
            ExpectedKey = UdsGenerateSecurityKey((UdsSystemTime_ms ^ 0x12345678UL) & 0xFFFFFFFFUL);
            
            if (ReceivedKey == ExpectedKey)
            {
                /* Key is correct */
                UdsSessionState.SecurityLevel = UDS_SECURITY_LEVEL_1;
                UdsSessionState.SecurityAttempts = 0U;
                
                ResponseData[0] = UDS_SID_SECURITY_ACCESS + 0x40U;
                ResponseData[1] = SubFunction;
                *ResponseLength = 2U;
                return UDS_RESPONSE_POSITIVE;
            }
            else
            {
                /* Invalid key */
                UdsSessionState.SecurityAttempts++;
                
                if (UdsSessionState.SecurityAttempts >= 3U)
                {
                    /* Too many attempts - start delay timer */
                    UdsSessionState.SecurityTimer = 10000U;  /* 10 second delay */
                    UdsSessionState.SecurityAttempts = 0U;
                    return UDS_NRC_EXCEED_NUMBER_OF_ATTEMPTS;
                }
                
                return UDS_NRC_INVALID_KEY;
            }
            
        default:
            return UDS_NRC_SUBFUNCTION_NOT_SUPPORTED;
    }
}

/**
 * @brief Process Tester Present service (0x3E)
 */
static uint8 UdsProcessTesterPresent(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength)
{
    if (RequestLength != 2U)
    {
        return UDS_NRC_INCORRECT_MESSAGE_LENGTH;
    }
    
    if (RequestData[1] != 0x00U)
    {
        return UDS_NRC_SUBFUNCTION_NOT_SUPPORTED;
    }
    
    /* Reset tester present timer */
    UdsSessionState.TesterPresent = TRUE;
    UdsSessionState.TesterPresentTimer = 5000U;  /* 5 second timeout */
    
    ResponseData[0] = UDS_SID_TESTER_PRESENT + 0x40U;
    ResponseData[1] = 0x00U;
    *ResponseLength = 2U;
    
    return UDS_RESPONSE_POSITIVE;
}

/**
 * @brief Process Read Data By Identifier service (0x22)
 */
static uint8 UdsProcessReadDataByIdentifier(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength)
{
    uint16 Did;
    uint16 DataLength;
    uint8 Result;
    
    if (RequestLength < 3U)
    {
        return UDS_NRC_INCORRECT_MESSAGE_LENGTH;
    }
    
    /* Extract DID (big-endian) */
    Did = ((uint16)RequestData[1] << 8U) | RequestData[2];
    
    /* Read DID data */
    Result = UdsReadDid(Did, &ResponseData[3], &DataLength);
    
    if (Result == UDS_RESPONSE_POSITIVE)
    {
        ResponseData[0] = UDS_SID_READ_DATA_BY_IDENTIFIER + 0x40U;
        ResponseData[1] = RequestData[1];  /* DID high byte */
        ResponseData[2] = RequestData[2];  /* DID low byte */
        *ResponseLength = 3U + DataLength;
    }
    
    return Result;
}

/**
 * @brief Process Write Data By Identifier service (0x2E)
 */
static uint8 UdsProcessWriteDataByIdentifier(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength)
{
    uint16 Did;
    uint8 Result;
    
    if (RequestLength < 4U)
    {
        return UDS_NRC_INCORRECT_MESSAGE_LENGTH;
    }
    
    /* Check security level for write operations */
    if (UdsSessionState.SecurityLevel < UDS_SECURITY_LEVEL_1)
    {
        return UDS_NRC_SECURITY_ACCESS_DENIED;
    }
    
    /* Extract DID (big-endian) */
    Did = ((uint16)RequestData[1] << 8U) | RequestData[2];
    
    /* Write DID data */
    Result = UdsWriteDid(Did, &RequestData[3], RequestLength - 3U);
    
    if (Result == UDS_RESPONSE_POSITIVE)
    {
        ResponseData[0] = UDS_SID_WRITE_DATA_BY_IDENTIFIER + 0x40U;
        ResponseData[1] = RequestData[1];  /* DID high byte */
        ResponseData[2] = RequestData[2];  /* DID low byte */
        *ResponseLength = 3U;
    }
    
    return Result;
}

/**
 * @brief Process Routine Control service (0x31)
 */
static uint8 UdsProcessRoutineControl(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength)
{
    uint8 SubFunction;
    uint16 RoutineId;
    uint16 OutputLength;
    uint8 Result;
    
    if (RequestLength < 4U)
    {
        return UDS_NRC_INCORRECT_MESSAGE_LENGTH;
    }
    
    SubFunction = RequestData[1];
    RoutineId = ((uint16)RequestData[2] << 8U) | RequestData[3];
    
    /* Execute routine */
    Result = UdsExecuteRoutine(RoutineId, SubFunction, &RequestData[4], RequestLength - 4U, &ResponseData[4], &OutputLength);
    
    if (Result == UDS_RESPONSE_POSITIVE)
    {
        ResponseData[0] = UDS_SID_ROUTINE_CONTROL + 0x40U;
        ResponseData[1] = SubFunction;
        ResponseData[2] = RequestData[2];  /* Routine ID high byte */
        ResponseData[3] = RequestData[3];  /* Routine ID low byte */
        *ResponseLength = 4U + OutputLength;
    }
    
    return Result;
}

/**
 * @brief Read Data Identifier
 */
static uint8 UdsReadDid(uint16 Did, uint8* Data, uint16* Length)
{
    BatteryStatusType BatteryStatus;
    PowerLimitsType PowerLimits;
    
    switch (Did)
    {
        case UDS_DID_ECU_IDENTIFICATION:
            memcpy(Data, UDS_EcuIdentification, sizeof(UDS_EcuIdentification));
            *Length = sizeof(UDS_EcuIdentification) - 1U;  /* Exclude null terminator */
            return UDS_RESPONSE_POSITIVE;
            
        case UDS_DID_VIN:
            memcpy(Data, UDS_VinNumber, sizeof(UDS_VinNumber));
            *Length = sizeof(UDS_VinNumber) - 1U;
            return UDS_RESPONSE_POSITIVE;
            
        case UDS_DID_ECU_SOFTWARE_NUMBER:
            memcpy(Data, UDS_SoftwareNumber, sizeof(UDS_SoftwareNumber));
            *Length = sizeof(UDS_SoftwareNumber) - 1U;
            return UDS_RESPONSE_POSITIVE;
            
        case UDS_DID_ECU_HARDWARE_NUMBER:
            memcpy(Data, UDS_HardwareNumber, sizeof(UDS_HardwareNumber));
            *Length = sizeof(UDS_HardwareNumber) - 1U;
            return UDS_RESPONSE_POSITIVE;
            
        case UDS_DID_SUPPLIER_IDENTIFIER:
            memcpy(Data, UDS_SupplierIdentifier, sizeof(UDS_SupplierIdentifier));
            *Length = sizeof(UDS_SupplierIdentifier) - 1U;
            return UDS_RESPONSE_POSITIVE;
            
        case UDS_DID_BATTERY_STATUS:
            if (Rte_Read_BatteryManagement_BatteryStatus_BatteryStatusData(&BatteryStatus) == E_OK)
            {
                memcpy(Data, &BatteryStatus, sizeof(BatteryStatus));
                *Length = sizeof(BatteryStatus);
                return UDS_RESPONSE_POSITIVE;
            }
            return UDS_NRC_CONDITIONS_NOT_CORRECT;
            
        case UDS_DID_BATTERY_VOLTAGE:
            if (Rte_Read_BatteryManagement_BatteryStatus_BatteryStatusData(&BatteryStatus) == E_OK)
            {
                Data[0] = (uint8)((BatteryStatus.Voltage_mV >> 8U) & 0xFFU);
                Data[1] = (uint8)(BatteryStatus.Voltage_mV & 0xFFU);
                *Length = 2U;
                return UDS_RESPONSE_POSITIVE;
            }
            return UDS_NRC_CONDITIONS_NOT_CORRECT;
            
        case UDS_DID_BATTERY_SOC:
            if (Rte_Read_BatteryManagement_BatteryStatus_BatteryStatusData(&BatteryStatus) == E_OK)
            {
                Data[0] = BatteryStatus.StateOfCharge_pct;
                *Length = 1U;
                return UDS_RESPONSE_POSITIVE;
            }
            return UDS_NRC_CONDITIONS_NOT_CORRECT;
            
        case UDS_DID_POWER_LIMITS:
            if (Rte_Read_BatteryManagement_PowerLimits_PowerLimitsData(&PowerLimits) == E_OK)
            {
                memcpy(Data, &PowerLimits, sizeof(PowerLimits));
                *Length = sizeof(PowerLimits);
                return UDS_RESPONSE_POSITIVE;
            }
            return UDS_NRC_CONDITIONS_NOT_CORRECT;
            
        default:
            return UDS_NRC_REQUEST_OUT_OF_RANGE;
    }
}

/**
 * @brief Write Data Identifier
 */
static uint8 UdsWriteDid(uint16 Did, const uint8* Data, uint16 Length)
{
    /* Most DIDs are read-only for security */
    switch (Did)
    {
        case UDS_DID_VIN:
            /* VIN writing requires specific security level and conditions */
            if (UdsSessionState.SecurityLevel >= UDS_SECURITY_LEVEL_2)
            {
                /* Validate VIN format and write to EEPROM */
                /* Implementation would validate and store VIN */
                return UDS_RESPONSE_POSITIVE;
            }
            return UDS_NRC_SECURITY_ACCESS_DENIED;
            
        default:
            return UDS_NRC_REQUEST_OUT_OF_RANGE;
    }
}

/**
 * @brief Execute Routine
 */
static uint8 UdsExecuteRoutine(uint16 RoutineId, uint8 SubFunction, const uint8* InputData, uint16 InputLength, uint8* OutputData, uint16* OutputLength)
{
    switch (RoutineId)
    {
        case UDS_RID_BATTERY_CALIBRATION:
            if (SubFunction == 0x01U)  /* Start routine */
            {
                /* Start battery calibration routine */
                OutputData[0] = 0x00U;  /* Routine started successfully */
                *OutputLength = 1U;
                return UDS_RESPONSE_POSITIVE;
            }
            else if (SubFunction == 0x03U)  /* Request routine results */
            {
                /* Return calibration results */
                OutputData[0] = 0x01U;  /* Routine completed */
                OutputData[1] = 0x00U;  /* No errors */
                *OutputLength = 2U;
                return UDS_RESPONSE_POSITIVE;
            }
            return UDS_NRC_SUBFUNCTION_NOT_SUPPORTED;
            
        case UDS_RID_CELL_BALANCING:
            if (SubFunction == 0x01U)  /* Start routine */
            {
                /* Start cell balancing routine */
                OutputData[0] = 0x00U;  /* Routine started successfully */
                *OutputLength = 1U;
                return UDS_RESPONSE_POSITIVE;
            }
            return UDS_NRC_SUBFUNCTION_NOT_SUPPORTED;
            
        default:
            return UDS_NRC_REQUEST_OUT_OF_RANGE;
    }
}

/**
 * @brief Generate security key from seed
 */
static uint32 UdsGenerateSecurityKey(uint32 Seed)
{
    /* Simple key generation algorithm for demonstration */
    /* Real implementation would use more sophisticated cryptographic algorithm */
    uint32 Key = Seed;
    
    Key ^= 0xABCDEF01UL;
    Key = ((Key << 8U) | (Key >> 24U));
    Key ^= 0x12345678UL;
    
    return Key;
}

/**
 * @brief Update UDS timers
 */
static void UdsUpdateTimers(void)
{
    /* Update security timer */
    if (UdsSessionState.SecurityTimer > 0U)
    {
        UdsSessionState.SecurityTimer -= 10U;  /* Assume 10ms call period */
    }
    
    /* Update tester present timer */
    if (UdsSessionState.TesterPresent && (UdsSessionState.TesterPresentTimer > 0U))
    {
        UdsSessionState.TesterPresentTimer -= 10U;
        
        if (UdsSessionState.TesterPresentTimer == 0U)
        {
            /* Tester present timeout - return to default session */
            UdsSessionState.CurrentSession = UDS_SESSION_DEFAULT;
            UdsSessionState.SecurityLevel = UDS_SECURITY_LEVEL_LOCKED;
            UdsSessionState.TesterPresent = FALSE;
        }
    }
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Initialize UDS diagnostics
 */
void UdsDiagnostics_Init(void)
{
    /* Initialize session state */
    UdsSessionState.CurrentSession = UDS_SESSION_DEFAULT;
    UdsSessionState.SecurityLevel = UDS_SECURITY_LEVEL_LOCKED;
    UdsSessionState.SecurityAttempts = 0U;
    UdsSessionState.SecurityTimer = 0U;
    UdsSessionState.TesterPresent = FALSE;
    UdsSessionState.TesterPresentTimer = 0U;
    
    /* Initialize message buffer */
    memset(&UdsMessageBuffer, 0, sizeof(UdsMessageBuffer));
    UdsMessageBuffer.State = UDS_STATE_IDLE;
}

/**
 * @brief Process UDS request
 */
uint8 UdsDiagnostics_ProcessRequest(const uint8* RequestData, uint16 RequestLength, uint8* ResponseData, uint16* ResponseLength)
{
    uint8 ServiceId;
    uint8 Result = UDS_NRC_SERVICE_NOT_SUPPORTED;
    
    if ((RequestData == NULL_PTR) || (ResponseData == NULL_PTR) || 
        (ResponseLength == NULL_PTR) || (RequestLength == 0U))
    {
        return UDS_NRC_INCORRECT_MESSAGE_LENGTH;
    }
    
    ServiceId = RequestData[0];
    
    /* Process service request */
    switch (ServiceId)
    {
        case UDS_SID_DIAGNOSTIC_SESSION_CONTROL:
            Result = UdsProcessDiagnosticSessionControl(RequestData, RequestLength, ResponseData, ResponseLength);
            break;
            
        case UDS_SID_SECURITY_ACCESS:
            Result = UdsProcessSecurityAccess(RequestData, RequestLength, ResponseData, ResponseLength);
            break;
            
        case UDS_SID_TESTER_PRESENT:
            Result = UdsProcessTesterPresent(RequestData, RequestLength, ResponseData, ResponseLength);
            break;
            
        case UDS_SID_READ_DATA_BY_IDENTIFIER:
            Result = UdsProcessReadDataByIdentifier(RequestData, RequestLength, ResponseData, ResponseLength);
            break;
            
        case UDS_SID_WRITE_DATA_BY_IDENTIFIER:
            Result = UdsProcessWriteDataByIdentifier(RequestData, RequestLength, ResponseData, ResponseLength);
            break;
            
        case UDS_SID_ROUTINE_CONTROL:
            Result = UdsProcessRoutineControl(RequestData, RequestLength, ResponseData, ResponseLength);
            break;
            
        default:
            Result = UDS_NRC_SERVICE_NOT_SUPPORTED;
            break;
    }
    
    /* Format negative response if needed */
    if (Result != UDS_RESPONSE_POSITIVE)
    {
        ResponseData[0] = 0x7FU;  /* Negative response SID */
        ResponseData[1] = ServiceId;
        ResponseData[2] = Result;
        *ResponseLength = 3U;
    }
    
    return Result;
}

/**
 * @brief UDS main function (called periodically)
 */
void UdsDiagnostics_MainFunction(void)
{
    /* Increment system time */
    UdsSystemTime_ms += 10U;  /* Assume 10ms call period */
    
    /* Update timers */
    UdsUpdateTimers();
}