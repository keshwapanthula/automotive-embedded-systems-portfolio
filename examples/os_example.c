/**
 * @file os_example.c
 * @brief AUTOSAR OS Usage Example for S32K312
 * @details Demonstrates OS tasks, events, alarms, and resources
 * 
 * This example shows:
 * - Task creation and scheduling (3 tasks with different priorities)
 * - Event-based synchronization (Producer-Consumer pattern)
 * - Periodic alarms (10ms and 100ms tasks)
 * - Resource management (mutex for shared data)
 * - Real-time behavior (deterministic timing)
 * 
 * Compile: gcc -o os_example os_example.c Os.c -I../../autosar
 */

#include "Os.h"
#include <stdio.h>

/*==================================================================================================
*                                    GLOBAL DATA
==================================================================================================*/

/** Shared data protected by mutex */
static uint32 SharedCounter = 0;

/** Event flags for inter-task communication */
static volatile boolean DataReady = FALSE;

/*==================================================================================================
*                                    TASK DEFINITIONS
==================================================================================================*/

/**
 * @brief Task 1: High Priority Task (runs every 10ms via alarm)
 * @details Produces data and signals Task 2 via events
 */
void Task_HighPriority(void)
{
    static uint32 executionCount = 0;
    executionCount++;
    
    printf("[Task1] High priority task executing (count: %u)\n", (unsigned int)executionCount);
    
    /* Acquire resource (mutex) */
    StatusType status = Os_GetResource(0);
    if(status == E_OS_OK) {
        SharedCounter++;
        printf("[Task1] Incremented shared counter to %u\n", (unsigned int)SharedCounter);
        Os_ReleaseResource(0);
    }
    
    /* Signal Task 2 that data is ready */
    (void)Os_SetEvent(1, OS_EVENT_1);
    DataReady = TRUE;
    
    /* Terminate task */
    (void)Os_TerminateTask();
}

/**
 * @brief Task 2: Medium Priority Task (event-driven)
 * @details Waits for event from Task 1, processes data
 */
void Task_MediumPriority(void)
{
    printf("[Task2] Medium priority task started\n");
    
    /* Wait for event from Task 1 */
    printf("[Task2] Waiting for data ready event...\n");
    StatusType status = Os_WaitEvent(OS_EVENT_1);
    
    if(status == E_OS_OK) {
        printf("[Task2] Data ready event received!\n");
        
        /* Clear event */
        (void)Os_ClearEvent(OS_EVENT_1);
        
        /* Process data (acquire mutex) */
        status = Os_GetResource(0);
        if(status == E_OS_OK) {
            uint32 localCopy = SharedCounter;
            printf("[Task2] Processing data: SharedCounter = %u\n", (unsigned int)localCopy);
            Os_ReleaseResource(0);
        }
        
        DataReady = FALSE;
    }
    
    /* Terminate task */
    (void)Os_TerminateTask();
}

/**
 * @brief Task 3: Low Priority Task (runs every 100ms via alarm)
 * @details Background monitoring and statistics
 */
void Task_LowPriority(void)
{
    static uint32 executionCount = 0;
    executionCount++;
    
    printf("[Task3] Low priority task executing (count: %u)\n", (unsigned int)executionCount);
    
    /* Read system tick */
    TickType tick = Os_GetTickCount();
    printf("[Task3] System tick: %u ms\n", (unsigned int)tick);
    
    /* Read shared data (with mutex) */
    StatusType status = Os_GetResource(0);
    if(status == E_OS_OK) {
        printf("[Task3] SharedCounter: %u\n", (unsigned int)SharedCounter);
        Os_ReleaseResource(0);
    }
    
    /* Terminate task */
    (void)Os_TerminateTask();
}

/**
 * @brief Task 4: Idle Task (runs when no other tasks are ready)
 */
void Task_Idle(void)
{
    static uint32 idleCount = 0;
    
    if((idleCount % 1000000) == 0) {
        printf("[Idle] Idle task running (count: %u)\n", (unsigned int)(idleCount / 1000000));
    }
    
    idleCount++;
}

/*==================================================================================================
*                                    ALARM CALLBACKS
==================================================================================================*/

/**
 * @brief Alarm callback for 10ms periodic task
 * @details Activates high priority task every 10ms
 */
void Alarm_10ms_Callback(void)
{
    /* Activate Task 1 (high priority) */
    (void)Os_ActivateTask(0);
}

/**
 * @brief Alarm callback for 100ms periodic task
 * @details Activates low priority task every 100ms
 */
void Alarm_100ms_Callback(void)
{
    /* Activate Task 3 (low priority) */
    (void)Os_ActivateTask(2);
}

/*==================================================================================================
*                                    OS CONFIGURATION
==================================================================================================*/

/** Task configurations */
static const Os_TaskConfigType TaskConfigs[] = {
    /* Task 0: High Priority (10ms) */
    {
        .TaskFunction = Task_HighPriority,
        .Priority = OS_PRIORITY_HIGH,
        .StackSize = 1024,
        .Autostart = FALSE,  /* Started by alarm */
        .EventMask = OS_EVENT_NONE,
        .TaskName = "Task_HighPriority"
    },
    /* Task 1: Medium Priority (event-driven) */
    {
        .TaskFunction = Task_MediumPriority,
        .Priority = OS_PRIORITY_MEDIUM,
        .StackSize = 1024,
        .Autostart = TRUE,  /* Auto-start and wait for events */
        .EventMask = OS_EVENT_1 | OS_EVENT_2,
        .TaskName = "Task_MediumPriority"
    },
    /* Task 2: Low Priority (100ms) */
    {
        .TaskFunction = Task_LowPriority,
        .Priority = OS_PRIORITY_LOW,
        .StackSize = 1024,
        .Autostart = FALSE,  /* Started by alarm */
        .EventMask = OS_EVENT_NONE,
        .TaskName = "Task_LowPriority"
    },
    /* Task 3: Idle Task */
    {
        .TaskFunction = Task_Idle,
        .Priority = OS_PRIORITY_IDLE,
        .StackSize = 512,
        .Autostart = TRUE,
        .EventMask = OS_EVENT_NONE,
        .TaskName = "Task_Idle"
    }
};

/** Alarm configurations */
static const Os_AlarmConfigType AlarmConfigs[] = {
    /* Alarm 0: 10ms periodic */
    {
        .Callback = Alarm_10ms_Callback,
        .TaskId = 0xFF,  /* Use callback instead of task activation */
        .Event = OS_EVENT_NONE,
        .Autostart = TRUE,
        .InitialTicks = 10,  /* 10ms */
        .CycleTicks = 10     /* 10ms cycle */
    },
    /* Alarm 1: 100ms periodic */
    {
        .Callback = Alarm_100ms_Callback,
        .TaskId = 0xFF,
        .Event = OS_EVENT_NONE,
        .Autostart = TRUE,
        .InitialTicks = 100,  /* 100ms */
        .CycleTicks = 100     /* 100ms cycle */
    }
};

/** OS configuration */
static const Os_ConfigType OsConfig = {
    .Tasks = TaskConfigs,
    .TaskCount = 4,
    .Alarms = AlarmConfigs,
    .AlarmCount = 2,
    .ResourceCount = 1  /* One mutex for shared data */
};

/*==================================================================================================
*                                    OS HOOK FUNCTIONS
==================================================================================================*/

void Os_StartupHook(void)
{
    printf("\n========================================\n");
    printf("AUTOSAR OS Starting on S32K312\n");
    printf("========================================\n");
    printf("Tasks: %u\n", OsConfig.TaskCount);
    printf("Alarms: %u\n", OsConfig.AlarmCount);
    printf("Resources: %u\n", OsConfig.ResourceCount);
    printf("System Tick: %u ms\n", OS_SYSTEM_TIMER_MS);
    printf("========================================\n\n");
}

void Os_ShutdownHook(StatusType Error)
{
    printf("\n========================================\n");
    printf("AUTOSAR OS Shutdown (Error: %u)\n", Error);
    printf("========================================\n\n");
}

void Os_ErrorHook(StatusType Error)
{
    printf("[ERROR] OS Error occurred: %u\n", Error);
}

void Os_PreTaskHook(TaskType TaskId)
{
    /* Called before task activation (optional) */
    (void)TaskId;
}

void Os_PostTaskHook(TaskType TaskId)
{
    /* Called after task termination (optional) */
    (void)TaskId;
}

/*==================================================================================================
*                                    MAIN FUNCTION
==================================================================================================*/

/**
 * @brief Main entry point
 * @details Initializes OS and starts scheduler
 */
int main(void)
{
    printf("Initializing AUTOSAR OS...\n\n");
    
    /* Initialize OS */
    Os_Init(&OsConfig);
    
    printf("Starting OS scheduler (this will run forever)...\n\n");
    
    /* Start OS (never returns) */
    Os_Start();
    
    /* Should never reach here */
    return 0;
}

/*==================================================================================================
*                                    SIMULATION HELPERS
==================================================================================================*/

/**
 * @brief Simulate system tick (call from timer ISR on real hardware)
 * @note On real S32K312, this would be called from SysTick_Handler()
 */
void SysTick_Handler(void)
{
    Os_SystemTickHandler();
}

/*
 * Expected Output:
 * 
 * ========================================
 * AUTOSAR OS Starting on S32K312
 * ========================================
 * Tasks: 4
 * Alarms: 2
 * Resources: 1
 * System Tick: 1 ms
 * ========================================
 * 
 * [Task2] Medium priority task started
 * [Task2] Waiting for data ready event...
 * [Task1] High priority task executing (count: 1)
 * [Task1] Incremented shared counter to 1
 * [Task2] Data ready event received!
 * [Task2] Processing data: SharedCounter = 1
 * [Task1] High priority task executing (count: 2)
 * [Task1] Incremented shared counter to 2
 * [Task2] Data ready event received!
 * [Task2] Processing data: SharedCounter = 2
 * [Task3] Low priority task executing (count: 1)
 * [Task3] System tick: 100 ms
 * [Task3] SharedCounter: 2
 * [Idle] Idle task running (count: 1)
 * ...
 */
