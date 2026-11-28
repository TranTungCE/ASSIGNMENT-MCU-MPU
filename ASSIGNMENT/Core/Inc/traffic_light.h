/*
 * traffic_light.h
 *
 *  Created on: Nov 27, 2026
 *      Author: LAPTOP
 */


#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

#include "main.h"
#include <stdint.h>

typedef enum {
    LIGHT_OFF = 0,
    LIGHT_RED,
    LIGHT_YELLOW,
    LIGHT_GREEN
} LightState;

typedef enum {
    TRAFFIC_1 = 0,
    TRAFFIC_2
} TrafficID;

void TRAFFIC_Init(void);

void TRAFFIC_SetLight(TrafficID id,
                      LightState state);

#endif /* INC_TRAFFIC_LIGHT_H_ */
