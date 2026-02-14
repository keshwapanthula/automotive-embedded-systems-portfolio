/**
 * @file NvM_Integration.c
 * @brief NvM (Non-volatile Memory) Integration for Heated Seat
 * @details Stores user preferences for heating levels
 * 
 * NVRAM Blocks:
 * - Block 1: Left seat last heating level
 * - Block 2: Right seat last heating level
 * - Block 3: User preferences (auto-heat enable, max temp)
 */

#include "NvM.h"
#include "NvM_Integration.h"

/* NvM Block IDs */
#define NVM_BLOCK_HEATSEAT_LEFT_LEVEL       1U
#define NVM_BLOCK_HEATSEAT_RIGHT_LEVEL      2U
#define NVM_BLOCK_HEATSEAT_PREFERENCES      3U

/* NvM block sizes */
#define NVM_BLOCK_SIZE_LEVEL                1U
#define NVM_BLOCK_SIZE_PREFERENCES          4U

/* RAM mirrors for NvM blocks */
static uint8 nvmRamMirror_LeftLevel = 0U;
static uint8 nvmRamMirror_RightLevel = 0U;
static HeatedSeat_UserPreferences_t nvmRamMirror_Preferences = {
    .autoHeatEnable = FALSE,
    .maxTemperature = 2U,  /* Default: MEDIUM */
    .reminderEnable = FALSE,
    .reserved = 0U
};

/* Default values for NvM blocks */
static const uint8 nvmDefaultLeftLevel = 0U;
static const uint8 nvmDefaultRightLevel = 0U;
static const HeatedSeat_UserPreferences_t nvmDefaultPreferences = {
    .autoHeatEnable = FALSE,
    .maxTemperature = 2U,
    .reminderEnable = FALSE,
    .reserved = 0U
};

/**
 * @brief Initialize NvM for heated seat
 */
void NvM_HeatedSeat_Init(void)
{
    /* Set RAM block data addresses */
    NvM_SetRamBlockStatus(NVM_BLOCK_HEATSEAT_LEFT_LEVEL, TRUE);
    NvM_SetRamBlockStatus(NVM_BLOCK_HEATSEAT_RIGHT_LEVEL, TRUE);
    NvM_SetRamBlockStatus(NVM_BLOCK_HEATSEAT_PREFERENCES, TRUE);
    
    /* Read blocks from NvM during startup */
    NvM_ReadBlock(NVM_BLOCK_HEATSEAT_LEFT_LEVEL, &nvmRamMirror_LeftLevel);
    NvM_ReadBlock(NVM_BLOCK_HEATSEAT_RIGHT_LEVEL, &nvmRamMirror_RightLevel);
    NvM_ReadBlock(NVM_BLOCK_HEATSEAT_PREFERENCES, &nvmRamMirror_Preferences);
}

/**
 * @brief Save left seat heating level to NvM
 * @param level Heating level (0-3)
 */
void NvM_SaveLeftLevel(uint8 level)
{
    nvmRamMirror_LeftLevel = level;
    NvM_WriteBlock(NVM_BLOCK_HEATSEAT_LEFT_LEVEL, &nvmRamMirror_LeftLevel);
}

/**
 * @brief Save right seat heating level to NvM
 * @param level Heating level (0-3)
 */
void NvM_SaveRightLevel(uint8 level)
{
    nvmRamMirror_RightLevel = level;
    NvM_WriteBlock(NVM_BLOCK_HEATSEAT_RIGHT_LEVEL, &nvmRamMirror_RightLevel);
}

/**
 * @brief Read left seat heating level from NvM
 * @return Last saved heating level
 */
uint8 NvM_ReadLeftLevel(void)
{
    return nvmRamMirror_LeftLevel;
}

/**
 * @brief Read right seat heating level from NvM
 * @return Last saved heating level
 */
uint8 NvM_ReadRightLevel(void)
{
    return nvmRamMirror_RightLevel;
}

/**
 * @brief Save user preferences to NvM
 * @param preferences Pointer to preferences structure
 */
void NvM_SavePreferences(const HeatedSeat_UserPreferences_t *preferences)
{
    nvmRamMirror_Preferences = *preferences;
    NvM_WriteBlock(NVM_BLOCK_HEATSEAT_PREFERENCES, &nvmRamMirror_Preferences);
}

/**
 * @brief Read user preferences from NvM
 * @param preferences Pointer to store preferences
 */
void NvM_ReadPreferences(HeatedSeat_UserPreferences_t *preferences)
{
    *preferences = nvmRamMirror_Preferences;
}

/**
 * @brief NvM job end notification callback
 * @param ServiceId NvM service that completed
 * @param JobResult Result of the NvM job
 */
void NvM_JobEndNotification(uint8 ServiceId, NvM_RequestResultType JobResult)
{
    if (JobResult == NVM_REQ_OK)
    {
        /* NvM operation successful */
    }
    else if (JobResult == NVM_REQ_BLOCK_SKIPPED)
    {
        /* Block skipped - use defaults */
    }
    else
    {
        /* NvM error - report to DEM */
    }
}

/**
 * @brief Restore all blocks to default values
 */
void NvM_RestoreDefaults(void)
{
    nvmRamMirror_LeftLevel = nvmDefaultLeftLevel;
    nvmRamMirror_RightLevel = nvmDefaultRightLevel;
    nvmRamMirror_Preferences = nvmDefaultPreferences;
    
    /* Write defaults to NvM */
    NvM_WriteBlock(NVM_BLOCK_HEATSEAT_LEFT_LEVEL, &nvmRamMirror_LeftLevel);
    NvM_WriteBlock(NVM_BLOCK_HEATSEAT_RIGHT_LEVEL, &nvmRamMirror_RightLevel);
    NvM_WriteBlock(NVM_BLOCK_HEATSEAT_PREFERENCES, &nvmRamMirror_Preferences);
}
