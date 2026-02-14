/**
 * @file Dcm.h
 * @brief AUTOSAR Diagnostic Communication Manager
 * @details UDS (Unified Diagnostic Services) ISO 14229 implementation
 *          Critical for automotive ECU diagnostics
 */

#ifndef DCM_H
#define DCM_H

#include "../../ComStack_Types.h"
#include "../../Std_Types.h"

/* UDS Service IDs */
#define DCM_SID_DIAGNOSTIC_SESSION_CONTROL      (0x10U)
#define DCM_SID_ECU_RESET                       (0x11U)
#define DCM_SID_SECURITY_ACCESS                 (0x27U)
#define DCM_SID_COMMUNICATION_CONTROL           (0x28U)
#define DCM_SID_TESTER_PRESENT                  (0x3EU)
#define DCM_SID_READ_DATA_BY_ID                 (0x22U)
#define DCM_SID_WRITE_DATA_BY_ID                (0x2EU)
#define DCM_SID_READ_DTC_INFO                   (0x19U)
#define DCM_SID_CLEAR_DTC                       (0x14U)
#define DCM_SID_ROUTINE_CONTROL                 (0x31U)

/* Negative Response Code */
#define DCM_NRC_POSITIVE_RESPONSE               (0x00U)
#define DCM_NRC_SERVICE_NOT_SUPPORTED           (0x11U)
#define DCM_NRC_SUBFUNCTION_NOT_SUPPORTED       (0x12U)
#define DCM_NRC_INCORRECT_MESSAGE_LENGTH        (0x13U)
#define DCM_NRC_RESPONSE_TOO_LONG               (0x14U)
#define DCM_NRC_SECURITY_ACCESS_DENIED          (0x33U)
#define DCM_NRC_INVALID_KEY                     (0x35U)
#define DCM_NRC_REQUEST_OUT_OF_RANGE            (0x31U)
#define DCM_NRC_CONDITIONS_NOT_CORRECT          (0x22U)

/* Diagnostic Session Types */
#define DCM_SESSION_DEFAULT                     (0x01U)
#define DCM_SESSION_PROGRAMMING                 (0x02U)
#define DCM_SESSION_EXTENDED                    (0x03U)

/* ECU Reset Types */
#define DCM_RESET_HARD                          (0x01U)
#define DCM_RESET_KEY_OFF_ON                    (0x02U)
#define DCM_RESET_SOFT                          (0x03U)

/* Security Access Levels */
#define DCM_SEC_LEVEL_LOCKED                    (0x00U)
#define DCM_SEC_LEVEL_1                         (0x01U)
#define DCM_SEC_LEVEL_2                         (0x02U)

/* Data Identifiers (DID) - Powertrain Specific */
#define DCM_DID_VIN                             (0xF190U)
#define DCM_DID_ECU_SOFTWARE_NUMBER             (0xF194U)
#define DCM_DID_ECU_HARDWARE_NUMBER             (0xF191U)
#define DCM_DID_BATTERY_VOLTAGE                 (0x0100U)
#define DCM_DID_BATTERY_CURRENT                 (0x0101U)
#define DCM_DID_BATTERY_SOC                     (0x0102U)
#define DCM_DID_BATTERY_TEMP                    (0x0103U)
#define DCM_DID_MOTOR_SPEED                     (0x0200U)
#define DCM_DID_MOTOR_TORQUE                    (0x0201U)
#define DCM_DID_MOTOR_TEMP                      (0x0202U)
#define DCM_DID_INVERTER_TEMP                   (0x0203U)
#define DCM_DID_TOTAL_DISTANCE                  (0x0300U)
#define DCM_DID_ENERGY_CONSUMPTION              (0x0301U)

/* Routine IDs */
#define DCM_RID_ERASE_MEMORY                    (0xFF00U)
#define DCM_RID_CHECK_PROGRAMMING_DEPENDENCIES  (0xFF01U)

/* Configuration */
#define DCM_MAX_REQUEST_LENGTH                  (4095U)
#define DCM_MAX_RESPONSE_LENGTH                 (4095U)
#define DCM_P2_SERVER_MAX                       (50U)   /* ms */
#define DCM_P2_STAR_SERVER_MAX                  (5000U) /* ms */

typedef enum {
    DCM_IDLE = 0,
    DCM_PROCESSING_REQUEST,
    DCM_WAITING_FOR_RESPONSE,
    DCM_SENDING_RESPONSE
} Dcm_StateType;

typedef struct {
    uint8 CurrentSession;
    uint8 SecurityLevel;
    boolean TesterPresentActive;
    uint32 SessionTimeout;
    uint32 SecurityTimeout;
} Dcm_SessionInfo;

typedef struct {
    uint8 ServiceId;
    uint8 SubFunction;
    uint16 DataId;
    const uint8* RequestData;
    uint16 RequestLength;
    uint8* ResponseData;
    uint16 ResponseLength;
    uint8 NegativeResponseCode;
} Dcm_MsgContext;

/* Public Functions */
void Dcm_Init(const void* ConfigPtr);
void Dcm_MainFunction(void);
Std_ReturnType Dcm_ProcessRequest(const uint8* RequestData, uint16 RequestLength,
                                   uint8* ResponseData, uint16* ResponseLength);

/* Service Handlers */
Std_ReturnType Dcm_DiagnosticSessionControl(Dcm_MsgContext* Context);
Std_ReturnType Dcm_EcuReset(Dcm_MsgContext* Context);
Std_ReturnType Dcm_SecurityAccess(Dcm_MsgContext* Context);
Std_ReturnType Dcm_TesterPresent(Dcm_MsgContext* Context);
Std_ReturnType Dcm_ReadDataById(Dcm_MsgContext* Context);
Std_ReturnType Dcm_WriteDataById(Dcm_MsgContext* Context);
Std_ReturnType Dcm_ClearDTC(Dcm_MsgContext* Context);
Std_ReturnType Dcm_RoutineControl(Dcm_MsgContext* Context);

/* Utility Functions */
boolean Dcm_IsSecurityUnlocked(void);
boolean Dcm_IsSessionActive(uint8 SessionType);
void Dcm_SendNegativeResponse(Dcm_MsgContext* Context, uint8 NRC);
uint32 Dcm_GenerateSeedForKey(uint8 SecurityLevel);
boolean Dcm_VerifySecurityKey(uint32 Seed, uint32 Key);

#endif /* DCM_H */
