/**
 * @file Dcm.c
 * @brief DCM Implementation - UDS Diagnostic Services
 */

#include "Dcm.h"
#include <string.h>

static Dcm_StateType Dcm_State = DCM_IDLE;
static Dcm_SessionInfo Dcm_Session;
static uint32 Dcm_CurrentSeed = 0;

/* Sample ECU data */
static const char DCM_VIN[] = "1HGBH41JXMN109186";
static const char DCM_SW_NUMBER[] = "SW-PWRTRAIN-V1.2.3";
static const char DCM_HW_NUMBER[] = "HW-ECU-REV2.0";

void Dcm_Init(const void* ConfigPtr) {
    Dcm_State = DCM_IDLE;
    Dcm_Session.CurrentSession = DCM_SESSION_DEFAULT;
    Dcm_Session.SecurityLevel = DCM_SEC_LEVEL_LOCKED;
    Dcm_Session.TesterPresentActive = FALSE;
    Dcm_Session.SessionTimeout = 0;
    Dcm_Session.SecurityTimeout = 0;
    Dcm_CurrentSeed = 0;
}

void Dcm_MainFunction(void) {
    /* Handle timeouts */
    if (Dcm_Session.SessionTimeout > 0) {
        Dcm_Session.SessionTimeout--;
        if (Dcm_Session.SessionTimeout == 0 && 
            Dcm_Session.CurrentSession != DCM_SESSION_DEFAULT) {
            /* Session timeout - return to default */
            Dcm_Session.CurrentSession = DCM_SESSION_DEFAULT;
            Dcm_Session.SecurityLevel = DCM_SEC_LEVEL_LOCKED;
        }
    }
    
    if (Dcm_Session.SecurityTimeout > 0) {
        Dcm_Session.SecurityTimeout--;
        if (Dcm_Session.SecurityTimeout == 0) {
            /* Security timeout - lock */
            Dcm_Session.SecurityLevel = DCM_SEC_LEVEL_LOCKED;
            Dcm_CurrentSeed = 0;
        }
    }
}

Std_ReturnType Dcm_ProcessRequest(const uint8* RequestData, uint16 RequestLength,
                                   uint8* ResponseData, uint16* ResponseLength) {
    Dcm_MsgContext context;
    Std_ReturnType result;
    
    if (RequestData == NULL || ResponseData == NULL || RequestLength == 0) {
        return E_NOT_OK;
    }
    
    /* Parse request */
    context.ServiceId = RequestData[0];
    context.SubFunction = (RequestLength > 1) ? RequestData[1] : 0;
    context.RequestData = RequestData;
    context.RequestLength = RequestLength;
    context.ResponseData = ResponseData;
    context.ResponseLength = 0;
    context.NegativeResponseCode = DCM_NRC_POSITIVE_RESPONSE;
    
    Dcm_State = DCM_PROCESSING_REQUEST;
    
    /* Route to service handler */
    switch (context.ServiceId) {
        case DCM_SID_DIAGNOSTIC_SESSION_CONTROL:
            result = Dcm_DiagnosticSessionControl(&context);
            break;
            
        case DCM_SID_ECU_RESET:
            result = Dcm_EcuReset(&context);
            break;
            
        case DCM_SID_SECURITY_ACCESS:
            result = Dcm_SecurityAccess(&context);
            break;
            
        case DCM_SID_TESTER_PRESENT:
            result = Dcm_TesterPresent(&context);
            break;
            
        case DCM_SID_READ_DATA_BY_ID:
            result = Dcm_ReadDataById(&context);
            break;
            
        case DCM_SID_WRITE_DATA_BY_ID:
            result = Dcm_WriteDataById(&context);
            break;
            
        case DCM_SID_CLEAR_DTC:
            result = Dcm_ClearDTC(&context);
            break;
            
        case DCM_SID_ROUTINE_CONTROL:
            result = Dcm_RoutineControl(&context);
            break;
            
        default:
            Dcm_SendNegativeResponse(&context, DCM_NRC_SERVICE_NOT_SUPPORTED);
            result = E_NOT_OK;
            break;
    }
    
    *ResponseLength = context.ResponseLength;
    Dcm_State = DCM_IDLE;
    
    return result;
}

Std_ReturnType Dcm_DiagnosticSessionControl(Dcm_MsgContext* Context) {
    uint8 sessionType = Context->SubFunction & 0x7F;
    
    if (Context->RequestLength != 2) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_INCORRECT_MESSAGE_LENGTH);
        return E_NOT_OK;
    }
    
    switch (sessionType) {
        case DCM_SESSION_DEFAULT:
        case DCM_SESSION_PROGRAMMING:
        case DCM_SESSION_EXTENDED:
            Dcm_Session.CurrentSession = sessionType;
            Dcm_Session.SessionTimeout = 5000; /* 5 seconds */
            
            /* Positive response */
            Context->ResponseData[0] = Context->ServiceId + 0x40;
            Context->ResponseData[1] = sessionType;
            Context->ResponseData[2] = (uint8)(DCM_P2_SERVER_MAX >> 8);
            Context->ResponseData[3] = (uint8)(DCM_P2_SERVER_MAX & 0xFF);
            Context->ResponseData[4] = (uint8)(DCM_P2_STAR_SERVER_MAX >> 8);
            Context->ResponseData[5] = (uint8)(DCM_P2_STAR_SERVER_MAX & 0xFF);
            Context->ResponseLength = 6;
            return E_OK;
            
        default:
            Dcm_SendNegativeResponse(Context, DCM_NRC_SUBFUNCTION_NOT_SUPPORTED);
            return E_NOT_OK;
    }
}

Std_ReturnType Dcm_EcuReset(Dcm_MsgContext* Context) {
    uint8 resetType = Context->SubFunction & 0x7F;
    
    if (Context->RequestLength != 2) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_INCORRECT_MESSAGE_LENGTH);
        return E_NOT_OK;
    }
    
    /* Check if programming session active */
    if (Dcm_Session.CurrentSession != DCM_SESSION_PROGRAMMING &&
        Dcm_Session.CurrentSession != DCM_SESSION_EXTENDED) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_CONDITIONS_NOT_CORRECT);
        return E_NOT_OK;
    }
    
    /* Positive response */
    Context->ResponseData[0] = Context->ServiceId + 0x40;
    Context->ResponseData[1] = resetType;
    Context->ResponseData[2] = 10; /* Power down time in seconds */
    Context->ResponseLength = 3;
    
    /* In real implementation: trigger ECU reset after response sent */
    
    return E_OK;
}

Std_ReturnType Dcm_SecurityAccess(Dcm_MsgContext* Context) {
    uint8 subFunction = Context->SubFunction & 0x7F;
    uint32 receivedKey;
    
    if (subFunction & 0x01) {
        /* Request Seed */
        if (Context->RequestLength != 2) {
            Dcm_SendNegativeResponse(Context, DCM_NRC_INCORRECT_MESSAGE_LENGTH);
            return E_NOT_OK;
        }
        
        /* Generate seed */
        Dcm_CurrentSeed = Dcm_GenerateSeedForKey((subFunction >> 1) + 1);
        Dcm_Session.SecurityTimeout = 10000; /* 10 seconds to provide key */
        
        Context->ResponseData[0] = Context->ServiceId + 0x40;
        Context->ResponseData[1] = subFunction;
        Context->ResponseData[2] = (uint8)(Dcm_CurrentSeed >> 24);
        Context->ResponseData[3] = (uint8)(Dcm_CurrentSeed >> 16);
        Context->ResponseData[4] = (uint8)(Dcm_CurrentSeed >> 8);
        Context->ResponseData[5] = (uint8)(Dcm_CurrentSeed & 0xFF);
        Context->ResponseLength = 6;
        
    } else {
        /* Send Key */
        if (Context->RequestLength != 6) {
            Dcm_SendNegativeResponse(Context, DCM_NRC_INCORRECT_MESSAGE_LENGTH);
            return E_NOT_OK;
        }
        
        receivedKey = ((uint32)Context->RequestData[2] << 24) |
                      ((uint32)Context->RequestData[3] << 16) |
                      ((uint32)Context->RequestData[4] << 8) |
                      Context->RequestData[5];
        
        if (Dcm_VerifySecurityKey(Dcm_CurrentSeed, receivedKey)) {
            /* Unlock security */
            Dcm_Session.SecurityLevel = (subFunction >> 1) + 1;
            Dcm_Session.SecurityTimeout = 0;
            
            Context->ResponseData[0] = Context->ServiceId + 0x40;
            Context->ResponseData[1] = subFunction;
            Context->ResponseLength = 2;
        } else {
            Dcm_SendNegativeResponse(Context, DCM_NRC_INVALID_KEY);
            return E_NOT_OK;
        }
    }
    
    return E_OK;
}

Std_ReturnType Dcm_TesterPresent(Dcm_MsgContext* Context) {
    if (Context->RequestLength != 2 || Context->SubFunction != 0x00) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_INCORRECT_MESSAGE_LENGTH);
        return E_NOT_OK;
    }
    
    /* Refresh session timeout */
    Dcm_Session.SessionTimeout = 5000;
    Dcm_Session.TesterPresentActive = TRUE;
    
    Context->ResponseData[0] = Context->ServiceId + 0x40;
    Context->ResponseData[1] = Context->SubFunction;
    Context->ResponseLength = 2;
    
    return E_OK;
}

Std_ReturnType Dcm_ReadDataById(Dcm_MsgContext* Context) {
    uint16 did;
    uint8* responsePtr = &Context->ResponseData[3];
    
    if (Context->RequestLength < 3) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_INCORRECT_MESSAGE_LENGTH);
        return E_NOT_OK;
    }
    
    did = ((uint16)Context->RequestData[1] << 8) | Context->RequestData[2];
    
    Context->ResponseData[0] = Context->ServiceId + 0x40;
    Context->ResponseData[1] = (uint8)(did >> 8);
    Context->ResponseData[2] = (uint8)(did & 0xFF);
    Context->ResponseLength = 3;
    
    switch (did) {
        case DCM_DID_VIN:
            memcpy(responsePtr, DCM_VIN, sizeof(DCM_VIN));
            Context->ResponseLength += sizeof(DCM_VIN);
            break;
            
        case DCM_DID_ECU_SOFTWARE_NUMBER:
            memcpy(responsePtr, DCM_SW_NUMBER, sizeof(DCM_SW_NUMBER));
            Context->ResponseLength += sizeof(DCM_SW_NUMBER);
            break;
            
        case DCM_DID_ECU_HARDWARE_NUMBER:
            memcpy(responsePtr, DCM_HW_NUMBER, sizeof(DCM_HW_NUMBER));
            Context->ResponseLength += sizeof(DCM_HW_NUMBER);
            break;
            
        case DCM_DID_BATTERY_VOLTAGE:
            /* Example: 400V * 10 = 4000 */
            responsePtr[0] = 0x0F;
            responsePtr[1] = 0xA0;
            Context->ResponseLength += 2;
            break;
            
        case DCM_DID_MOTOR_SPEED:
            /* Example: 5000 RPM */
            responsePtr[0] = 0x13;
            responsePtr[1] = 0x88;
            Context->ResponseLength += 2;
            break;
            
        default:
            Dcm_SendNegativeResponse(Context, DCM_NRC_REQUEST_OUT_OF_RANGE);
            return E_NOT_OK;
    }
    
    return E_OK;
}

Std_ReturnType Dcm_WriteDataById(Dcm_MsgContext* Context) {
    uint16 did;
    
    if (!Dcm_IsSecurityUnlocked()) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_SECURITY_ACCESS_DENIED);
        return E_NOT_OK;
    }
    
    if (Context->RequestLength < 4) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_INCORRECT_MESSAGE_LENGTH);
        return E_NOT_OK;
    }
    
    did = ((uint16)Context->RequestData[1] << 8) | Context->RequestData[2];
    
    /* In real implementation: write data to NvM or application */
    
    Context->ResponseData[0] = Context->ServiceId + 0x40;
    Context->ResponseData[1] = (uint8)(did >> 8);
    Context->ResponseData[2] = (uint8)(did & 0xFF);
    Context->ResponseLength = 3;
    
    return E_OK;
}

Std_ReturnType Dcm_ClearDTC(Dcm_MsgContext* Context) {
    if (Context->RequestLength != 4) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_INCORRECT_MESSAGE_LENGTH);
        return E_NOT_OK;
    }
    
    /* In real implementation: clear DTCs via Dem module */
    
    Context->ResponseData[0] = Context->ServiceId + 0x40;
    Context->ResponseLength = 1;
    
    return E_OK;
}

Std_ReturnType Dcm_RoutineControl(Dcm_MsgContext* Context) {
    uint16 routineId;
    uint8 subFunction;
    
    if (!Dcm_IsSecurityUnlocked()) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_SECURITY_ACCESS_DENIED);
        return E_NOT_OK;
    }
    
    if (Context->RequestLength < 4) {
        Dcm_SendNegativeResponse(Context, DCM_NRC_INCORRECT_MESSAGE_LENGTH);
        return E_NOT_OK;
    }
    
    subFunction = Context->SubFunction;
    routineId = ((uint16)Context->RequestData[2] << 8) | Context->RequestData[3];
    
    /* In real implementation: execute routine */
    
    Context->ResponseData[0] = Context->ServiceId + 0x40;
    Context->ResponseData[1] = subFunction;
    Context->ResponseData[2] = (uint8)(routineId >> 8);
    Context->ResponseData[3] = (uint8)(routineId & 0xFF);
    Context->ResponseLength = 4;
    
    return E_OK;
}

void Dcm_SendNegativeResponse(Dcm_MsgContext* Context, uint8 NRC) {
    Context->ResponseData[0] = 0x7F;
    Context->ResponseData[1] = Context->ServiceId;
    Context->ResponseData[2] = NRC;
    Context->ResponseLength = 3;
    Context->NegativeResponseCode = NRC;
}

boolean Dcm_IsSecurityUnlocked(void) {
    return (Dcm_Session.SecurityLevel != DCM_SEC_LEVEL_LOCKED);
}

boolean Dcm_IsSessionActive(uint8 SessionType) {
    return (Dcm_Session.CurrentSession == SessionType);
}

uint32 Dcm_GenerateSeedForKey(uint8 SecurityLevel) {
    /* In production: Use cryptographic random generator */
    static uint32 seed = 0x12345678;
    seed = (seed * 1103515245 + 12345) & 0x7FFFFFFF;
    return seed;
}

boolean Dcm_VerifySecurityKey(uint32 Seed, uint32 Key) {
    /* Simplified algorithm: Key = Seed XOR 0xDEADBEEF */
    uint32 expectedKey = Seed ^ 0xDEADBEEF;
    return (Key == expectedKey);
}
