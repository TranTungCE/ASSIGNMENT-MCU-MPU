/*
 * scheduler.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "scheduler.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];

static uint32_t SCH_count = 0;
static uint32_t SCH_taskID = 0;

void SCH_Init(void)
{
    SCH_count = 0;
    SCH_taskID = 0;

    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++)
    {
        SCH_tasks_G[i].pTask = NULL;
        SCH_tasks_G[i].Delay = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe = 0;
        SCH_tasks_G[i].TaskID = 0;
    }
}

uint32_t SCH_Add_Task(
    void (*pFunc)(void),
    uint32_t DELAY,
    uint32_t PERIOD
)
{
    if (SCH_count >= SCH_MAX_TASKS)
        return 0xFFFFFFFF;

    uint32_t i = 0;
    uint32_t delay = DELAY;

    while (i < SCH_count && delay >= SCH_tasks_G[i].Delay)
    {
        delay -= SCH_tasks_G[i].Delay;
        i++;
    }

    for (uint32_t j = SCH_count; j > i; j--)
    {
        SCH_tasks_G[j] = SCH_tasks_G[j - 1];
    }

    if (i < SCH_count)
    {
        SCH_tasks_G[i].Delay -= delay;
    }

    SCH_tasks_G[i].pTask = pFunc;
    SCH_tasks_G[i].Delay = delay;
    SCH_tasks_G[i].Period = PERIOD;
    SCH_tasks_G[i].RunMe = 0;
    SCH_tasks_G[i].TaskID = ++SCH_taskID;

    SCH_count++;

    return SCH_tasks_G[i].TaskID;
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    if (SCH_count == 0)
        return 0;

    for (uint32_t i = 0; i < SCH_count; i++)
    {
        if (SCH_tasks_G[i].TaskID == taskID)
        {
            if (i + 1 < SCH_count)
            {
                SCH_tasks_G[i + 1].Delay +=
                    SCH_tasks_G[i].Delay;
            }

            for (uint32_t j = i;
                 j < SCH_count - 1;
                 j++)
            {
                SCH_tasks_G[j] =
                    SCH_tasks_G[j + 1];
            }

            SCH_count--;

            return 1;
        }
    }

    return 0;
}

void SCH_Update(void)
{
    if (SCH_count == 0)
        return;

    if (SCH_tasks_G[0].Delay > 0)
    {
        SCH_tasks_G[0].Delay--;
    }

    if (SCH_tasks_G[0].Delay == 0)
    {
        SCH_tasks_G[0].RunMe = 1;
    }
}

void SCH_Dispatch_Tasks(void)
{
    if (SCH_count == 0)
        return;

    if (SCH_tasks_G[0].RunMe)
    {
        void (*task)(void) =
            SCH_tasks_G[0].pTask;

        uint32_t period =
            SCH_tasks_G[0].Period;

        uint32_t taskID =
            SCH_tasks_G[0].TaskID;

        SCH_Delete_Task(taskID);

        task();

        if (period > 0)
        {
            SCH_Add_Task(
                task,
                period,
                period
            );
        }
    }
}
