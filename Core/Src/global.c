/*
 * global.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "global.h"

SystemMode_t system_mode = MODE_AUTOMATIC;

TrafficState_t traffic1_state = RED;
TrafficState_t traffic2_state = GREEN;

AutomaticState_t automatic_state = AUTO_RED1_GREEN2;

uint32_t time_red = 10;
uint32_t time_green = 10;
uint32_t time_amber = 3;

uint8_t timer_flag[10] = {0};

float temperature = 0.0f;
float humidity = 0.0f;
