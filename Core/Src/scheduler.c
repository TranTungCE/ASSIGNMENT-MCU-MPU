/*
 * scheduler.c
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */


#include "scheduler.h"

#define NULL_INDEX  (-1)

typedef enum {
    TASK_FREE = 0,
    TASK_SCHEDULED,
    TASK_READY,
    TASK_RUNNING
} TaskState_t;

typedef struct {
    SCH_Task_t function;
    uint32_t period;
    uint32_t rounds;

    int16_t next;
    int16_t prev;

    uint8_t bucket;
    TaskState_t state;
} Task_t;

static Task_t tasks[SCH_MAX_TASKS];

static int16_t wheel[SCH_WHEEL_SIZE];

static int16_t ready_head;
static int16_t ready_tail;

static uint8_t free_stack[SCH_MAX_TASKS];
static uint8_t free_top;

static uint8_t current_slot;

static uint32_t Enter_Critical(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static void Exit_Critical(uint32_t primask)
{
    if (primask == 0U) {
        __enable_irq();
    }
}

static void List_Remove(int16_t index)
{
    Task_t *task = &tasks[index];

    if (task->prev != NULL_INDEX) {
        tasks[task->prev].next = task->next;
    } else if (task->state == TASK_SCHEDULED) {
        wheel[task->bucket] = task->next;
    } else {
        ready_head = task->next;
    }

    if (task->next != NULL_INDEX) {
        tasks[task->next].prev = task->prev;
    } else if (task->state == TASK_READY) {
        ready_tail = task->prev;
    }

    task->next = NULL_INDEX;
    task->prev = NULL_INDEX;
}

static void Bucket_Insert(int16_t index, uint32_t delay)
{
    Task_t *task = &tasks[index];

    task->bucket = (uint8_t)((current_slot + delay) % SCH_WHEEL_SIZE);
    task->rounds = (delay - 1U) / SCH_WHEEL_SIZE;

    task->prev = NULL_INDEX;
    task->next = wheel[task->bucket];

    if (task->next != NULL_INDEX) {
        tasks[task->next].prev = index;
    }

    wheel[task->bucket] = index;
    task->state = TASK_SCHEDULED;
}

static void Ready_Insert(int16_t index)
{
    Task_t *task = &tasks[index];

    task->prev = ready_tail;
    task->next = NULL_INDEX;

    if (ready_tail != NULL_INDEX) {
        tasks[ready_tail].next = index;
    } else {
        ready_head = index;
    }

    ready_tail = index;
    task->state = TASK_READY;
}

static void Task_Free(int16_t index)
{
    tasks[index].function = NULL;
    tasks[index].period = 0U;
    tasks[index].rounds = 0U;
    tasks[index].state = TASK_FREE;

    tasks[index].next = NULL_INDEX;
    tasks[index].prev = NULL_INDEX;

    free_stack[free_top++] = (uint8_t)index;
}

void SCH_Init(void)
{
    uint32_t primask = Enter_Critical();

    for (uint16_t i = 0; i < SCH_WHEEL_SIZE; i++) {
        wheel[i] = NULL_INDEX;
    }

    for (uint16_t i = 0; i < SCH_MAX_TASKS; i++) {
        tasks[i].function = NULL;
        tasks[i].state = TASK_FREE;
        tasks[i].next = NULL_INDEX;
        tasks[i].prev = NULL_INDEX;
        free_stack[i] = (uint8_t)(SCH_MAX_TASKS - 1U - i);
    }

    free_top = SCH_MAX_TASKS;
    ready_head = NULL_INDEX;
    ready_tail = NULL_INDEX;
    current_slot = 0U;

    Exit_Critical(primask);
}

uint8_t SCH_Add_Task(SCH_Task_t function,
                     uint32_t delay,
                     uint32_t period)
{
    if (function == NULL) {
        return 0U;
    }

    if (delay == 0U) {
        delay = 1U;
    }

    uint32_t primask = Enter_Critical();

    if (free_top == 0U) {
        Exit_Critical(primask);
        return 0U;
    }

    int16_t index = free_stack[--free_top];

    tasks[index].function = function;
    tasks[index].period = period;

    Bucket_Insert(index, delay);

    Exit_Critical(primask);

    return (uint8_t)(index + 1);
}

void SCH_Delete_Task(uint8_t task_id)
{
    if (task_id == 0U || task_id > SCH_MAX_TASKS) {
        return;
    }

    uint32_t primask = Enter_Critical();

    int16_t index = (int16_t)(task_id - 1U);

    if (tasks[index].state != TASK_FREE) {
        if (tasks[index].state == TASK_SCHEDULED ||
            tasks[index].state == TASK_READY) {
            List_Remove(index);
        }

        Task_Free(index);
    }

    Exit_Critical(primask);
}

void SCH_Update(void)
{
    current_slot = (uint8_t)((current_slot + 1U) % SCH_WHEEL_SIZE);

    int16_t index = wheel[current_slot];

    while (index != NULL_INDEX) {
        int16_t next = tasks[index].next;

        if (tasks[index].rounds > 0U) {
            tasks[index].rounds--;
        } else {
            List_Remove(index);
            Ready_Insert(index);
        }

        index = next;
    }
}

void SCH_Dispatch_Tasks(void)
{
    while (1) {
        uint32_t primask = Enter_Critical();

        if (ready_head == NULL_INDEX) {
            Exit_Critical(primask);
            break;
        }

        int16_t index = ready_head;

        List_Remove(index);
        tasks[index].state = TASK_RUNNING;

        SCH_Task_t function = tasks[index].function;
        uint32_t period = tasks[index].period;

        Exit_Critical(primask);

        if (function != NULL) {
            function();
        }

        primask = Enter_Critical();

        if (tasks[index].state == TASK_RUNNING) {
            if (period > 0U) {
                Bucket_Insert(index, period);
            } else {
                Task_Free(index);
            }
        }

        Exit_Critical(primask);
    }
}
