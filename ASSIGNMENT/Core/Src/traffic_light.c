/*
 * traffic_light.c
 *
 *  Created on: Nov 27, 2026
 *      Author: LAPTOP
 */


#include "traffic_light.h"

typedef struct {
    GPIO_TypeDef *portA;
    uint16_t pinA;

    GPIO_TypeDef *portB;
    uint16_t pinB;
} TrafficLight;

static const TrafficLight trafficLights[2] = {
    {
        TL1_A_GPIO_Port, TL1_A_Pin,
        TL1_B_GPIO_Port, TL1_B_Pin
    },
    {
        TL2_A_GPIO_Port, TL2_A_Pin,
        TL2_B_GPIO_Port, TL2_B_Pin
    }
};

void TRAFFIC_Init(void)
{
    TRAFFIC_SetLight(TRAFFIC_1, LIGHT_OFF);
    TRAFFIC_SetLight(TRAFFIC_2, LIGHT_OFF);
}

void TRAFFIC_SetLight(TrafficID id,
                      LightState state)
{
    if (id > TRAFFIC_2)
    {
        return;
    }

    GPIO_PinState A = GPIO_PIN_RESET;
    GPIO_PinState B = GPIO_PIN_RESET;

    switch (state)
    {
        case LIGHT_OFF:
            A = GPIO_PIN_RESET;
            B = GPIO_PIN_RESET;
            break;

        case LIGHT_RED:
            A = GPIO_PIN_RESET;
            B = GPIO_PIN_SET;
            break;

        case LIGHT_GREEN:
            A = GPIO_PIN_SET;
            B = GPIO_PIN_RESET;
            break;

        case LIGHT_YELLOW:
            A = GPIO_PIN_SET;
            B = GPIO_PIN_SET;
            break;

        default:
            return;
    }

    HAL_GPIO_WritePin(
        trafficLights[id].portA,
        trafficLights[id].pinA,
        A
    );

    HAL_GPIO_WritePin(
        trafficLights[id].portB,
        trafficLights[id].pinB,
        B
    );
}

