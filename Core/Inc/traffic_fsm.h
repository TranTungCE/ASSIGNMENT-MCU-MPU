/*
 * traffic_fsm.h
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#ifndef TRAFFIC_FSM_H
#define TRAFFIC_FSM_H

#include <stdint.h>
#include "traffic_light.h"

typedef enum
{
    TRAFFIC_MODE_STOP = 0,
    TRAFFIC_MODE_AUTOMATIC,
    TRAFFIC_MODE_MANUAL,
    TRAFFIC_MODE_TUNING
} TrafficFSM_Mode_t;

void TrafficFSM_Init(void);

void TrafficFSM_SetAutomatic(void);
void TrafficFSM_SetManual(void);
void TrafficFSM_SetTuning(void);

void TrafficFSM_Update(void);
void TrafficFSM_ManualToggle(void);

void TrafficFSM_SetTiming(uint32_t green_ticks,
                          uint32_t yellow_ticks);

void TrafficFSM_TuningDisplay(TrafficLight_State_t state,
                              uint8_t led_on);

TrafficLight_State_t TrafficFSM_GetLightState(TrafficLight_ID_t id);
uint16_t TrafficFSM_GetRemainingSec(TrafficLight_ID_t id);

#endif /* INC_TRAFFIC_FSM_H_ */
