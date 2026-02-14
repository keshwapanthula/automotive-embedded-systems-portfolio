/**
 * @file Os_HeatedSeat.h
 * @brief OS Task Header for Heated Seat Component
 */

#ifndef OS_HEATEDSEAT_H
#define OS_HEATEDSEAT_H

#include "Std_Types.h"

/* Task IDs */
#define TASK_ID_HEATEDSEAT_10MS     0U
#define TASK_ID_HEATEDSEAT_100MS    1U

/* Alarm IDs */
#define ALARM_ID_HEATEDSEAT_10MS    0U
#define ALARM_ID_HEATEDSEAT_100MS   1U

/**
 * @brief Get 10ms task execution count
 * @return Number of times 10ms task has executed
 */
uint32 Os_GetTask10msCount(void);

/**
 * @brief Get 100ms task execution count
 * @return Number of times 100ms task has executed
 */
uint32 Os_GetTask100msCount(void);

/**
 * @brief Reset task execution counters
 */
void Os_ResetTaskCounters(void);

#endif /* OS_HEATEDSEAT_H */
