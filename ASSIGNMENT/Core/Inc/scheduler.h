/*
 * scheduler.h
 *
 *  Created on: Nov 27, 2026
 *      Author: LAPTOP
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "main.h"
#include <stdint.h>

#define SCH_MAX_TASKS 16

typedef void (*TaskFunction)(void);

void SCH_Init(void);

int SCH_Add_Task(TaskFunction pTask,
                 uint32_t delay,
                 uint32_t period);

void SCH_Delete_Task(int taskID);

void SCH_Update(void);

void SCH_Dispatch_Tasks(void);

#endif
 /* INC_SCHEDULER_H_ */
