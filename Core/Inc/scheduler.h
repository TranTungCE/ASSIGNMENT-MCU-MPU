/*
 * scheduler.h
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "main.h"

#define SCH_MAX_TASKS       32
#define SCH_WHEEL_SIZE      256

typedef void (*SCH_Task_t)(void);

void SCH_Init(void);

uint8_t SCH_Add_Task(SCH_Task_t function,
                     uint32_t delay,
                     uint32_t period);

void SCH_Delete_Task(uint8_t task_id);

void SCH_Update(void);

void SCH_Dispatch_Tasks(void);

#endif /* INC_SCHEDULER_H_ */
