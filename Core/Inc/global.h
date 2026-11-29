/*
 * global.h
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#ifndef GLOBAL_H
#define GLOBAL_H

#include "main.h"

typedef enum {
    MODE_AUTOMATIC = 0,
    MODE_MANUAL,
    MODE_TUNING
} SystemMode_t;

typedef enum {
    RED = 0,
    GREEN,
    AMBER,
    OFF
} TrafficState_t;

typedef enum {
    AUTO_RED1_GREEN2 = 0,
    AUTO_RED1_AMBER2,
    AUTO_GREEN1_RED2,
    AUTO_AMBER1_RED2
} AutomaticState_t;

extern SystemMode_t system_mode;

extern TrafficState_t traffic1_state;
extern TrafficState_t traffic2_state;

extern AutomaticState_t automatic_state;

extern uint32_t time_red;
extern uint32_t time_green;
extern uint32_t time_amber;

extern uint8_t timer_flag[10];

extern float temperature;
extern float humidity;

#endif /* INC_GLOBAL_H_ */
