/**
 * @file communication_manager.h
 * @brief Multi-Protocol Communication Manager Header
 * @version 1.0
 * @date 2025
 */

#ifndef COMMUNICATION_MANAGER_H
#define COMMUNICATION_MANAGER_H

#include "vector_bootloader.h"

/* Communication Protocols */
typedef enum {
    COMM_PROTOCOL_NONE = 0,
    COMM_PROTOCOL_CAN,
    COMM_PROTOCOL_ETHERNET,
    COMM_PROTOCOL_MAX
} comm_protocol_t;

/* Communication States */
typedef enum {
    COMM_STATE_IDLE = 0,
    COMM_STATE_UPDATE_REQUESTED,
    COMM_STATE_DOWNLOAD_SESSION,
    COMM_STATE_TRANSFER_DATA,
    COMM_STATE_TRANSFER_EXIT,
    COMM_STATE_ERROR
} comm_state_t;

/* UDS Message Structure */
typedef struct {
    uint8_t service_id;
    uint8_t data[4095]; /* Maximum UDS data length */
    uint16_t data_length;
    uint32_t timestamp;
} uds_message_t;

/* Communication Statistics */
typedef struct {
    uint32_t messages_sent;
    uint32_t messages_received;
    uint32_t blocks_transferred;
    uint32_t transfer_errors;
    uint32_t checksum_errors;
    uint32_t timeout_errors;
    uint32_t bytes_transferred;
    uint32_t session_start_time;
} comm_stats_t;

/* UDS Negative Response Codes */
#define NRC_SERVICE_NOT_SUPPORTED           (0x11)
#define NRC_SUBFUNCTION_NOT_SUPPORTED       (0x12)
#define NRC_INCORRECT_MESSAGE_LENGTH        (0x13)
#define NRC_CONDITIONS_NOT_CORRECT          (0x22)
#define NRC_REQUEST_OUT_OF_RANGE            (0x31)
#define NRC_SECURITY_ACCESS_DENIED          (0x33)
#define NRC_UPLOAD_DOWNLOAD_NOT_ACCEPTED    (0x70)
#define NRC_TRANSFER_DATA_SUSPENDED         (0x71)
#define NRC_GENERAL_PROGRAMMING_FAILURE     (0x72)

/* Function Prototypes */
bootloader_result_t CommMgr_Initialize(void);
void CommMgr_Deinitialize(void);

/* Session Management */
bool CommMgr_CheckUpdateRequest(void);
bootloader_result_t CommMgr_StartDownloadSession(firmware_info_t* firmware_info);
void CommMgr_ResetSession(void);

/* Data Transfer */
bootloader_result_t CommMgr_ReceiveFirmwareBlock(firmware_block_t* block);
bootloader_result_t CommMgr_SendAcknowledgment(uint32_t block_index);
bootloader_result_t CommMgr_SendErrorResponse(uint8_t service_id, uint8_t nrc);

/* Status and Control */
comm_state_t CommMgr_GetState(void);
comm_protocol_t CommMgr_GetActiveProtocol(void);
void CommMgr_ProcessTimeouts(void);
void CommMgr_GetStatistics(comm_stats_t* stats);

/* HAL Functions */
uint32_t HAL_GetTick(void);

#endif /* COMMUNICATION_MANAGER_H */