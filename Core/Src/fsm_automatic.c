/*
 * fsm_automatic.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"

void fsm_automatic_run(void)
{
    switch (automatic_state)
    {
        case AUTO_RED1_GREEN2:

            traffic_set(1, RED);
            traffic_set(2, GREEN);

            if (timer_is_expired(0))
            {
                automatic_state = AUTO_RED1_AMBER2;

                setTimer(
                    0,
                    time_amber * 100
                );
            }

            if (isButtonPressed(0))
            {
                system_mode = MODE_MANUAL;
            }

            break;


        case AUTO_RED1_AMBER2:

            traffic_set(1, RED);
            traffic_set(2, AMBER);

            if (timer_is_expired(0))
            {
                automatic_state = AUTO_GREEN1_RED2;

                setTimer(
                    0,
                    time_green * 100
                );
            }

            break;


        case AUTO_GREEN1_RED2:

            traffic_set(1, GREEN);
            traffic_set(2, RED);

            if (timer_is_expired(0))
            {
                automatic_state = AUTO_AMBER1_RED2;

                setTimer(
                    0,
                    time_amber * 100
                );
            }

            break;


        case AUTO_AMBER1_RED2:

            traffic_set(1, AMBER);
            traffic_set(2, RED);

            if (timer_is_expired(0))
            {
                automatic_state = AUTO_RED1_GREEN2;

                setTimer(
                    0,
                    time_red * 100
                );
            }

            break;


        default:

            automatic_state = AUTO_RED1_GREEN2;

            traffic_set(1, RED);
            traffic_set(2, GREEN);

            setTimer(0, time_green * 100);

            break;
    }
}
