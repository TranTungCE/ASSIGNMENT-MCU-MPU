/*
 * scheduler.c
 *
 *  Created on: Nov 27, 2026
 *      Author: LAPTOP
 */


#include "scheduler.h"

typedef struct Task {
    TaskFunction pTask;
    uint32_t delay;
    uint32_t period;
    int taskID;
    uint8_t active;
    struct Task *next;
} Task;

static Task taskPool[SCH_MAX_TASKS];
static Task *taskHead = NULL;
static int nextTaskID = 0;

static uint32_t Enter_Critical(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static void Exit_Critical(uint32_t primask)
{
    if (primask == 0U)
    {
        __enable_irq();
    }
}

static Task *Allocate_Task(void)
{
    for (int i = 0; i < SCH_MAX_TASKS; i++)
    {
        if (taskPool[i].active == 0)
        {
            taskPool[i].active = 1;
            taskPool[i].next = NULL;
            return &taskPool[i];
        }
    }

    return NULL;
}

static void Release_Task(Task *task)
{
    task->active = 0;
    task->pTask = NULL;
    task->next = NULL;
}

static void Insert_Task(Task *task)
{
    uint32_t remaining = task->delay;

    Task *prev = NULL;
    Task *curr = taskHead;

    while (curr != NULL && remaining >= curr->delay)
    {
        remaining -= curr->delay;
        prev = curr;
        curr = curr->next;
    }

    task->delay = remaining;
    task->next = curr;

    if (curr != NULL)
    {
        curr->delay -= remaining;
    }

    if (prev == NULL)
    {
        taskHead = task;
    }
    else
    {
        prev->next = task;
    }
}

void SCH_Init(void)
{
    uint32_t primask = Enter_Critical();

    taskHead = NULL;
    nextTaskID = 0;

    for (int i = 0; i < SCH_MAX_TASKS; i++)
    {
        taskPool[i].active = 0;
        taskPool[i].next = NULL;
        taskPool[i].pTask = NULL;
    }

    Exit_Critical(primask);
}

int SCH_Add_Task(TaskFunction pTask,
                 uint32_t delay,
                 uint32_t period)
{
    if (pTask == NULL)
    {
        return -1;
    }

    uint32_t primask = Enter_Critical();

    Task *task = Allocate_Task();

    if (task == NULL)
    {
        Exit_Critical(primask);
        return -1;
    }

    task->pTask = pTask;
    task->delay = delay;
    task->period = period;
    task->taskID = nextTaskID++;

    int id = task->taskID;

    Insert_Task(task);

    Exit_Critical(primask);

    return id;
}

void SCH_Delete_Task(int taskID)
{
    uint32_t primask = Enter_Critical();

    Task *prev = NULL;
    Task *curr = taskHead;

    while (curr != NULL)
    {
        if (curr->taskID == taskID)
        {
            if (curr->next != NULL)
            {
                curr->next->delay += curr->delay;
            }

            if (prev == NULL)
            {
                taskHead = curr->next;
            }
            else
            {
                prev->next = curr->next;
            }

            Release_Task(curr);
            break;
        }

        prev = curr;
        curr = curr->next;
    }

    Exit_Critical(primask);
}

void SCH_Update(void)
{
    if (taskHead != NULL && taskHead->delay > 0)
    {
        taskHead->delay--;
    }
}

void SCH_Dispatch_Tasks(void)
{
    while (1)
    {
        uint32_t primask = Enter_Critical();

        Task *task = taskHead;

        if (task == NULL || task->delay > 0)
        {
            Exit_Critical(primask);
            break;
        }

        taskHead = task->next;

        TaskFunction callback = task->pTask;
        uint32_t period = task->period;

        if (period > 0)
        {
            task->delay = period;
            task->next = NULL;
            Insert_Task(task);
        }
        else
        {
            Release_Task(task);
        }

        Exit_Critical(primask);

        if (callback != NULL)
        {
            callback();
        }
    }
}

