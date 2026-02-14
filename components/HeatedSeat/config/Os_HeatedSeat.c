/**
 * @file Os_HeatedSeat.c
 * @brief OS Task Implementation for Heated Seat Component
 * @details Implements OSEK/AUTOSAR OS tasks and alarms
 * 
 * Task Configuration:
 * - Task_HeatedSeat_10ms: Main control task (Priority 10)
 * - Task_HeatedSeat_100ms: LED update task (Priority 5)
 */

#include "Os.h"
#include "Rte_HeatedSeat.h"
#include "HeatedSeat.h"

/* Task period definitions (in OS ticks, 1 tick = 1ms) */
#define OS_TASK_PERIOD_10MS     10U
#define OS_TASK_PERIOD_100MS    100U

/* Task execution counters for monitoring */
static uint32 task10msCounter = 0U;
static uint32 task100msCounter = 0U;

/**
 * @brief Main heated seat control task - 10ms cyclic
 * @details Executes switch reading and heating control runnables
 */
TASK(Task_HeatedSeat_10ms)
{
    task10msCounter++;
    
    /* Read seat switch positions */
    Rte_Runnable_seatswitchLeft();
    Rte_Runnable_SeatSwitchRight();
    
    /* Execute heating control logic */
    Rte_Runnable_HeatingElementLeftOp();
    Rte_Runnable_HeatingElementRightOp();
    
    TerminateTask();
}

/**
 * @brief LED update task - 100ms cyclic
 * @details Updates LED display for user feedback
 */
TASK(Task_HeatedSeat_100ms)
{
    task100msCounter++;
    
    /* Update LED displays */
    Rte_Runnable_DialLedLeft();
    Rte_Runnable_DialLedRight();
    
    TerminateTask();
}

/**
 * @brief Alarm callback for 10ms task
 * @details Triggered by OS counter every 10ms
 */
ALARMCALLBACK(Alarm_HeatedSeat_10ms_Callback)
{
    ActivateTask(Task_HeatedSeat_10ms);
}

/**
 * @brief Alarm callback for 100ms task
 * @details Triggered by OS counter every 100ms
 */
ALARMCALLBACK(Alarm_HeatedSeat_100ms_Callback)
{
    ActivateTask(Task_HeatedSeat_100ms);
}

/**
 * @brief Get 10ms task execution count
 * @return Number of times 10ms task has executed
 */
uint32 Os_GetTask10msCount(void)
{
    return task10msCounter;
}

/**
 * @brief Get 100ms task execution count
 * @return Number of times 100ms task has executed
 */
uint32 Os_GetTask100msCount(void)
{
    return task100msCounter;
}

/**
 * @brief Reset task execution counters
 */
void Os_ResetTaskCounters(void)
{
    task10msCounter = 0U;
    task100msCounter = 0U;
}
