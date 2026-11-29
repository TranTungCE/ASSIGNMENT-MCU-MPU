/*
 * traffic_light.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "traffic_light.h"

void traffic_init(void)
{
    traffic_set(1, RED);
    traffic_set(2, RED);
}

void traffic_set(uint8_t traffic, TrafficState_t state)
{
    GPIO_TypeDef *GPIOA_Port;
    GPIO_TypeDef *GPIOB_Port;

    uint16_t pinA;
    uint16_t pinB;

    if (traffic == 1)
    {
        GPIOA_Port = TL1_A_GPIO_Port;
        GPIOB_Port = TL1_B_GPIO_Port;

        pinA = TL1_A_Pin;
        pinB = TL1_B_Pin;
    }
    else
    {
        GPIOA_Port = TL2_A_GPIO_Port;
        GPIOB_Port = TL2_B_GPIO_Port;

        pinA = TL2_A_Pin;
        pinB = TL2_B_Pin;
    }

    uint8_t a = 0;
    uint8_t b = 0;

    switch (state)
    {
        case RED:
            a = 0;
            b = 0;
            break;

        case GREEN:
            a = 0;
            b = 1;
            break;

        case AMBER:
            a = 1;
            b = 0;
            break;

        case OFF:
            a = 1;
            b = 1;
            break;

        default:
            a = 1;
            b = 1;
            break;
    }

    HAL_GPIO_WritePin(
        GPIOA_Port,
        pinA,
        a ? GPIO_PIN_SET : GPIO_PIN_RESET
    );

    HAL_GPIO_WritePin(
        GPIOB_Port,
        pinB,
        b ? GPIO_PIN_SET : GPIO_PIN_RESET
    );
}

TrafficState_t traffic_get(uint8_t traffic)
{
    if (traffic == 1)
        return traffic1_state;

    return traffic2_state;
}
