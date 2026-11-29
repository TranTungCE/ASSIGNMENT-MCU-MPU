/*
 * traffic_light.h
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

#include "main.h"
#include "global.h"

void traffic_init(void);

void traffic_set(uint8_t traffic, TrafficState_t state);

TrafficState_t traffic_get(uint8_t traffic);

#endif /* INC_TRAFFIC_LIGHT_H_ */
