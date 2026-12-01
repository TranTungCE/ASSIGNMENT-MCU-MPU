/*
 * traffic_light.h
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

#include "main.h"

typedef enum {
    TL1 = 0,
    TL2
} TrafficLight_ID_t;

typedef enum {
    LIGHT_YELLOW = 0,
    LIGHT_GREEN,
    LIGHT_RED,
    LIGHT_OFF
} TrafficLight_State_t;

void TrafficLight_Set(TrafficLight_ID_t id, TrafficLight_State_t state);

#endif
 /* INC_TRAFFIC_LIGHT_H_ */
