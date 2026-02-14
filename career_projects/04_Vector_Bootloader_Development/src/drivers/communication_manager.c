/**
 * @file communication_manager.c
 * @brief Multi-Protocol Communication Manager for Vector Bootloader
 * @version 1.0
 * @date 2025
 * 
 * Supports CAN and Ethernet communication protocols for firmware updates
 * Implements UDS (Unified Diagnostic Services) over CAN and DoIP over Ethernet
 */

#include "communication_manager.h"
#include "can_driver.h"
#include "ethernet_driver.h"

/* Static variables */
static comm_protocol_t active_protocol = COMM_PROTOCOL_NONE;
static comm_state_t comm_state = COMM_STATE_IDLE;
static firmware_info_t current_firmware_info = {0};
static uint32_t session_timeout = 0;

/* UDS Service IDs */
#define UDS_DIAGNOSTIC_SESSION_CONTROL  (0x10)
#define UDS_ROUTINE_CONTROL             (0x31)
#define UDS_REQUEST_DOWNLOAD            (0x34)
#define UDS_TRANSFER_DATA               (0x36)
#define UDS_REQUEST_TRANSFER_EXIT       (0x37)

/* Communication timeouts */
#define COMM_TIMEOUT_MS                 (5000)
#define BLOCK_TRANSFER_TIMEOUT_MS       (1000)

/**
 * @brief Initialize Communication Manager
 * @return BL_OK on success, error code on failure
 */
bootloader_result_t CommMgr_Initialize(void)
{
    bootloader_result_t result;
    
    /* Initialize CAN driver */
    #if ENABLE_CAN_COMMUNICATION
    result = CAN_Initialize();
    if (result != BL_OK)
    {
        BL_DEBUG_PRINT("CAN initialization failed");
        return result;
    }
    #endif
    
    /* Initialize Ethernet driver */
    #if ENABLE_ETHERNET_COMMUNICATION
    result = Ethernet_Initialize();
    if (result != BL_OK)
    {
        BL_DEBUG_PRINT("Ethernet initialization failed");
        /* Continue - CAN might still work */
    }
    #endif
    
    comm_state = COMM_STATE_IDLE;
    active_protocol = COMM_PROTOCOL_NONE;
    
    BL_DEBUG_PRINT("Communication Manager initialized");
    
    return BL_OK;
}

/**
 * @brief Check for firmware update request on any protocol
 * @return true if update request detected, false otherwise
 */
bool CommMgr_CheckUpdateRequest(void)
{
    bool update_request = false;
    
    #if ENABLE_CAN_COMMUNICATION
    /* Check for CAN update request */
    if (CAN_CheckForUpdateRequest())
    {
        active_protocol = COMM_PROTOCOL_CAN;
        update_request = true;
        BL_DEBUG_PRINT("Update request detected on CAN");
    }
    #endif
    
    #if ENABLE_ETHERNET_COMMUNICATION
    /* Check for Ethernet update request */
    if (!update_request && Ethernet_CheckForUpdateRequest())
    {
        active_protocol = COMM_PROTOCOL_ETHERNET;
        update_request = true;
        BL_DEBUG_PRINT("Update request detected on Ethernet");
    }
    #endif
    
    if (update_request)
    {
        comm_state = COMM_STATE_UPDATE_REQUESTED;
        session_timeout = HAL_GetTick() + COMM_TIMEOUT_MS;
    }
    
    return update_request;
}

/**
 * @brief Start firmware download session
 * @param firmware_info Pointer to store firmware information
 * @return BL_OK on success, error code on failure
 */
bootloader_result_t CommMgr_StartDownloadSession(firmware_info_t* firmware_info)
{
    bootloader_result_t result = BL_ERROR_GENERIC;
    uds_message_t uds_msg;
    
    if (firmware_info == NULL || active_protocol == COMM_PROTOCOL_NONE)
    {
        return BL_ERROR_INVALID_PARAMS;
    }
    
    /* Send positive response to diagnostic session control */
    uds_msg.service_id = UDS_DIAGNOSTIC_SESSION_CONTROL + 0x40; /* Positive response */
    uds_msg.data[0] = 0x02; /* Programming session */
    uds_msg.data_length = 1;
    
    switch (active_protocol)
    {
        case COMM_PROTOCOL_CAN:
            result = CAN_SendUDSMessage(&uds_msg);
            if (result == BL_OK)
            {
                result = CAN_ReceiveFirmwareInfo(firmware_info);
            }
            break;
            
        case COMM_PROTOCOL_ETHERNET:
            result = Ethernet_SendUDSMessage(&uds_msg);
            if (result == BL_OK)
            {
                result = Ethernet_ReceiveFirmwareInfo(firmware_info);
            }
            break;
            
        default:
            return BL_ERROR_INVALID_PARAMS;
    }
    
    if (result == BL_OK)
    {
        memcpy(&current_firmware_info, firmware_info, sizeof(firmware_info_t));
        comm_state = COMM_STATE_DOWNLOAD_SESSION;
        
        BL_DEBUG_PRINT("Download session started - Size: %d bytes, Version: %s", 
                       firmware_info->total_size, 
                       firmware_info->version_string);
    }
    
    return result;
}

/**
 * @brief Receive firmware block
 * @param block Pointer to store received firmware block
 * @return BL_OK on success, error code on failure
 */
bootloader_result_t CommMgr_ReceiveFirmwareBlock(firmware_block_t* block)
{
    bootloader_result_t result = BL_ERROR_GENERIC;
    uint32_t start_time;
    
    if (block == NULL || comm_state != COMM_STATE_DOWNLOAD_SESSION)
    {
        return BL_ERROR_INVALID_PARAMS;
    }
    
    start_time = HAL_GetTick();
    
    switch (active_protocol)
    {
        case COMM_PROTOCOL_CAN:
            result = CAN_ReceiveFirmwareBlock(block, BLOCK_TRANSFER_TIMEOUT_MS);
            break;
            
        case COMM_PROTOCOL_ETHERNET:
            result = Ethernet_ReceiveFirmwareBlock(block, BLOCK_TRANSFER_TIMEOUT_MS);
            break;
            
        default:
            return BL_ERROR_INVALID_PARAMS;
    }
    
    if (result == BL_OK)
    {
        BL_DEBUG_PRINT("Received block %d (size: %d bytes)", 
                       block->block_index, 
                       block->size);
    }
    else if (HAL_GetTick() - start_time > BLOCK_TRANSFER_TIMEOUT_MS)
    {
        BL_DEBUG_PRINT("Block transfer timeout");
        return BL_ERROR_TIMEOUT;
    }
    
    return result;
}

/**
 * @brief Send acknowledgment for received block
 * @param block_index Index of acknowledged block
 * @return BL_OK on success, error code on failure
 */
bootloader_result_t CommMgr_SendAcknowledgment(uint32_t block_index)
{
    bootloader_result_t result = BL_ERROR_GENERIC;
    uds_message_t uds_msg;
    
    /* Prepare UDS Transfer Data positive response */
    uds_msg.service_id = UDS_TRANSFER_DATA + 0x40; /* Positive response */
    uds_msg.data[0] = (uint8_t)(block_index & 0xFF); /* Block sequence counter */
    uds_msg.data_length = 1;
    
    switch (active_protocol)
    {
        case COMM_PROTOCOL_CAN:
            result = CAN_SendUDSMessage(&uds_msg);
            break;
            
        case COMM_PROTOCOL_ETHERNET:
            result = Ethernet_SendUDSMessage(&uds_msg);
            break;
            
        default:
            return BL_ERROR_INVALID_PARAMS;
    }
    
    if (result == BL_OK)
    {
        BL_DEBUG_PRINT("ACK sent for block %d", block_index);
    }
    
    return result;
}

/**
 * @brief Send error response
 * @param service_id Service ID that caused the error
 * @param nrc Negative Response Code
 * @return BL_OK on success, error code on failure
 */
bootloader_result_t CommMgr_SendErrorResponse(uint8_t service_id, uint8_t nrc)
{
    bootloader_result_t result = BL_ERROR_GENERIC;
    uds_message_t uds_msg;
    
    /* Prepare UDS negative response */
    uds_msg.service_id = 0x7F; /* Negative response SID */
    uds_msg.data[0] = service_id; /* Requested SID */
    uds_msg.data[1] = nrc; /* Negative Response Code */
    uds_msg.data_length = 2;
    
    switch (active_protocol)
    {
        case COMM_PROTOCOL_CAN:
            result = CAN_SendUDSMessage(&uds_msg);
            break;
            
        case COMM_PROTOCOL_ETHERNET:
            result = Ethernet_SendUDSMessage(&uds_msg);
            break;
            
        default:
            return BL_ERROR_INVALID_PARAMS;
    }
    
    BL_DEBUG_PRINT("Error response sent: SID=0x%02X, NRC=0x%02X", service_id, nrc);
    
    return result;
}

/**
 * @brief Process communication timeouts and keep-alive
 */
void CommMgr_ProcessTimeouts(void)
{
    uint32_t current_time = HAL_GetTick();
    
    /* Check session timeout */
    if (comm_state != COMM_STATE_IDLE && current_time > session_timeout)
    {
        BL_DEBUG_PRINT("Communication session timeout");
        CommMgr_ResetSession();
    }
    
    /* Send keep-alive if needed */
    switch (active_protocol)
    {
        case COMM_PROTOCOL_CAN:
            CAN_ProcessKeepAlive();
            break;
            
        case COMM_PROTOCOL_ETHERNET:
            Ethernet_ProcessKeepAlive();
            break;
            
        default:
            break;
    }
}

/**
 * @brief Reset communication session
 */
void CommMgr_ResetSession(void)
{
    comm_state = COMM_STATE_IDLE;
    active_protocol = COMM_PROTOCOL_NONE;
    memset(&current_firmware_info, 0, sizeof(firmware_info_t));
    session_timeout = 0;
    
    BL_DEBUG_PRINT("Communication session reset");
}

/**
 * @brief Get current communication state
 * @return Current communication state
 */
comm_state_t CommMgr_GetState(void)
{
    return comm_state;
}

/**
 * @brief Get active communication protocol
 * @return Active protocol
 */
comm_protocol_t CommMgr_GetActiveProtocol(void)
{
    return active_protocol;
}

/**
 * @brief Deinitialize Communication Manager
 */
void CommMgr_Deinitialize(void)
{
    #if ENABLE_CAN_COMMUNICATION
    CAN_Deinitialize();
    #endif
    
    #if ENABLE_ETHERNET_COMMUNICATION
    Ethernet_Deinitialize();
    #endif
    
    CommMgr_ResetSession();
    
    BL_DEBUG_PRINT("Communication Manager deinitialized");
}

/**
 * @brief Get communication statistics
 * @param stats Pointer to store communication statistics
 */
void CommMgr_GetStatistics(comm_stats_t* stats)
{
    if (stats != NULL)
    {
        switch (active_protocol)
        {
            case COMM_PROTOCOL_CAN:
                CAN_GetStatistics(stats);
                break;
                
            case COMM_PROTOCOL_ETHERNET:
                Ethernet_GetStatistics(stats);
                break;
                
            default:
                memset(stats, 0, sizeof(comm_stats_t));
                break;
        }
    }
}