/**
 * @file adc.c
 * @brief AUTOSAR ADC Driver Implementation
 * @details Simulated ADC MCAL driver implementation for automotive embedded systems
 * @version 1.0
 * @author Embedded Systems Engineer  
 * @date 2026
 * 
 * @note This implementation demonstrates AUTOSAR compliance and safety-critical patterns
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "adc.h"
#include "Det.h"
#include <string.h>
#include <stdlib.h>

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define ADC_SIMULATION_MAX_VALUE        4095U  /* 12-bit ADC */
#define ADC_SIMULATION_NOISE_RANGE      10U    /* +/- 10 ADC counts noise */

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef struct
{
    boolean Initialized;
    Adc_StatusType GroupStatus[8U];  /* Support up to 8 groups */
    boolean NotificationEnabled[8U];
    Adc_ValueGroupType LastResults[8U][16U];  /* Up to 16 channels per group */
} Adc_ModuleStateType;

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
static Adc_ModuleStateType Adc_ModuleState = {
    .Initialized = FALSE,
    .GroupStatus = {ADC_IDLE},
    .NotificationEnabled = {FALSE},
    .LastResults = {{0U}}
};

static const Adc_ConfigType* Adc_ConfigPtr = NULL_PTR;

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static uint16 Adc_SimulateChannelRead(Adc_ChannelType Channel);
static void Adc_ProcessGroupConversion(Adc_GroupType Group);

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Simulates reading an ADC channel value
 * @param[in] Channel ADC channel to read
 * @return uint16 Simulated ADC value
 */
static uint16 Adc_SimulateChannelRead(Adc_ChannelType Channel)
{
    uint16 SimulatedValue = 0U;
    
    /* Simulate realistic values for EV system channels */
    switch (Channel)
    {
        case ADC_CHANNEL_BATTERY_VOLTAGE:
            /* Simulate 400V battery pack (scaled to 12-bit ADC) */
            SimulatedValue = 3276U + (rand() % ADC_SIMULATION_NOISE_RANGE);
            break;
            
        case ADC_CHANNEL_BATTERY_CURRENT:
            /* Simulate varying current draw */
            SimulatedValue = 2048U + (rand() % 1000U) - 500U;
            break;
            
        case ADC_CHANNEL_MOTOR_TEMP:
            /* Simulate motor temperature (60-80°C range) */
            SimulatedValue = 2400U + (rand() % 400U);
            break;
            
        case ADC_CHANNEL_INVERTER_TEMP:
            /* Simulate inverter temperature */
            SimulatedValue = 2200U + (rand() % 600U);
            break;
            
        case ADC_CHANNEL_THROTTLE_POSITION:
            /* Simulate throttle position (0-100%) */
            SimulatedValue = rand() % ADC_SIMULATION_MAX_VALUE;
            break;
            
        case ADC_CHANNEL_BRAKE_PRESSURE:
            /* Simulate brake pressure */
            SimulatedValue = rand() % 1000U;
            break;
            
        default:
            SimulatedValue = 0U;
            break;
    }
    
    /* Ensure value doesn't exceed ADC range */
    if (SimulatedValue > ADC_SIMULATION_MAX_VALUE)
    {
        SimulatedValue = ADC_SIMULATION_MAX_VALUE;
    }
    
    return SimulatedValue;
}

/**
 * @brief Processes group conversion and updates status
 * @param[in] Group ADC group to process
 * @return None
 */
static void Adc_ProcessGroupConversion(Adc_GroupType Group)
{
    uint8 ChannelIndex;
    const Adc_GroupConfigType* GroupConfig;
    
    if ((Group < Adc_ConfigPtr->NumGroups) && (Adc_ConfigPtr != NULL_PTR))
    {
        GroupConfig = &Adc_ConfigPtr->Groups[Group];
        
        /* Simulate conversion for each channel in the group */
        for (ChannelIndex = 0U; ChannelIndex < GroupConfig->NumChannels; ChannelIndex++)
        {
            Adc_ModuleState.LastResults[Group][ChannelIndex] = 
                Adc_SimulateChannelRead(GroupConfig->ChannelList[ChannelIndex]);
        }
        
        /* Update group status */
        Adc_ModuleState.GroupStatus[Group] = ADC_COMPLETED;
        
        /* Call notification if enabled */
        if ((Adc_ModuleState.NotificationEnabled[Group] == TRUE) && 
            (GroupConfig->GroupNotification != NULL_PTR))
        {
            GroupConfig->GroupNotification();
        }
    }
}

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Initializes the ADC hardware and driver
 */
void Adc_Init(const Adc_ConfigType* ConfigPtr)
{
    uint8 GroupIndex;
    
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (ConfigPtr == NULL_PTR)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_INIT_ID, ADC_E_PARAM_CONFIG);
        return;
    }
    
    if (Adc_ModuleState.Initialized == TRUE)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_INIT_ID, ADC_E_ALREADY_INITIALIZED);
        return;
    }
#endif
    
    /* Store configuration pointer */
    Adc_ConfigPtr = ConfigPtr;
    
    /* Initialize all groups to idle state */
    for (GroupIndex = 0U; GroupIndex < ConfigPtr->NumGroups; GroupIndex++)
    {
        Adc_ModuleState.GroupStatus[GroupIndex] = ADC_IDLE;
        Adc_ModuleState.NotificationEnabled[GroupIndex] = FALSE;
    }
    
    /* Mark driver as initialized */
    Adc_ModuleState.Initialized = TRUE;
}

/**
 * @brief Returns the initialization state of the ADC driver
 */
Std_ReturnType Adc_GetInitState(void)
{
    return (Adc_ModuleState.Initialized == TRUE) ? E_OK : E_NOT_OK;
}

/**
 * @brief Starts the conversion of all channels of the requested ADC Channel group
 */
void Adc_StartGroupConversion(Adc_GroupType Group)
{
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (Adc_ModuleState.Initialized != TRUE)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_START_GROUP_CONVERSION_ID, ADC_E_UNINIT);
        return;
    }
    
    if (Group >= Adc_ConfigPtr->NumGroups)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_START_GROUP_CONVERSION_ID, ADC_E_PARAM_GROUP);
        return;
    }
    
    if (Adc_ModuleState.GroupStatus[Group] == ADC_BUSY)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_START_GROUP_CONVERSION_ID, ADC_E_BUSY);
        return;
    }
#endif
    
    /* Set group to busy state */
    Adc_ModuleState.GroupStatus[Group] = ADC_BUSY;
    
    /* Simulate immediate conversion completion for demo purposes */
    /* In real implementation, this would trigger hardware conversion */
    Adc_ProcessGroupConversion(Group);
}

/**
 * @brief Stops the conversion of the requested ADC Channel group
 */
void Adc_StopGroupConversion(Adc_GroupType Group)
{
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (Adc_ModuleState.Initialized != TRUE)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_STOP_GROUP_CONVERSION_ID, ADC_E_UNINIT);
        return;
    }
    
    if (Group >= Adc_ConfigPtr->NumGroups)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_STOP_GROUP_CONVERSION_ID, ADC_E_PARAM_GROUP);
        return;
    }
    
    if (Adc_ModuleState.GroupStatus[Group] == ADC_IDLE)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_STOP_GROUP_CONVERSION_ID, ADC_E_IDLE);
        return;
    }
#endif
    
    /* Set group back to idle state */
    Adc_ModuleState.GroupStatus[Group] = ADC_IDLE;
}

/**
 * @brief Reads the group conversion result of the last completed conversion
 */
Std_ReturnType Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr)
{
    uint8 ChannelIndex;
    const Adc_GroupConfigType* GroupConfig;
    Std_ReturnType RetVal = E_NOT_OK;
    
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (Adc_ModuleState.Initialized != TRUE)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_READ_GROUP_ID, ADC_E_UNINIT);
        return E_NOT_OK;
    }
    
    if (DataBufferPtr == NULL_PTR)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_READ_GROUP_ID, ADC_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    
    if (Group >= Adc_ConfigPtr->NumGroups)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_READ_GROUP_ID, ADC_E_PARAM_GROUP);
        return E_NOT_OK;
    }
#endif
    
    /* Check if conversion results are available */
    if (Adc_ModuleState.GroupStatus[Group] == ADC_COMPLETED)
    {
        GroupConfig = &Adc_ConfigPtr->Groups[Group];
        
        /* Copy results to output buffer */
        for (ChannelIndex = 0U; ChannelIndex < GroupConfig->NumChannels; ChannelIndex++)
        {
            DataBufferPtr[ChannelIndex] = Adc_ModuleState.LastResults[Group][ChannelIndex];
        }
        
        /* Reset group status to idle after reading */
        Adc_ModuleState.GroupStatus[Group] = ADC_IDLE;
        RetVal = E_OK;
    }
    
    return RetVal;
}

/**
 * @brief Returns the conversion status of the requested ADC Channel group
 */
Adc_StatusType Adc_GetGroupStatus(Adc_GroupType Group)
{
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (Adc_ModuleState.Initialized != TRUE)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_READ_GROUP_ID, ADC_E_UNINIT);
        return ADC_IDLE;
    }
    
    if (Group >= Adc_ConfigPtr->NumGroups)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_READ_GROUP_ID, ADC_E_PARAM_GROUP);
        return ADC_IDLE;
    }
#endif
    
    return Adc_ModuleState.GroupStatus[Group];
}

/**
 * @brief Enables the notification mechanism for the requested ADC Channel group
 */
void Adc_EnableGroupNotification(Adc_GroupType Group)
{
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (Adc_ModuleState.Initialized != TRUE)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_ENABLE_GROUP_NOTIFICATION_ID, ADC_E_UNINIT);
        return;
    }
    
    if (Group >= Adc_ConfigPtr->NumGroups)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_ENABLE_GROUP_NOTIFICATION_ID, ADC_E_PARAM_GROUP);
        return;
    }
    
    if (Adc_ConfigPtr->Groups[Group].GroupNotification == NULL_PTR)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_ENABLE_GROUP_NOTIFICATION_ID, ADC_E_NOTIF_CAPABILITY);
        return;
    }
#endif
    
    Adc_ModuleState.NotificationEnabled[Group] = TRUE;
}

/**
 * @brief Disables the notification mechanism for the requested ADC Channel group
 */
void Adc_DisableGroupNotification(Adc_GroupType Group)
{
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (Adc_ModuleState.Initialized != TRUE)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_DISABLE_GROUP_NOTIFICATION_ID, ADC_E_UNINIT);
        return;
    }
    
    if (Group >= Adc_ConfigPtr->NumGroups)
    {
        (void)Det_ReportError(ADC_MODULE_ID, ADC_INSTANCE_ID, ADC_DISABLE_GROUP_NOTIFICATION_ID, ADC_E_PARAM_GROUP);
        return;
    }
#endif
    
    Adc_ModuleState.NotificationEnabled[Group] = FALSE;
}