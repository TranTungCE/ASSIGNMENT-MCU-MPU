/*
 * button.c
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#include "button.h"

#define BUTTON_DEBOUNCE_TICKS    3U

// Đổi thành GPIO_PIN_RESET nếu nút nhấn active-low.
#define BUTTON_ACTIVE_LEVEL      GPIO_PIN_SET

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;

    uint8_t stable_state;
    uint8_t last_raw_state;
    uint8_t debounce_count;

    uint8_t pressed_event;
} Button_t;

static Button_t buttons[BTN_COUNT] =
{
    {GPIOA, GPIO_PIN_8, 0, 0, 0, 0},
    {GPIOA, GPIO_PIN_9, 0, 0, 0, 0},
    {GPIOC, GPIO_PIN_7, 0, 0, 0, 0},
    {GPIOB, GPIO_PIN_6, 0, 0, 0, 0}
};

void Button_Init(void)
{
    for (uint8_t i = 0; i < BTN_COUNT; i++)
    {
        GPIO_PinState raw = HAL_GPIO_ReadPin(
            buttons[i].port,
            buttons[i].pin
        );

        uint8_t pressed = (raw == BUTTON_ACTIVE_LEVEL);

        buttons[i].stable_state = pressed;
        buttons[i].last_raw_state = pressed;
        buttons[i].debounce_count = 0;
        buttons[i].pressed_event = 0;
    }
}

GPIO_PinState Button_ReadRaw(Button_ID_t id)
{
    if (id >= BTN_COUNT)
    {
        return GPIO_PIN_RESET;
    }

    return HAL_GPIO_ReadPin(
        buttons[id].port,
        buttons[id].pin
    );
}

void Button_Scan(void)
{
    for (uint8_t i = 0; i < BTN_COUNT; i++)
    {
        GPIO_PinState raw = HAL_GPIO_ReadPin(
            buttons[i].port,
            buttons[i].pin
        );

        uint8_t current = (raw == BUTTON_ACTIVE_LEVEL);

        if (current != buttons[i].last_raw_state)
        {
            buttons[i].last_raw_state = current;
            buttons[i].debounce_count = 0;
        }
        else
        {
            if (buttons[i].debounce_count < BUTTON_DEBOUNCE_TICKS)
            {
                buttons[i].debounce_count++;
            }
            else if (current != buttons[i].stable_state)
            {
                buttons[i].stable_state = current;

                if (current)
                {
                    buttons[i].pressed_event = 1;
                }
            }
        }
    }
}

uint8_t Button_IsPressed(Button_ID_t id)
{
    if (id >= BTN_COUNT)
    {
        return 0;
    }

    if (buttons[id].pressed_event)
    {
        buttons[id].pressed_event = 0;
        return 1;
    }

    return 0;
}
