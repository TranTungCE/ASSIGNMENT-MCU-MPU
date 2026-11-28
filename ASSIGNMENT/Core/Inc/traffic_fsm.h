/*
 * traffic_fsm.h
 *
 *  Created on: Nov 27, 2026
 *      Author: LAPTOP
 */


#ifndef TRAFFIC_FSM_H
#define TRAFFIC_FSM_H

#include "main.h"

typedef enum {
    MODE_AUTO = 0,
    MODE_MANUAL,
    MODE_TUNING
} TrafficMode;

typedef enum {
    STATE_GREEN_1 = 0,
    STATE_YELLOW_1,
    STATE_GREEN_2,
    STATE_YELLOW_2
} TrafficState;

typedef enum {
    PARAM_GREEN_TIME = 0,
    PARAM_YELLOW_TIME
} TuningParameter;

void FSM_Init(void);
void FSM_Update(void);
void FSM_Handle_Buttons(void);
void Task_Traffic_FSM(void);

TrafficMode FSM_Get_Mode(void);
TrafficState FSM_Get_State(void);
uint32_t FSM_Get_Green_Time(void);
uint32_t FSM_Get_Yellow_Time(void);
TuningParameter FSM_Get_Selected_Parameter(void);

#endif  /* INC_TRAFFIC_FSM_H_ */
