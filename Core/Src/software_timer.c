/*
 * software_timer.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "software_timer.h"
#include "global.h"

static uint32_t timer_counter[10];

void timer_init(void)
{
    for (uint8_t i = 0; i < 10; i++)
    {
        timer_counter[i] = 0;
        timer_flag[i] = 0;
    }
}

void setTimer(uint8_t index, uint32_t duration)
{
    if (index >= 10)
        return;

    timer_counter[index] = duration;
    timer_flag[index] = 0;
}

uint8_t timer_is_expired(uint8_t index)
{
    if (index >= 10)
        return 0;

    return timer_flag[index];
}

void timer_run(void)
{
    for (uint8_t i = 0; i < 10; i++)
    {
        if (timer_counter[i] > 0)
        {
            timer_counter[i]--;

            if (timer_counter[i] == 0)
                timer_flag[i] = 1;
        }
    }
}
