/**
 * @file Os.c
 * @brief AUTOSAR OS Implementation for S32K312 (Cortex-M7)
 * @details Simplified AUTOSAR OS with task scheduling, events, alarms, resources
 * 
 * Scheduling: Preemptive priority-based scheduling
 * Context Switch: Using PendSV exception (Cortex-M7)
 * System Timer: SysTick @ 1ms
 * 
 * Interview Topics Covered:
 * - RTOS internals (task scheduling, context switching)
 * - Priority inversion prevention (Priority Ceiling Protocol)
 * - Interrupt handling and critical sections
 * - Real-time constraints and determinism
 */

#include "Os.h"
#include <string.h>

/*==================================================================================================
*                                    INTERNAL DATA STRUCTURES
==================================================================================================*/

/** OS Internal State */
static struct {
    const Os_ConfigType* Config;                            /**< OS configuration */
    Os_TaskControlBlockType TaskTable[OS_MAX_TASKS];        /**< Task control blocks */
    Os_AlarmControlBlockType AlarmTable[OS_MAX_ALARMS];     /**< Alarm control blocks */
    Os_ResourceControlBlockType ResourceTable[OS_MAX_RESOURCES]; /**< Resource control blocks */
    TaskType CurrentTask;                                   /**< Currently running task */
    TaskType HighestReadyTask;                              /**< Highest priority ready task */
    TickType SystemTick;                                    /**< System tick counter */
    boolean Running;                                        /**< TRUE if OS is running */
    boolean SchedulerSuspended;                             /**< TRUE if scheduler is locked */
    uint32 InterruptNestingLevel;                           /**< Interrupt nesting depth */
} Os_InternalState = {
    .Config = NULL,
    .CurrentTask = 0xFF,
    .HighestReadyTask = 0xFF,
    .SystemTick = 0,
    .Running = FALSE,
    .SchedulerSuspended = FALSE,
    .InterruptNestingLevel = 0
};

/*==================================================================================================
*                                    INTERNAL FUNCTION PROTOTYPES
==================================================================================================*/

static void Os_SelectNextTask(void);
static void Os_ContextSwitch(void);
static void Os_ProcessAlarms(void);
static void Os_IdleTaskFunction(void);

/*==================================================================================================
*                                    OS INITIALIZATION
==================================================================================================*/

void Os_Init(const Os_ConfigType* Config)
{
    /* Store configuration */
    Os_InternalState.Config = Config;
    Os_InternalState.Running = FALSE;
    Os_InternalState.SystemTick = 0;
    Os_InternalState.CurrentTask = 0xFF;
    Os_InternalState.InterruptNestingLevel = 0;
    
    /* Initialize task control blocks */
    for(uint8 i = 0; i < OS_MAX_TASKS; i++) {
        Os_InternalState.TaskTable[i].State = OS_TASK_STATE_SUSPENDED;
        Os_InternalState.TaskTable[i].Priority = OS_PRIORITY_IDLE;
        Os_InternalState.TaskTable[i].EventsSet = OS_EVENT_NONE;
        Os_InternalState.TaskTable[i].EventsWaiting = OS_EVENT_NONE;
        Os_InternalState.TaskTable[i].ActivationCount = 0;
        Os_InternalState.TaskTable[i].StackPointer = 0;
        Os_InternalState.TaskTable[i].ResourcesHeld = 0xFF;
    }
    
    /* Copy configured task priorities */
    for(uint8 i = 0; i < Config->TaskCount; i++) {
        Os_InternalState.TaskTable[i].Priority = Config->Tasks[i].Priority;
    }
    
    /* Initialize alarm control blocks */
    for(uint8 i = 0; i < OS_MAX_ALARMS; i++) {
        Os_InternalState.AlarmTable[i].Active = FALSE;
        Os_InternalState.AlarmTable[i].ExpiryTick = 0;
        Os_InternalState.AlarmTable[i].CycleTicks = 0;
        Os_InternalState.AlarmTable[i].Callback = NULL;
        Os_InternalState.AlarmTable[i].TaskId = 0xFF;
        Os_InternalState.AlarmTable[i].Event = OS_EVENT_NONE;
    }
    
    /* Initialize resource control blocks */
    for(uint8 i = 0; i < OS_MAX_RESOURCES; i++) {
        Os_InternalState.ResourceTable[i].Locked = FALSE;
        Os_InternalState.ResourceTable[i].Owner = 0xFF;
        Os_InternalState.ResourceTable[i].SavedPriority = 0;
    }
    
    /* Auto-start configured tasks */
    for(uint8 i = 0; i < Config->TaskCount; i++) {
        if(Config->Tasks[i].Autostart == TRUE) {
            (void)Os_ActivateTask((TaskType)i);
        }
    }
    
    /* Auto-start configured alarms */
    for(uint8 i = 0; i < Config->AlarmCount; i++) {
        if(Config->Alarms[i].Autostart == TRUE) {
            (void)Os_SetRelAlarm((AlarmType)i, 
                                Config->Alarms[i].InitialTicks,
                                Config->Alarms[i].CycleTicks);
        }
    }
}

void Os_Start(void)
{
    /* Call startup hook (user-defined) */
    Os_StartupHook();
    
    /* Configure SysTick timer for 1ms interrupts (assuming 160MHz CPU) */
    /* SysTick = 160,000,000 Hz / 1000 = 160,000 ticks per millisecond */
    /* Note: On real hardware, use actual system clock frequency */
    #if 0  /* Actual hardware code (commented for PC build) */
    SysTick->LOAD = (160000U - 1U);  /* 1ms @ 160MHz */
    SysTick->VAL = 0;
    SysTick->CTRL = 0x07;  /* Enable, interrupt, use processor clock */
    #endif
    
    /* Set PendSV to lowest priority for context switching */
    /* PendSV is triggered after returning from interrupts */
    #if 0  /* Actual hardware code */
    NVIC_SetPriority(PendSV_IRQn, 0xFF);
    #endif
    
    /* Mark OS as running */
    Os_InternalState.Running = TRUE;
    
    /* Select first task */
    Os_SelectNextTask();
    
    /* Start scheduler (jump to first task) */
    /* In real implementation, this would restore task context and jump */
    /* For PC simulation, we'll call tasks directly */
    while(Os_InternalState.Running) {
        if(Os_InternalState.CurrentTask != 0xFF) {
            TaskType taskId = Os_InternalState.CurrentTask;
            const Os_TaskConfigType* taskCfg = &Os_InternalState.Config->Tasks[taskId];
            
            /* Call task function */
            taskCfg->TaskFunction();
            
            /* If task returns, terminate it */
            (void)Os_TerminateTask();
        } else {
            /* Run idle task */
            Os_IdleTaskFunction();
        }
    }
    
    /* Should never reach here */
    Os_Shutdown(E_OS_OK);
}

void Os_Shutdown(StatusType Error)
{
    /* Disable interrupts */
    Os_DisableAllInterrupts();
    
    /* Mark OS as not running */
    Os_InternalState.Running = FALSE;
    
    /* Call shutdown hook (user-defined) */
    Os_ShutdownHook(Error);
    
    /* Halt CPU */
    while(1) {
        /* Infinite loop */
        __asm volatile ("nop");
    }
}

/*==================================================================================================
*                                    TASK MANAGEMENT
==================================================================================================*/

StatusType Os_ActivateTask(TaskType TaskId)
{
    /* Validate task ID */
    if(TaskId >= Os_InternalState.Config->TaskCount) {
        Os_ErrorHook(E_OS_ID);
        return E_OS_ID;
    }
    
    /* Enter critical section */
    Os_SuspendAllInterrupts();
    
    /* Check if task is already ready or running */
    if(Os_InternalState.TaskTable[TaskId].State == OS_TASK_STATE_READY ||
       Os_InternalState.TaskTable[TaskId].State == OS_TASK_STATE_RUNNING) {
        /* Task already active, increment activation count */
        Os_InternalState.TaskTable[TaskId].ActivationCount++;
    } else {
        /* Activate task */
        Os_InternalState.TaskTable[TaskId].State = OS_TASK_STATE_READY;
        Os_InternalState.TaskTable[TaskId].ActivationCount = 1;
        
        /* Clear events */
        Os_InternalState.TaskTable[TaskId].EventsSet = OS_EVENT_NONE;
        Os_InternalState.TaskTable[TaskId].EventsWaiting = OS_EVENT_NONE;
    }
    
    /* Trigger scheduler */
    Os_SelectNextTask();
    
    /* Exit critical section */
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

StatusType Os_TerminateTask(void)
{
    TaskType taskId = Os_InternalState.CurrentTask;
    
    if(taskId == 0xFF) {
        Os_ErrorHook(E_OS_CALLEVEL);
        return E_OS_CALLEVEL;
    }
    
    /* Enter critical section */
    Os_SuspendAllInterrupts();
    
    /* Check if task has multiple activations */
    if(Os_InternalState.TaskTable[taskId].ActivationCount > 1) {
        Os_InternalState.TaskTable[taskId].ActivationCount--;
        /* Task remains ready for next activation */
    } else {
        /* No more activations, suspend task */
        Os_InternalState.TaskTable[taskId].State = OS_TASK_STATE_SUSPENDED;
        Os_InternalState.TaskTable[taskId].ActivationCount = 0;
    }
    
    /* Call post-task hook */
    Os_PostTaskHook(taskId);
    
    /* Select next task */
    Os_SelectNextTask();
    
    /* Exit critical section */
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

StatusType Os_Schedule(void)
{
    /* Trigger scheduler (task yields CPU voluntarily) */
    Os_SelectNextTask();
    
    return E_OS_OK;
}

StatusType Os_GetTaskID(TaskType* TaskId)
{
    if(TaskId == NULL) {
        return E_OS_VALUE;
    }
    
    *TaskId = Os_InternalState.CurrentTask;
    return E_OS_OK;
}

StatusType Os_GetTaskState(TaskType TaskId, TaskStateType* State)
{
    if(TaskId >= Os_InternalState.Config->TaskCount) {
        return E_OS_ID;
    }
    
    if(State == NULL) {
        return E_OS_VALUE;
    }
    
    *State = Os_InternalState.TaskTable[TaskId].State;
    return E_OS_OK;
}

/*==================================================================================================
*                                    EVENT MANAGEMENT
==================================================================================================*/

StatusType Os_SetEvent(TaskType TaskId, EventMaskType Mask)
{
    if(TaskId >= Os_InternalState.Config->TaskCount) {
        return E_OS_ID;
    }
    
    Os_SuspendAllInterrupts();
    
    /* Set events */
    Os_InternalState.TaskTable[TaskId].EventsSet |= Mask;
    
    /* If task is waiting for these events, wake it up */
    if(Os_InternalState.TaskTable[TaskId].State == OS_TASK_STATE_WAITING) {
        EventMaskType waitingFor = Os_InternalState.TaskTable[TaskId].EventsWaiting;
        if((Os_InternalState.TaskTable[TaskId].EventsSet & waitingFor) != 0) {
            /* Events satisfied, make task ready */
            Os_InternalState.TaskTable[TaskId].State = OS_TASK_STATE_READY;
            Os_InternalState.TaskTable[TaskId].EventsWaiting = OS_EVENT_NONE;
            
            /* Trigger scheduler */
            Os_SelectNextTask();
        }
    }
    
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

StatusType Os_ClearEvent(EventMaskType Mask)
{
    TaskType taskId = Os_InternalState.CurrentTask;
    
    if(taskId == 0xFF) {
        return E_OS_CALLEVEL;
    }
    
    Os_SuspendAllInterrupts();
    Os_InternalState.TaskTable[taskId].EventsSet &= ~Mask;
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

StatusType Os_GetEvent(EventMaskType* Mask)
{
    TaskType taskId = Os_InternalState.CurrentTask;
    
    if(taskId == 0xFF) {
        return E_OS_CALLEVEL;
    }
    
    if(Mask == NULL) {
        return E_OS_VALUE;
    }
    
    *Mask = Os_InternalState.TaskTable[taskId].EventsSet;
    
    return E_OS_OK;
}

StatusType Os_WaitEvent(EventMaskType Mask)
{
    TaskType taskId = Os_InternalState.CurrentTask;
    
    if(taskId == 0xFF) {
        return E_OS_CALLEVEL;
    }
    
    Os_SuspendAllInterrupts();
    
    /* Check if events are already set */
    if((Os_InternalState.TaskTable[taskId].EventsSet & Mask) != 0) {
        /* Events already available, return immediately */
        Os_ResumeAllInterrupts();
        return E_OS_OK;
    }
    
    /* Events not available, block task */
    Os_InternalState.TaskTable[taskId].State = OS_TASK_STATE_WAITING;
    Os_InternalState.TaskTable[taskId].EventsWaiting = Mask;
    
    /* Select next task */
    Os_SelectNextTask();
    
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

/*==================================================================================================
*                                    ALARM MANAGEMENT
==================================================================================================*/

StatusType Os_SetRelAlarm(AlarmType AlarmId, TickType Increment, TickType Cycle)
{
    if(AlarmId >= Os_InternalState.Config->AlarmCount) {
        return E_OS_ID;
    }
    
    if(Increment == 0) {
        return E_OS_VALUE;
    }
    
    Os_SuspendAllInterrupts();
    
    /* Set alarm */
    Os_InternalState.AlarmTable[AlarmId].Active = TRUE;
    Os_InternalState.AlarmTable[AlarmId].ExpiryTick = Os_InternalState.SystemTick + Increment;
    Os_InternalState.AlarmTable[AlarmId].CycleTicks = Cycle;
    
    /* Copy callback and task info from configuration */
    const Os_AlarmConfigType* alarmCfg = &Os_InternalState.Config->Alarms[AlarmId];
    Os_InternalState.AlarmTable[AlarmId].Callback = alarmCfg->Callback;
    Os_InternalState.AlarmTable[AlarmId].TaskId = alarmCfg->TaskId;
    Os_InternalState.AlarmTable[AlarmId].Event = alarmCfg->Event;
    
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

StatusType Os_SetAbsAlarm(AlarmType AlarmId, TickType Start, TickType Cycle)
{
    if(AlarmId >= Os_InternalState.Config->AlarmCount) {
        return E_OS_ID;
    }
    
    Os_SuspendAllInterrupts();
    
    Os_InternalState.AlarmTable[AlarmId].Active = TRUE;
    Os_InternalState.AlarmTable[AlarmId].ExpiryTick = Start;
    Os_InternalState.AlarmTable[AlarmId].CycleTicks = Cycle;
    
    const Os_AlarmConfigType* alarmCfg = &Os_InternalState.Config->Alarms[AlarmId];
    Os_InternalState.AlarmTable[AlarmId].Callback = alarmCfg->Callback;
    Os_InternalState.AlarmTable[AlarmId].TaskId = alarmCfg->TaskId;
    Os_InternalState.AlarmTable[AlarmId].Event = alarmCfg->Event;
    
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

StatusType Os_CancelAlarm(AlarmType AlarmId)
{
    if(AlarmId >= Os_InternalState.Config->AlarmCount) {
        return E_OS_ID;
    }
    
    Os_SuspendAllInterrupts();
    Os_InternalState.AlarmTable[AlarmId].Active = FALSE;
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

StatusType Os_GetAlarm(AlarmType AlarmId, TickType* Tick)
{
    if(AlarmId >= Os_InternalState.Config->AlarmCount) {
        return E_OS_ID;
    }
    
    if(Tick == NULL) {
        return E_OS_VALUE;
    }
    
    if(Os_InternalState.AlarmTable[AlarmId].Active == FALSE) {
        return E_OS_NOFUNC;
    }
    
    /* Calculate remaining ticks */
    TickType expiryTick = Os_InternalState.AlarmTable[AlarmId].ExpiryTick;
    TickType currentTick = Os_InternalState.SystemTick;
    
    if(expiryTick >= currentTick) {
        *Tick = expiryTick - currentTick;
    } else {
        /* Handle tick wrap-around */
        *Tick = (0xFFFFFFFFUL - currentTick) + expiryTick + 1;
    }
    
    return E_OS_OK;
}

/*==================================================================================================
*                                    RESOURCE MANAGEMENT
==================================================================================================*/

StatusType Os_GetResource(ResourceType ResId)
{
    if(ResId >= Os_InternalState.Config->ResourceCount) {
        return E_OS_ID;
    }
    
    TaskType taskId = Os_InternalState.CurrentTask;
    if(taskId == 0xFF) {
        return E_OS_CALLEVEL;
    }
    
    Os_SuspendAllInterrupts();
    
    /* Check if resource is already locked */
    if(Os_InternalState.ResourceTable[ResId].Locked == TRUE) {
        /* Resource already taken */
        Os_ResumeAllInterrupts();
        return E_OS_ACCESS;
    }
    
    /* Lock resource */
    Os_InternalState.ResourceTable[ResId].Locked = TRUE;
    Os_InternalState.ResourceTable[ResId].Owner = taskId;
    
    /* Save current priority and raise to ceiling priority (prevent priority inversion) */
    Os_InternalState.ResourceTable[ResId].SavedPriority = 
        Os_InternalState.TaskTable[taskId].Priority;
    Os_InternalState.TaskTable[taskId].Priority = OS_PRIORITY_CRITICAL;
    
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

StatusType Os_ReleaseResource(ResourceType ResId)
{
    if(ResId >= Os_InternalState.Config->ResourceCount) {
        return E_OS_ID;
    }
    
    TaskType taskId = Os_InternalState.CurrentTask;
    if(taskId == 0xFF) {
        return E_OS_CALLEVEL;
    }
    
    Os_SuspendAllInterrupts();
    
    /* Check if task owns this resource */
    if(Os_InternalState.ResourceTable[ResId].Owner != taskId) {
        Os_ResumeAllInterrupts();
        return E_OS_NOFUNC;
    }
    
    /* Unlock resource */
    Os_InternalState.ResourceTable[ResId].Locked = FALSE;
    Os_InternalState.ResourceTable[ResId].Owner = 0xFF;
    
    /* Restore original priority */
    Os_InternalState.TaskTable[taskId].Priority = 
        Os_InternalState.ResourceTable[ResId].SavedPriority;
    
    /* Trigger scheduler (lower priority task may be preempted) */
    Os_SelectNextTask();
    
    Os_ResumeAllInterrupts();
    
    return E_OS_OK;
}

/*==================================================================================================
*                                    INTERRUPT MANAGEMENT
==================================================================================================*/

void Os_SuspendAllInterrupts(void)
{
    /* Disable global interrupts using PRIMASK */
    __asm volatile ("cpsid i" ::: "memory");
}

void Os_ResumeAllInterrupts(void)
{
    /* Enable global interrupts using PRIMASK */
    __asm volatile ("cpsie i" ::: "memory");
}

void Os_SuspendOSInterrupts(void)
{
    /* Disable interrupts with priority >= BASEPRI threshold */
    /* For simplicity, use same as SuspendAllInterrupts */
    Os_SuspendAllInterrupts();
}

void Os_ResumeOSInterrupts(void)
{
    Os_ResumeAllInterrupts();
}

void Os_DisableAllInterrupts(void)
{
    Os_SuspendAllInterrupts();
}

void Os_EnableAllInterrupts(void)
{
    Os_ResumeAllInterrupts();
}

/*==================================================================================================
*                                    TIME MANAGEMENT
==================================================================================================*/

TickType Os_GetTickCount(void)
{
    return Os_InternalState.SystemTick;
}

void Os_SystemTickHandler(void)
{
    /* Increment system tick */
    Os_InternalState.SystemTick++;
    
    /* Process alarms */
    Os_ProcessAlarms();
    
    /* Trigger scheduler */
    Os_SelectNextTask();
}

/*==================================================================================================
*                                    INTERNAL FUNCTIONS
==================================================================================================*/

static void Os_SelectNextTask(void)
{
    if(Os_InternalState.SchedulerSuspended == TRUE) {
        return;  /* Scheduler is locked */
    }
    
    /* Find highest priority ready task */
    TaskType highestTask = 0xFF;
    uint8 highestPriority = 0;
    
    for(uint8 i = 0; i < Os_InternalState.Config->TaskCount; i++) {
        if(Os_InternalState.TaskTable[i].State == OS_TASK_STATE_READY) {
            if(Os_InternalState.TaskTable[i].Priority > highestPriority) {
                highestPriority = Os_InternalState.TaskTable[i].Priority;
                highestTask = i;
            }
        }
    }
    
    /* Check if context switch is needed */
    if(highestTask != Os_InternalState.CurrentTask) {
        /* Save old task */
        TaskType oldTask = Os_InternalState.CurrentTask;
        
        /* Switch to new task */
        if(oldTask != 0xFF && Os_InternalState.TaskTable[oldTask].State == OS_TASK_STATE_RUNNING) {
            Os_InternalState.TaskTable[oldTask].State = OS_TASK_STATE_READY;
        }
        
        if(highestTask != 0xFF) {
            Os_InternalState.CurrentTask = highestTask;
            Os_InternalState.TaskTable[highestTask].State = OS_TASK_STATE_RUNNING;
            
            /* Call pre-task hook */
            Os_PreTaskHook(highestTask);
        } else {
            Os_InternalState.CurrentTask = 0xFF;  /* Idle */
        }
        
        /* On real hardware, trigger PendSV for context switch */
        /* SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk; */
    }
}

static void Os_ProcessAlarms(void)
{
    TickType currentTick = Os_InternalState.SystemTick;
    
    for(uint8 i = 0; i < Os_InternalState.Config->AlarmCount; i++) {
        if(Os_InternalState.AlarmTable[i].Active == TRUE) {
            if(currentTick >= Os_InternalState.AlarmTable[i].ExpiryTick) {
                /* Alarm expired */
                
                /* Call callback if configured */
                if(Os_InternalState.AlarmTable[i].Callback != NULL) {
                    Os_InternalState.AlarmTable[i].Callback();
                }
                
                /* Activate task if configured */
                if(Os_InternalState.AlarmTable[i].TaskId != 0xFF) {
                    if(Os_InternalState.AlarmTable[i].Event != OS_EVENT_NONE) {
                        /* Set event for task */
                        (void)Os_SetEvent(Os_InternalState.AlarmTable[i].TaskId, 
                                        Os_InternalState.AlarmTable[i].Event);
                    } else {
                        /* Activate task */
                        (void)Os_ActivateTask(Os_InternalState.AlarmTable[i].TaskId);
                    }
                }
                
                /* Check if cyclic alarm */
                if(Os_InternalState.AlarmTable[i].CycleTicks > 0) {
                    /* Re-arm alarm */
                    Os_InternalState.AlarmTable[i].ExpiryTick = 
                        currentTick + Os_InternalState.AlarmTable[i].CycleTicks;
                } else {
                    /* One-shot alarm, deactivate */
                    Os_InternalState.AlarmTable[i].Active = FALSE;
                }
            }
        }
    }
}

static void Os_IdleTaskFunction(void)
{
    /* Idle task - runs when no other tasks are ready */
    /* Enter low-power mode or perform background tasks */
    __asm volatile ("nop");
}

void Os_Scheduler(void)
{
    Os_SelectNextTask();
}

void Os_IdleTask(void)
{
    while(1) {
        Os_IdleTaskFunction();
    }
}
