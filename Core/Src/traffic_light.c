/*
 * traffic_light.c
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#include "traffic_light.h"

static void TrafficLight_Write(GPIO_TypeDef *port,
                               uint16_t pinA,
                               uint16_t pinB,
                               TrafficLight_State_t state)
{
    GPIO_PinState A = GPIO_PIN_RESET;
    GPIO_PinState B = GPIO_PIN_RESET;

    switch (state)
    {
        case LIGHT_OFF:
            A = GPIO_PIN_RESET;
            B = GPIO_PIN_RESET;
            break;

        case LIGHT_YELLOW:
            A = GPIO_PIN_RESET;
            B = GPIO_PIN_SET;
            break;

        case LIGHT_GREEN:
            A = GPIO_PIN_SET;
            B = GPIO_PIN_RESET;
            break;

        case LIGHT_RED:
            A = GPIO_PIN_SET;
            B = GPIO_PIN_SET;
            break;

        default:
            return;
    }

    HAL_GPIO_WritePin(port, pinA, A);
    HAL_GPIO_WritePin(port, pinB, B);
}

void TrafficLight_Set(TrafficLight_ID_t id, TrafficLight_State_t state)
{
    switch (id)
    {
        case TL1:
            TrafficLight_Write(GPIOB, GPIO_PIN_3, GPIO_PIN_5, state);
            break;

        case TL2:
            TrafficLight_Write(GPIOB, GPIO_PIN_4, GPIO_PIN_10, state);
            break;

        default:
            break;
    }
}
