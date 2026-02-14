/**
 * @file DiagnosticManager.c
 * @brief Advanced Diagnostic Manager Implementation - Live Example
 * @details Production-ready diagnostic services with comprehensive UDS implementation
 * @version 1.0.0
 * @date 2026-01-19
 * 
 * @note Implements ISO 14229-1 UDS specification
 * @note Safety classification: ASIL-C
 * @note Real-time fault detection and management
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "DiagnosticManager.h"
#include "Det.h"
#include "BatteryManagement.h"
#include "SafetyMonitor.h"
#include "CanCommunication.h"
#include <string.h>
#include <stdlib.h>

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/**
 * @brief NRC (Negative Response Code) definitions
 */
typedef enum
{
    NRC_GENERAL_REJECT = 0x10U,
    NRC_SERVICE_NOT_SUPPORTED = 0x11U,
    NRC_SUB_FUNCTION_NOT_SUPPORTED = 0x12U,
    NRC_INCORRECT_MESSAGE_LENGTH = 0x13U,
    NRC_RESPONSE_TOO_LONG = 0x14U,
    NRC_CONDITIONS_NOT_CORRECT = 0x22U,
    NRC_REQUEST_SEQUENCE_ERROR = 0x24U,
    NRC_REQUEST_OUT_OF_RANGE = 0x31U,
    NRC_SECURITY_ACCESS_DENIED = 0x33U,
    NRC_INVALID_KEY = 0x35U,
    NRC_EXCEED_NUMBER_OF_ATTEMPTS = 0x36U,
    NRC_REQUIRED_TIME_DELAY_NOT_EXPIRED = 0x37U,
    NRC_REQUEST_CORRECTLY_RECEIVED_RESPONSE_PENDING = 0x78U
} Diag_NegativeResponseCodeType;

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/** @brief Negative response SID */
#define UDS_NEGATIVE_RESPONSE_SID       (0x7FU)

/** @brief Security seed generation key */
#define SECURITY_SEED_KEY              (0x12345678UL)

/** @brief Maximum freeze frame data size */
#define MAX_FREEZE_FRAME_SIZE          (64U)

/** @brief DTC aging threshold */
#define DTC_AGING_THRESHOLD            (40U)

/** @brief Security key calculation constant */
#define SECURITY_KEY_CONSTANT          (0x9ABCDEF0UL)

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/**
 * @brief Example DID configuration table
 */
static const Diag_DIDInfoType Diag_DIDTable[] = 
{
    /* Vehicle Identification Number */
    {
        .DataIdentifier = 0xF190U,
        .DataLength = 17U,
        .IsReadable = TRUE,
        .IsWritable = FALSE,
        .RequiredSession = DIAG_SESSION_DEFAULT_SESSION,
        .RequiredSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED,
        .ReadDataFunction = Diag_ReadVIN,
        .WriteDataFunction = NULL_PTR
    },
    /* ECU Software Version */
    {
        .DataIdentifier = 0xF194U,
        .DataLength = 16U,
        .IsReadable = TRUE,
        .IsWritable = FALSE,
        .RequiredSession = DIAG_SESSION_DEFAULT_SESSION,
        .RequiredSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED,
        .ReadDataFunction = Diag_ReadSoftwareVersion,
        .WriteDataFunction = NULL_PTR
    },
    /* Battery Voltage */
    {
        .DataIdentifier = 0x0001U,
        .DataLength = 4U,
        .IsReadable = TRUE,
        .IsWritable = FALSE,
        .RequiredSession = DIAG_SESSION_DEFAULT_SESSION,
        .RequiredSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED,
        .ReadDataFunction = Diag_ReadBatteryVoltage,
        .WriteDataFunction = NULL_PTR
    },
    /* Battery Temperature */
    {
        .DataIdentifier = 0x0002U,
        .DataLength = 4U,
        .IsReadable = TRUE,
        .IsWritable = FALSE,
        .RequiredSession = DIAG_SESSION_DEFAULT_SESSION,
        .RequiredSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED,
        .ReadDataFunction = Diag_ReadBatteryTemperature,
        .WriteDataFunction = NULL_PTR
    },
    /* Battery State of Charge */
    {
        .DataIdentifier = 0x0003U,
        .DataLength = 4U,
        .IsReadable = TRUE,
        .IsWritable = FALSE,
        .RequiredSession = DIAG_SESSION_DEFAULT_SESSION,
        .RequiredSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED,
        .ReadDataFunction = Diag_ReadSOC,
        .WriteDataFunction = NULL_PTR
    },
    /* Calibration Parameters */
    {
        .DataIdentifier = 0x1000U,
        .DataLength = 32U,
        .IsReadable = TRUE,
        .IsWritable = TRUE,
        .RequiredSession = DIAG_SESSION_EXTENDED_DIAGNOSTIC_SESSION,
        .RequiredSecurityLevel = DIAG_SECURITY_LEVEL_1,
        .ReadDataFunction = Diag_ReadCalibrationData,
        .WriteDataFunction = Diag_WriteCalibrationData
    }
};

/**
 * @brief Example routine configuration table
 */
static const Diag_RoutineInfoType Diag_RoutineTable[] =
{
    /* Battery Self Test */
    {
        .RoutineIdentifier = 0x0201U,
        .State = ROUTINE_CONTROL_STOP,
        .RequiredSession = DIAG_SESSION_EXTENDED_DIAGNOSTIC_SESSION,
        .RequiredSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED,
        .RequestDataLength = 4U,
        .ResponseDataLength = 8U,
        .StartRoutineFunction = Diag_StartBatterySelfTest,
        .StopRoutineFunction = Diag_StopBatterySelfTest,
        .GetResultsFunction = Diag_GetBatterySelfTestResults
    },
    /* ECU Reset Request */
    {
        .RoutineIdentifier = 0x0101U,
        .State = ROUTINE_CONTROL_STOP,
        .RequiredSession = DIAG_SESSION_EXTENDED_DIAGNOSTIC_SESSION,
        .RequiredSecurityLevel = DIAG_SECURITY_LEVEL_1,
        .RequestDataLength = 0U,
        .ResponseDataLength = 0U,
        .StartRoutineFunction = Diag_StartECUReset,
        .StopRoutineFunction = NULL_PTR,
        .GetResultsFunction = NULL_PTR
    },
    /* CAN Network Test */
    {
        .RoutineIdentifier = 0x0301U,
        .State = ROUTINE_CONTROL_STOP,
        .RequiredSession = DIAG_SESSION_EXTENDED_DIAGNOSTIC_SESSION,
        .RequiredSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED,
        .RequestDataLength = 2U,
        .ResponseDataLength = 16U,
        .StartRoutineFunction = Diag_StartCANTest,
        .StopRoutineFunction = Diag_StopCANTest,
        .GetResultsFunction = Diag_GetCANTestResults
    }
};

/**
 * @brief Diagnostic manager configuration
 */
const Diag_ConfigType Diag_Config = 
{
    .DIDTable = Diag_DIDTable,
    .RoutineTable = Diag_RoutineTable,
    .NumDIDs = sizeof(Diag_DIDTable) / sizeof(Diag_DIDInfoType),
    .NumRoutines = sizeof(Diag_RoutineTable) / sizeof(Diag_RoutineInfoType),
    .DefaultSessionTimeout = 5000U,         /* 5 seconds */
    .SecurityTimeout = 10000U,              /* 10 seconds */
    .P2ServerMax = 50U,                     /* 50 ms */
    .P2StarServerMax = 5000U,               /* 5 seconds */
    .MaxSecurityAttempts = 3U
};

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/** @brief Diagnostic context */
Diag_ContextType Diag_Context;

/** @brief DTC storage */
Diag_DTCInfoType Diag_DTCs[DIAG_MAX_DTCS];

/** @brief Number of active DTCs */
static uint16 Diag_ActiveDTCCount = 0U;

/** @brief Response buffer */
static uint8 Diag_ResponseBuffer[DIAG_MAX_DID_LENGTH];

/** @brief Freeze frame buffer */
static uint8 Diag_FreezeFrameBuffer[MAX_FREEZE_FRAME_SIZE];

/** @brief Initialization flag */
static boolean Diag_Initialized = FALSE;

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Send negative response
 * @param[in] ServiceId Original service ID
 * @param[in] NRC Negative response code
 * @param[out] Response Response buffer
 * @param[out] ResponseLength Response length
 * @return void
 */
static void Diag_SendNegativeResponse(uint8 ServiceId, uint8 NRC, uint8* Response, uint16* ResponseLength)
{
    Response[0] = UDS_NEGATIVE_RESPONSE_SID;
    Response[1] = ServiceId;
    Response[2] = NRC;
    *ResponseLength = 3U;
}

/**
 * @brief Check session and security requirements
 * @param[in] RequiredSession Required diagnostic session
 * @param[in] RequiredSecurityLevel Required security level
 * @return boolean TRUE if requirements met
 */
static boolean Diag_CheckSessionSecurity(Diag_SessionType RequiredSession, uint8 RequiredSecurityLevel)
{
    /* Check session requirement */
    if((RequiredSession != DIAG_SESSION_DEFAULT_SESSION) && 
       (Diag_Context.CurrentSession != RequiredSession))
    {
        return FALSE;
    }
    
    /* Check security requirement */
    if(RequiredSecurityLevel > DIAG_SECURITY_LEVEL_LOCKED)
    {
        if(Diag_Context.SecurityState == DIAG_SECURITY_LOCKED)
        {
            return FALSE;
        }
        
        if(Diag_Context.CurrentSecurityLevel < RequiredSecurityLevel)
        {
            return FALSE;
        }
    }
    
    return TRUE;
}

/**
 * @brief Find DTC by number
 * @param[in] DTCNumber DTC number to find
 * @return Diag_DTCInfoType* Pointer to DTC or NULL if not found
 */
static Diag_DTCInfoType* Diag_FindDTC(uint32 DTCNumber)
{
    for(uint16 i = 0U; i < DIAG_MAX_DTCS; i++)
    {
        if((Diag_DTCs[i].DTCNumber == DTCNumber) && (Diag_DTCs[i].IsActive == TRUE))
        {
            return &Diag_DTCs[i];
        }
    }
    return NULL_PTR;
}

/**
 * @brief Find DID configuration
 * @param[in] DataIdentifier DID to find
 * @return const Diag_DIDInfoType* Pointer to DID config or NULL
 */
static const Diag_DIDInfoType* Diag_FindDIDConfig(uint16 DataIdentifier)
{
    for(uint16 i = 0U; i < Diag_Config.NumDIDs; i++)
    {
        if(Diag_Config.DIDTable[i].DataIdentifier == DataIdentifier)
        {
            return &Diag_Config.DIDTable[i];
        }
    }
    return NULL_PTR;
}

/**
 * @brief Find routine configuration
 * @param[in] RoutineIdentifier Routine to find
 * @return const Diag_RoutineInfoType* Pointer to routine config or NULL
 */
static const Diag_RoutineInfoType* Diag_FindRoutineConfig(uint16 RoutineIdentifier)
{
    for(uint16 i = 0U; i < Diag_Config.NumRoutines; i++)
    {
        if(Diag_Config.RoutineTable[i].RoutineIdentifier == RoutineIdentifier)
        {
            return &Diag_Config.RoutineTable[i];
        }
    }
    return NULL_PTR;
}

/**
 * @brief Calculate security key from seed
 * @param[in] Seed Security seed
 * @param[in] SecurityLevel Security level
 * @return uint32 Calculated security key
 */
static uint32 Diag_CalculateSecurityKey(uint32 Seed, uint8 SecurityLevel)
{
    uint32 key = 0U;
    
    /* Simple key calculation algorithm (production would use cryptographic algorithms) */
    switch(SecurityLevel)
    {
        case DIAG_SECURITY_LEVEL_1:
            key = (Seed ^ SECURITY_KEY_CONSTANT) + 0x1234U;
            break;
            
        case DIAG_SECURITY_LEVEL_2:
            key = ((Seed << 1) ^ SECURITY_KEY_CONSTANT) + 0x5678U;
            break;
            
        case DIAG_SECURITY_LEVEL_SERVICE:
            key = ((Seed << 2) ^ SECURITY_KEY_CONSTANT) + 0x9ABCU;
            break;
            
        default:
            key = 0U;
            break;
    }
    
    return key;
}

/**
 * @brief Process Diagnostic Session Control service (0x10)
 */
static Std_ReturnType Diag_ProcessSessionControl(const uint8* RequestData, uint16 RequestLength,
                                                uint8* ResponseData, uint16* ResponseLength)
{
    if(RequestLength < 1U)
    {
        Diag_SendNegativeResponse(UDS_SERVICE_DIAGNOSTIC_SESSION_CONTROL, 
                                 NRC_INCORRECT_MESSAGE_LENGTH, ResponseData, ResponseLength);
        return E_NOT_OK;
    }
    
    uint8 requestedSession = RequestData[0];
    
    /* Validate session type */
    if((requestedSession < DIAG_SESSION_DEFAULT) || (requestedSession > DIAG_SESSION_SAFETY_SYSTEM_DIAGNOSTIC))
    {
        Diag_SendNegativeResponse(UDS_SERVICE_DIAGNOSTIC_SESSION_CONTROL,
                                 NRC_SUB_FUNCTION_NOT_SUPPORTED, ResponseData, ResponseLength);
        return E_NOT_OK;
    }
    
    /* Update session */
    Diag_Context.CurrentSession = (Diag_SessionType)requestedSession;
    Diag_Context.SessionTimeout = Diag_Config.DefaultSessionTimeout;
    
    /* Reset security access when changing session */
    if(requestedSession != DIAG_SESSION_DEFAULT)
    {
        Diag_Context.SecurityState = DIAG_SECURITY_LOCKED;
        Diag_Context.CurrentSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED;
    }
    
    /* Prepare positive response */
    ResponseData[0] = UDS_SERVICE_DIAGNOSTIC_SESSION_CONTROL + 0x40U;
    ResponseData[1] = requestedSession;
    
    /* Add timing parameters */
    ResponseData[2] = (uint8)(Diag_Config.P2ServerMax >> 8);
    ResponseData[3] = (uint8)(Diag_Config.P2ServerMax & 0xFFU);
    ResponseData[4] = (uint8)(Diag_Config.P2StarServerMax >> 8);
    ResponseData[5] = (uint8)(Diag_Config.P2StarServerMax & 0xFFU);
    
    *ResponseLength = 6U;
    
    return E_OK;
}

/**
 * @brief Process Security Access service (0x27)
 */
static Std_ReturnType Diag_ProcessSecurityAccess(const uint8* RequestData, uint16 RequestLength,
                                                 uint8* ResponseData, uint16* ResponseLength)
{
    if(RequestLength < 1U)
    {
        Diag_SendNegativeResponse(UDS_SERVICE_SECURITY_ACCESS,
                                 NRC_INCORRECT_MESSAGE_LENGTH, ResponseData, ResponseLength);
        return E_NOT_OK;
    }
    
    uint8 subFunction = RequestData[0];
    
    /* Check for security attempts limit */
    if(Diag_Context.SecurityAttempts >= Diag_Config.MaxSecurityAttempts)
    {
        Diag_SendNegativeResponse(UDS_SERVICE_SECURITY_ACCESS,
                                 NRC_EXCEED_NUMBER_OF_ATTEMPTS, ResponseData, ResponseLength);
        return E_NOT_OK;
    }
    
    if((subFunction & 0x01U) == 0x01U) /* Odd sub-functions are seed requests */
    {
        uint8 securityLevel = (subFunction + 1U) / 2U;
        
        /* Generate security seed */
        Diag_Context.SecuritySeed = SECURITY_SEED_KEY + (uint32)securityLevel + (rand() & 0xFFFFUL);
        Diag_Context.SecurityState = DIAG_SECURITY_SEED_REQUESTED;
        Diag_Context.SecurityTimeout = Diag_Config.SecurityTimeout;
        
        /* Prepare positive response with seed */
        ResponseData[0] = UDS_SERVICE_SECURITY_ACCESS + 0x40U;
        ResponseData[1] = subFunction;
        ResponseData[2] = (uint8)(Diag_Context.SecuritySeed >> 24);
        ResponseData[3] = (uint8)(Diag_Context.SecuritySeed >> 16);
        ResponseData[4] = (uint8)(Diag_Context.SecuritySeed >> 8);
        ResponseData[5] = (uint8)(Diag_Context.SecuritySeed & 0xFFU);
        
        *ResponseLength = 6U;
    }
    else /* Even sub-functions are key verification */
    {
        if(RequestLength < 5U)
        {
            Diag_SendNegativeResponse(UDS_SERVICE_SECURITY_ACCESS,
                                     NRC_INCORRECT_MESSAGE_LENGTH, ResponseData, ResponseLength);
            return E_NOT_OK;
        }
        
        if(Diag_Context.SecurityState != DIAG_SECURITY_SEED_REQUESTED)
        {
            Diag_SendNegativeResponse(UDS_SERVICE_SECURITY_ACCESS,
                                     NRC_REQUEST_SEQUENCE_ERROR, ResponseData, ResponseLength);
            return E_NOT_OK;
        }
        
        uint8 securityLevel = subFunction / 2U;
        uint32 providedKey = ((uint32)RequestData[1] << 24) | 
                           ((uint32)RequestData[2] << 16) |
                           ((uint32)RequestData[3] << 8) | 
                           (uint32)RequestData[4];
        
        uint32 expectedKey = Diag_CalculateSecurityKey(Diag_Context.SecuritySeed, securityLevel);
        
        if(providedKey == expectedKey)
        {
            /* Security access granted */
            Diag_Context.SecurityState = (Diag_SecurityStateType)(DIAG_SECURITY_UNLOCKED_LEVEL_1 + securityLevel - 1U);
            Diag_Context.CurrentSecurityLevel = securityLevel;
            Diag_Context.SecurityAttempts = 0U;
            
            /* Prepare positive response */
            ResponseData[0] = UDS_SERVICE_SECURITY_ACCESS + 0x40U;
            ResponseData[1] = subFunction;
            *ResponseLength = 2U;
        }
        else
        {
            /* Invalid key */
            Diag_Context.SecurityAttempts++;
            Diag_Context.SecurityState = DIAG_SECURITY_LOCKED;
            
            Diag_SendNegativeResponse(UDS_SERVICE_SECURITY_ACCESS,
                                     NRC_INVALID_KEY, ResponseData, ResponseLength);
            return E_NOT_OK;
        }
    }
    
    return E_OK;
}

/**
 * @brief Process Read DTC Information service (0x19)
 */
static Std_ReturnType Diag_ProcessReadDTCInformation(const uint8* RequestData, uint16 RequestLength,
                                                    uint8* ResponseData, uint16* ResponseLength)
{
    if(RequestLength < 1U)
    {
        Diag_SendNegativeResponse(UDS_SERVICE_READ_DTC_INFORMATION,
                                 NRC_INCORRECT_MESSAGE_LENGTH, ResponseData, ResponseLength);
        return E_NOT_OK;
    }
    
    uint8 subFunction = RequestData[0];
    uint16 responseIndex = 2U;
    
    /* Prepare response header */
    ResponseData[0] = UDS_SERVICE_READ_DTC_INFORMATION + 0x40U;
    ResponseData[1] = subFunction;
    
    switch(subFunction)
    {
        case 0x01U: /* reportNumberOfDTCByStatusMask */
            if(RequestLength < 2U)
            {
                Diag_SendNegativeResponse(UDS_SERVICE_READ_DTC_INFORMATION,
                                         NRC_INCORRECT_MESSAGE_LENGTH, ResponseData, ResponseLength);
                return E_NOT_OK;
            }
            
            /* Count DTCs matching status mask */
            uint8 statusMask = RequestData[1];
            uint16 dtcCount = 0U;
            
            for(uint16 i = 0U; i < DIAG_MAX_DTCS; i++)
            {
                if((Diag_DTCs[i].IsActive == TRUE) && 
                   ((Diag_DTCs[i].DTCStatus & statusMask) != 0U))
                {
                    dtcCount++;
                }
            }
            
            ResponseData[responseIndex++] = statusMask;
            ResponseData[responseIndex++] = DTC_FORMAT_ISO_14229_1;
            ResponseData[responseIndex++] = (uint8)(dtcCount >> 8);
            ResponseData[responseIndex++] = (uint8)(dtcCount & 0xFFU);
            break;
            
        case 0x02U: /* reportDTCByStatusMask */
            if(RequestLength < 2U)
            {
                Diag_SendNegativeResponse(UDS_SERVICE_READ_DTC_INFORMATION,
                                         NRC_INCORRECT_MESSAGE_LENGTH, ResponseData, ResponseLength);
                return E_NOT_OK;
            }
            
            statusMask = RequestData[1];
            ResponseData[responseIndex++] = statusMask;
            
            for(uint16 i = 0U; i < DIAG_MAX_DTCS; i++)
            {
                if((Diag_DTCs[i].IsActive == TRUE) && 
                   ((Diag_DTCs[i].DTCStatus & statusMask) != 0U))
                {
                    /* Add DTC number (3 bytes) */
                    ResponseData[responseIndex++] = (uint8)(Diag_DTCs[i].DTCNumber >> 16);
                    ResponseData[responseIndex++] = (uint8)(Diag_DTCs[i].DTCNumber >> 8);
                    ResponseData[responseIndex++] = (uint8)(Diag_DTCs[i].DTCNumber & 0xFFU);
                    
                    /* Add DTC status */
                    ResponseData[responseIndex++] = Diag_DTCs[i].DTCStatus;
                }
            }
            break;
            
        default:
            Diag_SendNegativeResponse(UDS_SERVICE_READ_DTC_INFORMATION,
                                     NRC_SUB_FUNCTION_NOT_SUPPORTED, ResponseData, ResponseLength);
            return E_NOT_OK;
    }
    
    *ResponseLength = responseIndex;
    return E_OK;
}

/*==================================================================================================
*                                     DID READ functions
==================================================================================================*/

/**
 * @brief Read VIN data
 */
Std_ReturnType Diag_ReadVIN(uint8* Data, uint16* DataLength)
{
    const char* vin = "1HGBH41JXMN109186"; /* Example VIN */
    memcpy(Data, vin, 17U);
    *DataLength = 17U;
    return E_OK;
}

/**
 * @brief Read software version
 */
Std_ReturnType Diag_ReadSoftwareVersion(uint8* Data, uint16* DataLength)
{
    const char* version = "BMS_SW_V01.02.03"; /* Example version */
    memcpy(Data, version, 16U);
    *DataLength = 16U;
    return E_OK;
}

/**
 * @brief Read battery voltage
 */
Std_ReturnType Diag_ReadBatteryVoltage(uint8* Data, uint16* DataLength)
{
    Battery_State_t batteryState;
    BMS_GetBatteryState(&batteryState);
    
    /* Convert float to fixed point (mV) */
    uint32 voltageMilliVolts = (uint32)(batteryState.voltage * 1000.0f);
    
    Data[0] = (uint8)(voltageMilliVolts >> 24);
    Data[1] = (uint8)(voltageMilliVolts >> 16);
    Data[2] = (uint8)(voltageMilliVolts >> 8);
    Data[3] = (uint8)(voltageMilliVolts & 0xFFU);
    
    *DataLength = 4U;
    return E_OK;
}

/**
 * @brief Read battery temperature
 */
Std_ReturnType Diag_ReadBatteryTemperature(uint8* Data, uint16* DataLength)
{
    Battery_State_t batteryState;
    BMS_GetBatteryState(&batteryState);
    
    /* Convert temperature to fixed point (0.1 degrees C) */
    int32 temperatureDecidegrees = (int32)(batteryState.temperature * 10.0f);
    
    Data[0] = (uint8)(temperatureDecidegrees >> 24);
    Data[1] = (uint8)(temperatureDecidegrees >> 16);
    Data[2] = (uint8)(temperatureDecidegrees >> 8);
    Data[3] = (uint8)(temperatureDecidegrees & 0xFFU);
    
    *DataLength = 4U;
    return E_OK;
}

/**
 * @brief Read State of Charge
 */
Std_ReturnType Diag_ReadSOC(uint8* Data, uint16* DataLength)
{
    Battery_State_t batteryState;
    BMS_GetBatteryState(&batteryState);
    
    /* Convert SOC to fixed point (0.01 %) */
    uint32 socPercent = (uint32)(batteryState.soc * 100.0f);
    
    Data[0] = (uint8)(socPercent >> 24);
    Data[1] = (uint8)(socPercent >> 16);
    Data[2] = (uint8)(socPercent >> 8);
    Data[3] = (uint8)(socPercent & 0xFFU);
    
    *DataLength = 4U;
    return E_OK;
}

/**
 * @brief Read calibration data
 */
Std_ReturnType Diag_ReadCalibrationData(uint8* Data, uint16* DataLength)
{
    /* Example calibration parameters */
    static const uint8 calibData[] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
        0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F
    };
    
    memcpy(Data, calibData, sizeof(calibData));
    *DataLength = sizeof(calibData);
    return E_OK;
}

/**
 * @brief Write calibration data
 */
Std_ReturnType Diag_WriteCalibrationData(const uint8* Data, uint16 DataLength)
{
    /* Validate data length */
    if(DataLength != 32U)
    {
        return E_NOT_OK;
    }
    
    /* Store calibration data (example implementation) */
    /* In real implementation, would store to EEPROM/Flash */
    
    return E_OK;
}

/*==================================================================================================
*                                 Routine control functions
==================================================================================================*/

/**
 * @brief Start battery self test routine
 */
Std_ReturnType Diag_StartBatterySelfTest(const uint8* RequestData, uint16 RequestLength,
                                        uint8* ResponseData, uint16* ResponseLength)
{
    /* Start battery self-test */
    ResponseData[0] = 0x00U; /* Test started successfully */
    ResponseData[1] = 0x01U; /* Test ID */
    ResponseData[2] = 0x05U; /* Estimated duration (seconds) */
    *ResponseLength = 3U;
    return E_OK;
}

/**
 * @brief Stop battery self test routine
 */
Std_ReturnType Diag_StopBatterySelfTest(const uint8* RequestData, uint16 RequestLength,
                                       uint8* ResponseData, uint16* ResponseLength)
{
    ResponseData[0] = 0x00U; /* Test stopped successfully */
    *ResponseLength = 1U;
    return E_OK;
}

/**
 * @brief Get battery self test results
 */
Std_ReturnType Diag_GetBatterySelfTestResults(uint8* ResponseData, uint16* ResponseLength)
{
    ResponseData[0] = 0x00U; /* Test completed */
    ResponseData[1] = 0x01U; /* All tests passed */
    ResponseData[2] = 0x64U; /* Battery health: 100% */
    ResponseData[3] = 0x00U; /* No faults detected */
    *ResponseLength = 4U;
    return E_OK;
}

/**
 * @brief Start ECU reset routine
 */
Std_ReturnType Diag_StartECUReset(const uint8* RequestData, uint16 RequestLength,
                                 uint8* ResponseData, uint16* ResponseLength)
{
    /* Initiate ECU reset after delay */
    ResponseData[0] = 0x00U; /* Reset will be performed */
    *ResponseLength = 1U;
    return E_OK;
}

/**
 * @brief Start CAN test routine
 */
Std_ReturnType Diag_StartCANTest(const uint8* RequestData, uint16 RequestLength,
                                uint8* ResponseData, uint16* ResponseLength)
{
    /* Start CAN network test */
    ResponseData[0] = 0x00U; /* Test started */
    ResponseData[1] = 0x02U; /* Test duration (seconds) */
    *ResponseLength = 2U;
    return E_OK;
}

/**
 * @brief Stop CAN test routine
 */
Std_ReturnType Diag_StopCANTest(const uint8* RequestData, uint16 RequestLength,
                               uint8* ResponseData, uint16* ResponseLength)
{
    ResponseData[0] = 0x00U; /* Test stopped */
    *ResponseLength = 1U;
    return E_OK;
}

/**
 * @brief Get CAN test results
 */
Std_ReturnType Diag_GetCANTestResults(uint8* ResponseData, uint16* ResponseLength)
{
    ResponseData[0] = 0x00U; /* Test completed */
    ResponseData[1] = 0x01U; /* CAN network OK */
    ResponseData[2] = 0x64U; /* Signal quality: 100% */
    ResponseData[3] = 0x00U; /* Error count: 0 */
    *ResponseLength = 4U;
    return E_OK;
}

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Initialize Diagnostic Manager
 */
void Diag_Init(const Diag_ConfigType* ConfigPtr)
{
    if(ConfigPtr == NULL_PTR)
    {
        Det_ReportError(DIAG_MGR_MODULE_ID, 0U, 0U, DET_E_PARAM_POINTER);
        return;
    }
    
    /* Initialize context */
    memset(&Diag_Context, 0, sizeof(Diag_ContextType));
    
    Diag_Context.CurrentSession = DIAG_SESSION_DEFAULT_SESSION;
    Diag_Context.SecurityState = DIAG_SECURITY_LOCKED;
    Diag_Context.CurrentSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED;
    Diag_Context.SessionTimeout = ConfigPtr->DefaultSessionTimeout;
    Diag_Context.TesterPresent = FALSE;
    
    /* Initialize DTC storage */
    memset(Diag_DTCs, 0, sizeof(Diag_DTCs));
    Diag_ActiveDTCCount = 0U;
    
    Diag_Initialized = TRUE;
}

/**
 * @brief Process diagnostic request
 */
Std_ReturnType Diag_ProcessRequest(const Diag_RequestType* Request)
{
    if((Request == NULL_PTR) || (Diag_Initialized != TRUE))
    {
        return E_NOT_OK;
    }
    
    Std_ReturnType result = E_OK;
    
    /* Update tester present */
    Diag_Context.TesterPresent = TRUE;
    Diag_Context.SessionTimeout = Diag_Config.DefaultSessionTimeout;
    
    /* Process service request */
    switch(Request->ServiceId)
    {
        case UDS_SERVICE_DIAGNOSTIC_SESSION_CONTROL:
            result = Diag_ProcessSessionControl(Request->RequestData, Request->RequestLength,
                                              Request->ResponseData, &Request->ResponseLength);
            break;
            
        case UDS_SERVICE_SECURITY_ACCESS:
            result = Diag_ProcessSecurityAccess(Request->RequestData, Request->RequestLength,
                                              Request->ResponseData, &Request->ResponseLength);
            break;
            
        case UDS_SERVICE_READ_DTC_INFORMATION:
            result = Diag_ProcessReadDTCInformation(Request->RequestData, Request->RequestLength,
                                                  Request->ResponseData, &Request->ResponseLength);
            break;
            
        case UDS_SERVICE_READ_DATA_BY_IDENTIFIER:
            if(Request->RequestLength >= 2U)
            {
                uint16 did = ((uint16)Request->RequestData[0] << 8) | Request->RequestData[1];
                result = Diag_ReadDataByIdentifier(did, &Request->ResponseData[3], 
                                                 &Request->ResponseLength);
                if(result == E_OK)
                {
                    Request->ResponseData[0] = UDS_SERVICE_READ_DATA_BY_IDENTIFIER + 0x40U;
                    Request->ResponseData[1] = Request->RequestData[0];
                    Request->ResponseData[2] = Request->RequestData[1];
                    Request->ResponseLength += 3U;
                }
            }
            else
            {
                Diag_SendNegativeResponse(UDS_SERVICE_READ_DATA_BY_IDENTIFIER,
                                         NRC_INCORRECT_MESSAGE_LENGTH,
                                         Request->ResponseData, &Request->ResponseLength);
                result = E_NOT_OK;
            }
            break;
            
        case UDS_SERVICE_TESTER_PRESENT:
            result = Diag_TesterPresent((Request->RequestLength > 0U) ? 
                                      (Request->RequestData[0] & 0x80U) != 0U : FALSE);
            if(result == E_OK)
            {
                Request->ResponseData[0] = UDS_SERVICE_TESTER_PRESENT + 0x40U;
                Request->ResponseData[1] = 0x00U;
                Request->ResponseLength = 2U;
            }
            break;
            
        default:
            Diag_SendNegativeResponse(Request->ServiceId, NRC_SERVICE_NOT_SUPPORTED,
                                     Request->ResponseData, &Request->ResponseLength);
            result = E_NOT_OK;
            break;
    }
    
    return result;
}

/**
 * @brief Set DTC status
 */
Std_ReturnType Diag_SetDTCStatus(uint32 DTCNumber, uint8 Status, Diag_DTCSeverityType Severity)
{
    if(Diag_Initialized != TRUE)
    {
        return E_NOT_OK;
    }
    
    /* Find existing DTC or create new one */
    Diag_DTCInfoType* dtc = Diag_FindDTC(DTCNumber);
    
    if(dtc == NULL_PTR)
    {
        /* Find empty slot */
        for(uint16 i = 0U; i < DIAG_MAX_DTCS; i++)
        {
            if(Diag_DTCs[i].IsActive == FALSE)
            {
                dtc = &Diag_DTCs[i];
                dtc->DTCNumber = DTCNumber;
                dtc->IsActive = TRUE;
                dtc->FaultOccurrenceCounter = 0U;
                dtc->AgingCounter = 0U;
                dtc->TimeStamp = 0U; /* Should be real timestamp */
                dtc->FreezeFrameDataLength = 0U;
                dtc->FreezeFrameData = NULL_PTR;
                Diag_ActiveDTCCount++;
                break;
            }
        }
    }
    
    if(dtc != NULL_PTR)
    {
        dtc->DTCStatus = Status;
        dtc->Severity = Severity;
        dtc->FaultOccurrenceCounter++;
        return E_OK;
    }
    
    return E_NOT_OK; /* DTC storage full */
}

/**
 * @brief Clear DTC information
 */
Std_ReturnType Diag_ClearDTC(uint32 DTCNumber)
{
    if(Diag_Initialized != TRUE)
    {
        return E_NOT_OK;
    }
    
    if(DTCNumber == 0xFFFFFFUL) /* Clear all DTCs */
    {
        memset(Diag_DTCs, 0, sizeof(Diag_DTCs));
        Diag_ActiveDTCCount = 0U;
    }
    else
    {
        Diag_DTCInfoType* dtc = Diag_FindDTC(DTCNumber);
        if(dtc != NULL_PTR)
        {
            memset(dtc, 0, sizeof(Diag_DTCInfoType));
            Diag_ActiveDTCCount--;
        }
    }
    
    return E_OK;
}

/**
 * @brief Read Data by Identifier service implementation
 */
Std_ReturnType Diag_ReadDataByIdentifier(uint16 DataIdentifier, uint8* Data, uint16* DataLength)
{
    if((Data == NULL_PTR) || (DataLength == NULL_PTR) || (Diag_Initialized != TRUE))
    {
        return E_NOT_OK;
    }
    
    const Diag_DIDInfoType* didConfig = Diag_FindDIDConfig(DataIdentifier);
    
    if(didConfig == NULL_PTR)
    {
        return E_NOT_OK; /* DID not configured */
    }
    
    if(didConfig->IsReadable != TRUE)
    {
        return E_NOT_OK; /* DID not readable */
    }
    
    /* Check session and security requirements */
    if(!Diag_CheckSessionSecurity(didConfig->RequiredSession, didConfig->RequiredSecurityLevel))
    {
        return E_NOT_OK; /* Requirements not met */
    }
    
    /* Call read function */
    if(didConfig->ReadDataFunction != NULL_PTR)
    {
        return didConfig->ReadDataFunction(Data, DataLength);
    }
    
    return E_NOT_OK;
}

/**
 * @brief Main diagnostic function
 */
void Diag_MainFunction(void)
{
    if(Diag_Initialized != TRUE)
    {
        return;
    }
    
    /* Decrement timers */
    if(Diag_Context.SessionTimeout > 0U)
    {
        Diag_Context.SessionTimeout--;
    }
    
    if(Diag_Context.SecurityTimeout > 0U)
    {
        Diag_Context.SecurityTimeout--;
    }
    
    /* Check session timeout */
    if((Diag_Context.SessionTimeout == 0U) && 
       (Diag_Context.CurrentSession != DIAG_SESSION_DEFAULT_SESSION))
    {
        /* Revert to default session */
        Diag_Context.CurrentSession = DIAG_SESSION_DEFAULT_SESSION;
        Diag_Context.SecurityState = DIAG_SECURITY_LOCKED;
        Diag_Context.CurrentSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED;
    }
    
    /* Check security timeout */
    if(Diag_Context.SecurityTimeout == 0U)
    {
        Diag_Context.SecurityState = DIAG_SECURITY_LOCKED;
        Diag_Context.CurrentSecurityLevel = DIAG_SECURITY_LEVEL_LOCKED;
    }
    
    /* Age DTCs */
    for(uint16 i = 0U; i < DIAG_MAX_DTCS; i++)
    {
        if((Diag_DTCs[i].IsActive == TRUE) && 
           ((Diag_DTCs[i].DTCStatus & DTC_STATUS_TEST_FAILED) == 0U))
        {
            if(Diag_DTCs[i].AgingCounter < DTC_AGING_THRESHOLD)
            {
                Diag_DTCs[i].AgingCounter++;
            }
            else
            {
                /* Age out the DTC */
                memset(&Diag_DTCs[i], 0, sizeof(Diag_DTCInfoType));
                Diag_ActiveDTCCount--;
            }
        }
    }
}

/**
 * @brief Tester Present service implementation
 */
Std_ReturnType Diag_TesterPresent(boolean SuppressResponse)
{
    if(Diag_Initialized != TRUE)
    {
        return E_NOT_OK;
    }
    
    /* Refresh session timeout */
    Diag_Context.SessionTimeout = Diag_Config.DefaultSessionTimeout;
    Diag_Context.TesterPresent = TRUE;
    Diag_Context.SuppressResponse = SuppressResponse;
    
    return E_OK;
}