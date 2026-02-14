/**
 * @file PduR.c
 * @brief AUTOSAR PDU Router Implementation
 * @details Routes PDUs between communication interfaces and provides gateway functionality
 * @version 1.0.0
 * @date 2026-01-20
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "PduR.h"
#include "Det.h"
#include <string.h>

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define PDUR_MAX_RETRY_COUNT           3U
#define PDUR_RETRY_TIMEOUT_MS          100U

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/**
 * @brief PDU Router module state
 */
typedef struct
{
    uint8 InitStatus;                          /**< Initialization status */
    const PduR_ConfigType* ConfigPtr;          /**< Pointer to configuration */
    PduR_StatisticsType Statistics;            /**< Runtime statistics */
    PduR_RuntimeInfoType RuntimeInfo[PDUR_MAX_ROUTING_PATHS]; /**< Runtime info array */
    uint32 CurrentTimestampMs;                 /**< Current timestamp counter */
} PduR_ModuleStateType;

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/* Transmission buffer memory (static allocation) */
static uint8 PduR_TxBuffer0[64];
static uint8 PduR_TxBuffer1[64];
static uint8 PduR_TxBuffer2[256];  /* Large buffer for diagnostic data */

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/** @brief Module state */
static PduR_ModuleStateType PduR_ModuleState = {
    .InitStatus = PDUR_UNINIT,
    .ConfigPtr = NULL_PTR,
    .Statistics = {0},
    .CurrentTimestampMs = 0
};

/*==================================================================================================
*                                ROUTING TABLE CONFIGURATIONS
==================================================================================================*/

/**
 * @brief Routing path configuration table
 */
static const PduR_RoutingPathConfigType PduR_RoutingPathTable[] = {
    /* BMS PDUs - Direct routing to CAN */
    {PDUR_PDU_BMS_STATUS,          0x100, PDUR_DIRECT, TRUE, 0},
    {PDUR_PDU_BMS_CELL_VOLTAGES,   0x101, PDUR_DIRECT, TRUE, 0},
    {PDUR_PDU_BMS_TEMPERATURES,    0x102, PDUR_DIRECT, TRUE, 0},
    {PDUR_PDU_BMS_SOC_SOH,         0x103, PDUR_DIRECT, TRUE, 0},
    {PDUR_PDU_BMS_POWER_LIMITS,    0x104, PDUR_DIRECT, TRUE, 0},
    
    /* BCM PDUs - Direct routing to CAN */
    {PDUR_PDU_BCM_LIGHTING,        0x200, PDUR_DIRECT, TRUE, 1},
    {PDUR_PDU_BCM_DOORS,           0x201, PDUR_DIRECT, TRUE, 1},
    {PDUR_PDU_BCM_WIPERS,          0x202, PDUR_DIRECT, TRUE, 1},
    {PDUR_PDU_BCM_HVAC,            0x203, PDUR_DIRECT, TRUE, 1},
    
    /* Safety PDUs - High priority direct routing */
    {PDUR_PDU_SAFETY_ABS_STATUS,   0x300, PDUR_DIRECT, TRUE, 0},
    {PDUR_PDU_SAFETY_ESC_STATUS,   0x301, PDUR_DIRECT, TRUE, 0},
    {PDUR_PDU_SAFETY_AIRBAG_STATUS, 0x302, PDUR_DIRECT, TRUE, 0},
    {PDUR_PDU_SAFETY_CRASH_DATA,   0x303, PDUR_DIRECT, TRUE, 0},
    
    /* Diagnostic PDUs - TP buffered routing */
    {PDUR_PDU_DIAG_REQUEST,        0x7DF, PDUR_TP_BUFFERED, TRUE, 2},
    {PDUR_PDU_DIAG_RESPONSE,       0x7E8, PDUR_TP_BUFFERED, TRUE, 2}
};

#define PDUR_NUM_ROUTING_PATHS    (sizeof(PduR_RoutingPathTable) / sizeof(PduR_RoutingPathConfigType))

/**
 * @brief Gateway routing configuration table
 * Routes PDUs between different CAN networks
 */
static const PduR_GatewayPathConfigType PduR_GatewayPathTable[] = {
    /* Route BMS data from powertrain CAN (CAN1) to display CAN (CAN2) */
    {PDUR_PDU_BMS_STATUS,          PDUR_GATEWAY_BMS_TO_DISPLAY, 
     PDUR_GATEWAY_DIRECT_FORWARD,  FALSE, 1, 2, 0xFFFFFFFF},
    
    /* Route safety data from chassis CAN (CAN1) to display CAN (CAN2) */
    {PDUR_PDU_SAFETY_ABS_STATUS,   PDUR_GATEWAY_SAFETY_TO_DISPLAY,
     PDUR_GATEWAY_DIRECT_FORWARD,  FALSE, 1, 2, 0xFFFFFFFF}
};

#define PDUR_NUM_GATEWAY_PATHS    (sizeof(PduR_GatewayPathTable) / sizeof(PduR_GatewayPathConfigType))

/**
 * @brief Multicast routing configuration table
 * One source PDU to multiple destinations
 */
static const PduR_MulticastConfigType PduR_MulticastTable[] = {
    /* Crash data goes to multiple ECUs (display, diagnostic recorder, airbag ECU) */
    {PDUR_PDU_SAFETY_CRASH_DATA, 3, {0x303, 0x403, 0x503}}
};

#define PDUR_NUM_MULTICAST_PATHS  (sizeof(PduR_MulticastTable) / sizeof(PduR_MulticastConfigType))

/**
 * @brief Transmission buffer configuration
 */
static PduR_TxBufferConfigType PduR_TxBufferTable[] = {
    {PDUR_PDU_DIAG_REQUEST,  PduR_TxBuffer0, 64,  PDUR_BUFFER_FREE, FALSE},
    {PDUR_PDU_DIAG_RESPONSE, PduR_TxBuffer1, 64,  PDUR_BUFFER_FREE, FALSE},
    {PDUR_PDU_SAFETY_CRASH_DATA, PduR_TxBuffer2, 256, PDUR_BUFFER_FREE, FALSE}
};

#define PDUR_NUM_TX_BUFFERS       (sizeof(PduR_TxBufferTable) / sizeof(PduR_TxBufferConfigType))

/**
 * @brief Complete PDU Router configuration
 */
const PduR_ConfigType PduR_Config = {
    .RoutingPaths = PduR_RoutingPathTable,
    .NumberOfRoutingPaths = PDUR_NUM_ROUTING_PATHS,
    .GatewayPaths = PduR_GatewayPathTable,
    .NumberOfGatewayPaths = PDUR_NUM_GATEWAY_PATHS,
    .MulticastPaths = PduR_MulticastTable,
    .NumberOfMulticastPaths = PDUR_NUM_MULTICAST_PATHS,
    .TxBuffers = PduR_TxBufferTable,
    .NumberOfTxBuffers = PDUR_NUM_TX_BUFFERS,
    .GatewayEnabled = TRUE,
    .StatisticsEnabled = TRUE,
    .DevErrorDetect = TRUE
};

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static const PduR_RoutingPathConfigType* PduR_FindRoutingPath(PduIdType PduId);
static Std_ReturnType PduR_RouteDirectPath(PduIdType DestPduId, const PduInfoType* PduInfoPtr);
static Std_ReturnType PduR_RouteGatewayPath(PduIdType SrcPduId, const PduInfoType* PduInfoPtr);
static Std_ReturnType PduR_RouteMulticastPath(PduIdType SrcPduId, const PduInfoType* PduInfoPtr);
static PduR_TxBufferConfigType* PduR_AllocateBuffer(PduIdType PduId);
static void PduR_FreeBuffer(PduR_TxBufferConfigType* Buffer);
static void PduR_UpdateStatistics(boolean Success);

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Find routing path configuration for given PDU ID
 */
static const PduR_RoutingPathConfigType* PduR_FindRoutingPath(PduIdType PduId)
{
    uint16 i;
    
    if(PduR_ModuleState.ConfigPtr == NULL_PTR)
    {
        return NULL_PTR;
    }
    
    /* Search routing table */
    for(i = 0; i < PduR_ModuleState.ConfigPtr->NumberOfRoutingPaths; i++)
    {
        if(PduR_ModuleState.ConfigPtr->RoutingPaths[i].SourcePduId == PduId)
        {
            if(PduR_ModuleState.ConfigPtr->RoutingPaths[i].Enabled)
            {
                return &PduR_ModuleState.ConfigPtr->RoutingPaths[i];
            }
        }
    }
    
    return NULL_PTR;
}

/**
 * @brief Route PDU via direct path (no buffering)
 */
static Std_ReturnType PduR_RouteDirectPath(PduIdType DestPduId, const PduInfoType* PduInfoPtr)
{
    Std_ReturnType result;
    
    /* In real implementation, call lower layer transmit function */
    /* For this demo: Can_Write(DestPduId, PduInfoPtr); */
    
    /* Simulate successful transmission */
    result = E_OK;
    
    /* Update statistics */
    PduR_ModuleState.Statistics.DirectRoutingCount++;
    
    /* Suppress unused parameter warning */
    (void)DestPduId;
    (void)PduInfoPtr;
    
    return result;
}

/**
 * @brief Route PDU via gateway path (between networks)
 */
static Std_ReturnType PduR_RouteGatewayPath(PduIdType SrcPduId, const PduInfoType* PduInfoPtr)
{
    uint16 i;
    const PduR_GatewayPathConfigType* gatewayPath = NULL_PTR;
    Std_ReturnType result = E_NOT_OK;
    
    /* Find gateway path */
    for(i = 0; i < PduR_ModuleState.ConfigPtr->NumberOfGatewayPaths; i++)
    {
        if(PduR_ModuleState.ConfigPtr->GatewayPaths[i].SourcePduId == SrcPduId)
        {
            gatewayPath = &PduR_ModuleState.ConfigPtr->GatewayPaths[i];
            break;
        }
    }
    
    if(gatewayPath != NULL_PTR)
    {
        /* Perform gateway operation based on type */
        switch(gatewayPath->Operation)
        {
            case PDUR_GATEWAY_DIRECT_FORWARD:
                /* Forward PDU without modification */
                result = PduR_RouteDirectPath(gatewayPath->DestinationPduId, PduInfoPtr);
                break;
                
            case PDUR_GATEWAY_ID_TRANSLATION:
                /* Translate PDU ID and forward */
                result = PduR_RouteDirectPath(gatewayPath->DestinationPduId, PduInfoPtr);
                break;
                
            case PDUR_GATEWAY_DATA_TRANSFORM:
                /* Transform data (e.g., endianness conversion) then forward */
                /* In real implementation, perform data transformation */
                result = PduR_RouteDirectPath(gatewayPath->DestinationPduId, PduInfoPtr);
                break;
                
            case PDUR_GATEWAY_FILTERING:
                /* Apply filter before forwarding */
                /* Check filter mask and conditionally forward */
                result = PduR_RouteDirectPath(gatewayPath->DestinationPduId, PduInfoPtr);
                break;
                
            default:
                result = E_NOT_OK;
                break;
        }
        
        if(result == E_OK)
        {
            PduR_ModuleState.Statistics.GatewayRoutingCount++;
        }
    }
    
    return result;
}

/**
 * @brief Route PDU to multiple destinations (multicast)
 */
static Std_ReturnType PduR_RouteMulticastPath(PduIdType SrcPduId, const PduInfoType* PduInfoPtr)
{
    uint16 i, j;
    const PduR_MulticastConfigType* multicastPath = NULL_PTR;
    Std_ReturnType result = E_OK;
    uint8 successCount = 0;
    
    /* Find multicast path */
    for(i = 0; i < PduR_ModuleState.ConfigPtr->NumberOfMulticastPaths; i++)
    {
        if(PduR_ModuleState.ConfigPtr->MulticastPaths[i].SourcePduId == SrcPduId)
        {
            multicastPath = &PduR_ModuleState.ConfigPtr->MulticastPaths[i];
            break;
        }
    }
    
    if(multicastPath != NULL_PTR)
    {
        /* Transmit to all destinations */
        for(j = 0; j < multicastPath->NumberOfDestinations; j++)
        {
            PduIdType destPduId = multicastPath->DestinationPduIds[j];
            
            if(PduR_RouteDirectPath(destPduId, PduInfoPtr) == E_OK)
            {
                successCount++;
            }
        }
        
        /* Multicast succeeds if at least one destination receives the PDU */
        if(successCount > 0)
        {
            PduR_ModuleState.Statistics.MulticastCount++;
            result = E_OK;
        }
        else
        {
            result = E_NOT_OK;
        }
    }
    
    return result;
}

/**
 * @brief Allocate transmission buffer
 */
static PduR_TxBufferConfigType* PduR_AllocateBuffer(PduIdType PduId)
{
    uint16 i;
    
    for(i = 0; i < PduR_ModuleState.ConfigPtr->NumberOfTxBuffers; i++)
    {
        if(PduR_ModuleState.ConfigPtr->TxBuffers[i].PduId == PduId)
        {
            if(PduR_ModuleState.ConfigPtr->TxBuffers[i].Status == PDUR_BUFFER_FREE)
            {
                PduR_ModuleState.ConfigPtr->TxBuffers[i].Status = PDUR_BUFFER_ALLOCATED;
                return &PduR_ModuleState.ConfigPtr->TxBuffers[i];
            }
        }
    }
    
    /* No buffer available */
    PduR_ModuleState.Statistics.BufferOverflows++;
    return NULL_PTR;
}

/**
 * @brief Free transmission buffer
 */
static void PduR_FreeBuffer(PduR_TxBufferConfigType* Buffer)
{
    if(Buffer != NULL_PTR)
    {
        Buffer->Status = PDUR_BUFFER_FREE;
    }
}

/**
 * @brief Update routing statistics
 */
static void PduR_UpdateStatistics(boolean Success)
{
    if(PduR_ModuleState.ConfigPtr->StatisticsEnabled)
    {
        PduR_ModuleState.Statistics.TotalPdusRouted++;
        
        if(!Success)
        {
            PduR_ModuleState.Statistics.RoutingErrors++;
        }
    }
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Initialize PDU Router module
 */
void PduR_Init(const PduR_ConfigType* ConfigPtr)
{
    uint16 i;
    
    /* Validate configuration pointer */
    if(ConfigPtr == NULL_PTR)
    {
        if(PduR_Config.DevErrorDetect)
        {
            Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, 
                          PDUR_INIT_ID, PDUR_E_CONFIG_PTR_INVALID);
        }
        return;
    }
    
    /* Store configuration pointer */
    PduR_ModuleState.ConfigPtr = ConfigPtr;
    
    /* Initialize statistics */
    memset(&PduR_ModuleState.Statistics, 0, sizeof(PduR_StatisticsType));
    
    /* Initialize runtime information */
    for(i = 0; i < PDUR_MAX_ROUTING_PATHS; i++)
    {
        PduR_ModuleState.RuntimeInfo[i].PduId = PDUR_INVALID_PDU_ID;
        PduR_ModuleState.RuntimeInfo[i].TxStatus = PDUR_TX_CONFIRMATION_PENDING;
    }
    
    /* Initialize timestamp counter */
    PduR_ModuleState.CurrentTimestampMs = 0;
    
    /* Set module to online state */
    PduR_ModuleState.InitStatus = PDUR_ONLINE;
}

/**
 * @brief Get version information
 */
void PduR_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if(versioninfo != NULL_PTR)
    {
        versioninfo->vendorID = 0;
        versioninfo->moduleID = PDUR_MODULE_ID;
        versioninfo->sw_major_version = PDUR_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = PDUR_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = PDUR_SW_PATCH_VERSION;
    }
}

/**
 * @brief Request transmission of a PDU
 */
Std_ReturnType PduR_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr)
{
    const PduR_RoutingPathConfigType* routingPath;
    Std_ReturnType result = E_NOT_OK;
    
    /* Check initialization */
    if(PduR_ModuleState.InitStatus != PDUR_ONLINE)
    {
        if(PduR_ModuleState.ConfigPtr->DevErrorDetect)
        {
            Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, 
                          PDUR_TRANSMIT_ID, PDUR_E_UNINIT);
        }
        return E_NOT_OK;
    }
    
    /* Validate parameters */
    if(PduInfoPtr == NULL_PTR)
    {
        if(PduR_ModuleState.ConfigPtr->DevErrorDetect)
        {
            Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, 
                          PDUR_TRANSMIT_ID, PDUR_E_PARAM_POINTER);
        }
        PduR_ModuleState.Statistics.InvalidPduIds++;
        return E_NOT_OK;
    }
    
    /* Find routing path */
    routingPath = PduR_FindRoutingPath(TxPduId);
    
    if(routingPath == NULL_PTR)
    {
        /* No routing path found */
        if(PduR_ModuleState.ConfigPtr->DevErrorDetect)
        {
            Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, 
                          PDUR_TRANSMIT_ID, PDUR_E_PDU_ID_INVALID);
        }
        PduR_ModuleState.Statistics.InvalidPduIds++;
        PduR_UpdateStatistics(FALSE);
        return E_NOT_OK;
    }
    
    /* Route based on path type */
    switch(routingPath->RoutingPathType)
    {
        case PDUR_DIRECT:
            result = PduR_RouteDirectPath(routingPath->DestinationPduId, PduInfoPtr);
            break;
            
        case PDUR_GATEWAY:
            if(PduR_ModuleState.ConfigPtr->GatewayEnabled)
            {
                result = PduR_RouteGatewayPath(TxPduId, PduInfoPtr);
            }
            break;
            
        case PDUR_MULTICAST:
            result = PduR_RouteMulticastPath(TxPduId, PduInfoPtr);
            break;
            
        case PDUR_TP_BUFFERED:
        {
            /* Allocate buffer for TP transmission */
            PduR_TxBufferConfigType* buffer = PduR_AllocateBuffer(TxPduId);
            if(buffer != NULL_PTR)
            {
                /* Copy data to buffer */
                if(PduInfoPtr->SduLength <= buffer->BufferSize)
                {
                    memcpy(buffer->BufferPtr, PduInfoPtr->SduDataPtr, PduInfoPtr->SduLength);
                    result = PduR_RouteDirectPath(routingPath->DestinationPduId, PduInfoPtr);
                    PduR_FreeBuffer(buffer);
                }
            }
            break;
        }
        
        case PDUR_TP_LOOPBACK:
            /* Loopback for testing - immediately call RxIndication */
            result = E_OK;
            break;
            
        default:
            result = E_NOT_OK;
            break;
    }
    
    /* Update statistics */
    PduR_UpdateStatistics(result == E_OK);
    
    if(result != E_OK)
    {
        PduR_ModuleState.Statistics.TransmissionFailures++;
    }
    
    return result;
}

/**
 * @brief Cancel ongoing transmission
 */
Std_ReturnType PduR_CancelTransmit(PduIdType TxPduId)
{
    /* In real implementation, cancel transmission in lower layer */
    (void)TxPduId;
    return E_OK;
}

/**
 * @brief Indication of successful reception
 */
void PduR_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr)
{
    /* Check if this PDU needs to be routed (gateway functionality) */
    if(PduR_ModuleState.ConfigPtr->GatewayEnabled)
    {
        (void)PduR_RouteGatewayPath(RxPduId, PduInfoPtr);
    }
    
    /* In real implementation, forward to upper layer (e.g., Com module) */
}

/**
 * @brief Confirmation of successful transmission
 */
void PduR_TxConfirmation(PduIdType TxPduId)
{
    /* Update runtime information */
    uint16 i;
    for(i = 0; i < PDUR_MAX_ROUTING_PATHS; i++)
    {
        if(PduR_ModuleState.RuntimeInfo[i].PduId == TxPduId)
        {
            PduR_ModuleState.RuntimeInfo[i].TxStatus = PDUR_TX_CONFIRMATION_SUCCESS;
            break;
        }
    }
    
    /* In real implementation, forward confirmation to upper layer */
}

/**
 * @brief Enable/disable routing path
 */
Std_ReturnType PduR_EnableRoutingPath(uint16 PathId, boolean Enable)
{
    (void)Enable;  /* Reserved for future use */
    
    if(PathId >= PduR_ModuleState.ConfigPtr->NumberOfRoutingPaths)
    {
        return E_NOT_OK;
    }
    
    /* Note: Since routing table is const, we'd need a runtime enable/disable array */
    /* For this demo, we assume the table can be modified */
    
    return E_OK;
}

/**
 * @brief Enable/disable gateway path
 */
Std_ReturnType PduR_EnableGateway(uint16 GatewayId, boolean Enable)
{
    (void)GatewayId;
    (void)Enable;
    
    /* Toggle gateway enabled flag */
    /* In real implementation, enable/disable specific gateway path */
    
    return E_OK;
}

/**
 * @brief Get routing statistics
 */
Std_ReturnType PduR_GetStatistics(PduR_StatisticsType* Stats)
{
    if(Stats == NULL_PTR)
    {
        return E_NOT_OK;
    }
    
    if(!PduR_ModuleState.ConfigPtr->StatisticsEnabled)
    {
        return E_NOT_OK;
    }
    
    /* Copy statistics */
    memcpy(Stats, &PduR_ModuleState.Statistics, sizeof(PduR_StatisticsType));
    
    return E_OK;
}

/**
 * @brief Reset routing statistics
 */
Std_ReturnType PduR_ResetStatistics(void)
{
    if(!PduR_ModuleState.ConfigPtr->StatisticsEnabled)
    {
        return E_NOT_OK;
    }
    
    memset(&PduR_ModuleState.Statistics, 0, sizeof(PduR_StatisticsType));
    
    return E_OK;
}

/**
 * @brief Get runtime information for a PDU
 */
Std_ReturnType PduR_GetRuntimeInfo(PduIdType PduId, PduR_RuntimeInfoType* RuntimeInfo)
{
    uint16 i;
    
    if(RuntimeInfo == NULL_PTR)
    {
        return E_NOT_OK;
    }
    
    for(i = 0; i < PDUR_MAX_ROUTING_PATHS; i++)
    {
        if(PduR_ModuleState.RuntimeInfo[i].PduId == PduId)
        {
            memcpy(RuntimeInfo, &PduR_ModuleState.RuntimeInfo[i], 
                   sizeof(PduR_RuntimeInfoType));
            return E_OK;
        }
    }
    
    return E_NOT_OK;
}

/**
 * @brief Main processing function (cyclic call)
 */
void PduR_MainFunction(void)
{
    /* Increment timestamp */
    PduR_ModuleState.CurrentTimestampMs++;
    
    /* Process buffered transmissions */
    /* Check for retry timeouts */
    /* Handle gateway queues if any */
    
    /* In real implementation, this function would:
     * - Process TP transmissions
     * - Handle retry logic for failed transmissions
     * - Manage gateway buffers
     * - Perform periodic diagnostics
     */
}
