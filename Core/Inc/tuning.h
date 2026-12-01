/*
 * tunning.h
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#ifndef TUNING_H
#define TUNING_H

#include <stdint.h>
#include "traffic_light.h"

typedef enum
{
    TUNING_RED = 0,
    TUNING_YELLOW,
    TUNING_GREEN,
    TUNING_FINISHED
} Tuning_Parameter_t;

void Tuning_Init(void);
void Tuning_Enter(void);
void Tuning_Update(void);

void Tuning_Adjust(int8_t direction);
uint8_t Tuning_Commit(void);
uint8_t Tuning_Next(void);

Tuning_Parameter_t Tuning_GetParameter(void);

uint16_t Tuning_GetRed(void);
uint16_t Tuning_GetYellow(void);
uint16_t Tuning_GetGreen(void);

uint8_t Tuning_IsCommitted(void);

#endif /* INC_TUNING_H_ */
