/*
 * button.h
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#ifndef BUTTON_H
#define BUTTON_H

#include "main.h"

typedef enum
{
    BTN_MODE = 0,
    BTN_SET,
    BTN_UP,
    BTN_DOWN,
    BTN_COUNT
} Button_ID_t;

void Button_Init(void);
void Button_Scan(void);

GPIO_PinState Button_ReadRaw(Button_ID_t id);
uint8_t Button_IsPressed(Button_ID_t id);

#endif /* SRC_BUTTON_H_ */
