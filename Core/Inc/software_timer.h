/*
 * software_timer.h
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#ifndef SOFTWARE_TIMER_H
#define SOFTWARE_TIMER_H

#include "main.h"

void timer_init(void);

void setTimer(uint8_t index, uint32_t duration);

void timer_run(void);

uint8_t timer_is_expired(uint8_t index);

#endif /* INC_SOFTWARE_TIMER_H_ */
