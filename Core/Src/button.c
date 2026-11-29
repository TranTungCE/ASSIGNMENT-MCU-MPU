/*
 * button.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "button.h"

static uint8_t button_state[NUM_BUTTONS];
static uint8_t button_prev[NUM_BUTTONS];
static uint8_t button_event[NUM_BUTTONS];

static uint16_t button_hold_counter[NUM_BUTTONS];

static GPIO_TypeDef *button_ports[NUM_BUTTONS] =
{
    BTN_1_GPIO_Port,
    BTN_2_GPIO_Port,
    BTN_3_GPIO_Port,
    BTN_4_GPIO_Port
};

static uint16_t button_pins[NUM_BUTTONS] =
{
    BTN_1_Pin,
    BTN_2_Pin,
    BTN_3_Pin,
    BTN_4_Pin
};

void button_init(void)
{
    for (uint8_t i = 0; i < NUM_BUTTONS; i++)
    {
        button_state[i] = 0;
        button_prev[i] = 0;
        button_event[i] = 0;
        button_hold_counter[i] = 0;
    }
}

void button_scan(void)
{
    for (uint8_t i = 0; i < NUM_BUTTONS; i++)
    {
        uint8_t current =
            (HAL_GPIO_ReadPin(
                button_ports[i],
                button_pins[i]
            ) == GPIO_PIN_RESET);

        if (current && !button_prev[i])
        {
            button_event[i] = 1;
        }

        if (current)
        {
            if (button_hold_counter[i] < 65535)
                button_hold_counter[i]++;
        }
        else
        {
            button_hold_counter[i] = 0;
        }

        button_prev[i] = current;
        button_state[i] = current;
    }
}

uint8_t isButtonPressed(uint8_t index)
{
    if (index >= NUM_BUTTONS)
        return 0;

    if (button_event[index])
    {
        button_event[index] = 0;
        return 1;
    }

    return 0;
}

uint8_t isButtonHeld(uint8_t index)
{
    if (index >= NUM_BUTTONS)
        return 0;

    return button_hold_counter[index] >= 50;
}
