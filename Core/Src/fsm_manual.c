/*
 * fsm_manual.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "fsm_manual.h"
#include "global.h"
#include "traffic_light.h"
#include "button.h"

static uint8_t manual_state1 = RED;
static uint8_t manual_state2 = GREEN;

static void manual_apply(void)
{
    traffic_set(1, (TrafficState_t)manual_state1);
    traffic_set(2, (TrafficState_t)manual_state2);
}

void fsm_manual_run(void)
{
    if (isButtonPressed(0))
    {
        system_mode = MODE_TUNING;

        return;
    }

    if (isButtonPressed(1))
    {
        if (manual_state1 == RED)
            manual_state1 = GREEN;
        else if (manual_state1 == GREEN)
            manual_state1 = AMBER;
        else
            manual_state1 = RED;

        if (manual_state1 == GREEN)
            manual_state2 = RED;

        manual_apply();
    }

    if (isButtonPressed(2))
    {
        if (manual_state2 == RED)
            manual_state2 = GREEN;
        else if (manual_state2 == GREEN)
            manual_state2 = AMBER;
        else
            manual_state2 = RED;

        if (manual_state2 == GREEN)
            manual_state1 = RED;

        manual_apply();
    }

    if (isButtonPressed(3))
    {
        system_mode = MODE_AUTOMATIC;

        automatic_state = AUTO_RED1_GREEN2;

        setTimer(0, time_green * 100);

        return;
    }
}
