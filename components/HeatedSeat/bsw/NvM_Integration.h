/**
 * @file NvM_Integration.h
 * @brief NvM Integration Header for Heated Seat Component
 */

#ifndef NVM_INTEGRATION_H
#define NVM_INTEGRATION_H

#include "Std_Types.h"

/* User preferences structure */
typedef struct {
    boolean autoHeatEnable;     /* Auto-heat when occupied */
    uint8 maxTemperature;       /* Max allowed temp level (0-3) */
    boolean reminderEnable;     /* Reminder if seat hot when exiting */
    uint8 reserved;             /* Reserved for future use */
} HeatedSeat_UserPreferences_t;

/**
 * @brief Initialize NvM for heated seat
 */
void NvM_HeatedSeat_Init(void);

/**
 * @brief Save left seat heating level to NvM
 * @param level Heating level (0-3)
 */
void NvM_SaveLeftLevel(uint8 level);

/**
 * @brief Save right seat heating level to NvM
 * @param level Heating level (0-3)
 */
void NvM_SaveRightLevel(uint8 level);

/**
 * @brief Read left seat heating level from NvM
 * @return Last saved heating level
 */
uint8 NvM_ReadLeftLevel(void);

/**
 * @brief Read right seat heating level from NvM
 * @return Last saved heating level
 */
uint8 NvM_ReadRightLevel(void);

/**
 * @brief Save user preferences to NvM
 * @param preferences Pointer to preferences structure
 */
void NvM_SavePreferences(const HeatedSeat_UserPreferences_t *preferences);

/**
 * @brief Read user preferences from NvM
 * @param preferences Pointer to store preferences
 */
void NvM_ReadPreferences(HeatedSeat_UserPreferences_t *preferences);

/**
 * @brief Restore all blocks to default values
 */
void NvM_RestoreDefaults(void);

/* NvM Callback */
void NvM_JobEndNotification(uint8 ServiceId, NvM_RequestResultType JobResult);

#endif /* NVM_INTEGRATION_H */
