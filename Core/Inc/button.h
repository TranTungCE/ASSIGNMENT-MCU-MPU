/*
 * button.h
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#ifndef BUTTON_H
#define BUTTON_H

#include "main.h"

#define NUM_BUTTONS 4

void button_init(void);

void button_scan(void);

uint8_t isButtonPressed(uint8_t index);

uint8_t isButtonHeld(uint8_t index);

#endif /* INC_BUTTON_H_ */
