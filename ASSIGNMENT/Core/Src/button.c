/*
 * button.c
 *
 *  Created on: Nov 27, 2026
 *      Author: LAPTOP
 */


#include "button.h"

/*
 * Set this according to the hardware test:
 * RESET = active-low button
 * SET   = active-high button
 */

#define BUTTON_PRESSED_STATE GPIO_PIN_RESET

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;

    GPIO_PinState stableState;
    GPIO_PinState lastState;

    uint8_t debounceCounter;
} Button;

static Button buttons[BUTTON_COUNT] = {
    {BTN0_GPIO_Port, BTN0_Pin, 0, 0, 0},
    {BTN1_GPIO_Port, BTN1_Pin, 0, 0, 0},
    {BTN2_GPIO_Port, BTN2_Pin, 0, 0, 0},
    {BTN3_GPIO_Port, BTN3_Pin, 0, 0, 0}
};

static uint8_t buttonEvents = 0;

void BUTTON_Init(void)
{
    buttonEvents = 0;

    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        GPIO_PinState state =
            HAL_GPIO_ReadPin(buttons[i].port,
                             buttons[i].pin);

        buttons[i].stableState = state;
        buttons[i].lastState = state;
        buttons[i].debounceCounter = 0;
    }
}

void BUTTON_Update(void)
{
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        GPIO_PinState rawState =
            HAL_GPIO_ReadPin(buttons[i].port,
                             buttons[i].pin);

        if (rawState == buttons[i].lastState)
        {
            if (buttons[i].debounceCounter < BUTTON_DEBOUNCE)
            {
                buttons[i].debounceCounter++;
            }
        }
        else
        {
            buttons[i].lastState = rawState;
            buttons[i].debounceCounter = 1;
        }

        if (buttons[i].debounceCounter >= BUTTON_DEBOUNCE)
        {
            if (buttons[i].stableState != rawState)
            {
                buttons[i].stableState = rawState;

                if (rawState == BUTTON_PRESSED_STATE)
                {
                    buttonEvents |= (1U << i);
                }
            }
        }
    }
}

uint8_t BUTTON_GetEvents(void)
{
    uint8_t events = buttonEvents;
    buttonEvents = 0;

    return events;
}

