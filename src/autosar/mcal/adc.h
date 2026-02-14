/**
 * @file adc.h
 * @brief AUTOSAR ADC Driver Interface
 * @details Simulated ADC MCAL driver for automotive embedded interview demonstration
 * @version 1.0
 * @author Embedded Systems Engineer
 * @date 2026
 * 
 * @note This implementation follows AUTOSAR 4.2.1 specification
 * @note Demonstrates MISRA-C compliance and safety-critical design patterns
 */

#ifndef ADC_H
#define ADC_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"
#include "Adc_Types.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define ADC_VENDOR_ID                   43U
#define ADC_MODULE_ID                   123U
#define ADC_INSTANCE_ID                 0U

/* ADC Service IDs */
#define ADC_INIT_ID                     0x00U
#define ADC_DEINIT_ID                   0x01U
#define ADC_START_GROUP_CONVERSION_ID   0x02U
#define ADC_STOP_GROUP_CONVERSION_ID    0x03U
#define ADC_READ_GROUP_ID               0x04U
#define ADC_ENABLE_HARDWARE_TRIGGER_ID  0x05U
#define ADC_DISABLE_HARDWARE_TRIGGER_ID 0x06U
#define ADC_ENABLE_GROUP_NOTIFICATION_ID 0x07U
#define ADC_DISABLE_GROUP_NOTIFICATION_ID 0x08U

/* ADC Development Error Codes */
#define ADC_E_UNINIT                    0x0AU
#define ADC_E_BUSY                      0x0BU
#define ADC_E_IDLE                      0x0CU
#define ADC_E_ALREADY_INITIALIZED       0x0DU
#define ADC_E_PARAM_CONFIG              0x0EU
#define ADC_E_PARAM_POINTER             0x14U
#define ADC_E_PARAM_GROUP               0x15U
#define ADC_E_WRONG_CONV_MODE           0x16U
#define ADC_E_WRONG_TRIGG_SRC           0x17U
#define ADC_E_NOTIF_CAPABILITY          0x18U
#define ADC_E_BUFFER_UNINIT             0x19U

/* Channel definitions for EV system */
#define ADC_CHANNEL_BATTERY_VOLTAGE     0U
#define ADC_CHANNEL_BATTERY_CURRENT     1U
#define ADC_CHANNEL_MOTOR_TEMP          2U
#define ADC_CHANNEL_INVERTER_TEMP       3U
#define ADC_CHANNEL_THROTTLE_POSITION   4U
#define ADC_CHANNEL_BRAKE_PRESSURE      5U

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
typedef enum
{
    ADC_IDLE = 0U,
    ADC_BUSY = 1U,
    ADC_COMPLETED = 2U,
    ADC_STREAM_COMPLETED = 3U
} Adc_StatusType;

typedef enum
{
    ADC_TRIGG_SRC_SW = 0U,
    ADC_TRIGG_SRC_HW = 1U
} Adc_TriggerSourceType;

typedef enum
{
    ADC_CONV_MODE_ONESHOT = 0U,
    ADC_CONV_MODE_CONTINUOUS = 1U
} Adc_GroupConvModeType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef uint16 Adc_ValueGroupType;
typedef uint8 Adc_GroupType;
typedef uint8 Adc_ChannelType;

typedef struct
{
    Adc_GroupType GroupId;
    Adc_TriggerSourceType TriggerSource;
    Adc_GroupConvModeType ConversionMode;
    Adc_ValueGroupType* ResultBufferPtr;
    uint8 NumChannels;
    const Adc_ChannelType* ChannelList;
    void (*GroupNotification)(void);
} Adc_GroupConfigType;

typedef struct
{
    const Adc_GroupConfigType* Groups;
    uint8 NumGroups;
} Adc_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern const Adc_ConfigType Adc_Config;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initializes the ADC hardware and driver
 * @param[in] ConfigPtr Pointer to configuration set
 * @return None
 * @pre ADC must be uninitialized
 * @post ADC driver is initialized and ready for operation
 */
void Adc_Init(const Adc_ConfigType* ConfigPtr);

/**
 * @brief Returns the initialization state of the ADC driver
 * @param None
 * @return Std_ReturnType E_OK: ADC is initialized, E_NOT_OK: ADC is not initialized
 */
Std_ReturnType Adc_GetInitState(void);

/**
 * @brief Starts the conversion of all channels of the requested ADC Channel group
 * @param[in] Group ADC group ID
 * @return None
 * @pre ADC driver must be initialized
 */
void Adc_StartGroupConversion(Adc_GroupType Group);

/**
 * @brief Stops the conversion of the requested ADC Channel group
 * @param[in] Group ADC group ID  
 * @return None
 * @pre ADC driver must be initialized
 */
void Adc_StopGroupConversion(Adc_GroupType Group);

/**
 * @brief Reads the group conversion result of the last completed conversion
 * @param[in] Group ADC group ID
 * @param[out] DataBufferPtr Pointer to a buffer to store the conversion results
 * @return Std_ReturnType E_OK: Result available, E_NOT_OK: No result available
 * @pre ADC driver must be initialized
 */
Std_ReturnType Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr);

/**
 * @brief Returns the conversion status of the requested ADC Channel group
 * @param[in] Group ADC group ID
 * @return Adc_StatusType Current status of the specified group
 * @pre ADC driver must be initialized
 */
Adc_StatusType Adc_GetGroupStatus(Adc_GroupType Group);

/**
 * @brief Enables the notification mechanism for the requested ADC Channel group
 * @param[in] Group ADC group ID
 * @return None
 * @pre ADC driver must be initialized and group must support notification
 */
void Adc_EnableGroupNotification(Adc_GroupType Group);

/**
 * @brief Disables the notification mechanism for the requested ADC Channel group  
 * @param[in] Group ADC group ID
 * @return None
 * @pre ADC driver must be initialized
 */
void Adc_DisableGroupNotification(Adc_GroupType Group);

#endif /* ADC_H */