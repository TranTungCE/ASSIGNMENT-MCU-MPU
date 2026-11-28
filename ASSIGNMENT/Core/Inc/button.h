/*
 * button.h
 *
 *  Created on: Nov 27, 2026
 *      Author: LAPTOP
 */


#ifndef BUTTON_H
#define BUTTON_H

#include "main.h"
#include <stdint.h>

#define BUTTON_1    (1U << 0)
#define BUTTON_2    (1U << 1)
#define BUTTON_3    (1U << 2)
#define BUTTON_4    (1U << 3)

#define BUTTON_COUNT       4
#define BUTTON_DEBOUNCE    3

void BUTTON_Init(void);

void BUTTON_Update(void);

uint8_t BUTTON_GetEvents(void);

#endif /* BUTTON_H */
