/*
 * tuning.c
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#include "tuning.h"
#include "traffic_fsm.h"

#define DEFAULT_RED       5U
#define DEFAULT_YELLOW    3U
#define DEFAULT_GREEN     2U

#define MIN_RED           2U
#define MAX_RED           30U

#define MIN_YELLOW        1U
#define MAX_YELLOW        10U

#define MIN_GREEN         1U
#define MAX_GREEN         20U

#define BLINK_TICKS       50U

static uint16_t red_time;
static uint16_t yellow_time;
static uint16_t green_time;

static uint16_t edit_red;
static uint16_t edit_yellow;
static uint16_t edit_green;

static Tuning_Parameter_t current_parameter;

static uint8_t committed;
static uint8_t blink_state;
static uint16_t blink_counter;

/* --------------------------------------------------
 * Initialize
 * -------------------------------------------------- */

void Tuning_Init(void)
{
    red_time = DEFAULT_RED;
    yellow_time = DEFAULT_YELLOW;
    green_time = DEFAULT_GREEN;

    edit_red = red_time;
    edit_yellow = yellow_time;
    edit_green = green_time;

    current_parameter = TUNING_RED;

    committed = 0U;
    blink_state = 1U;
    blink_counter = 0U;
}

/* --------------------------------------------------
 * Enter tuning mode
 * -------------------------------------------------- */

void Tuning_Enter(void)
{
    edit_red = red_time;
    edit_yellow = yellow_time;
    edit_green = green_time;

    current_parameter = TUNING_RED;

    committed = 0U;
    blink_state = 1U;
    blink_counter = 0U;

    TrafficFSM_SetTuning();
}

/* --------------------------------------------------
 * Adjust current parameter
 * direction: +1 = UP, -1 = DOWN
 * -------------------------------------------------- */

void Tuning_Adjust(int8_t direction)
{
    if (current_parameter == TUNING_FINISHED ||
        committed ||
        (direction != 1 && direction != -1))
    {
        return;
    }

    switch (current_parameter)
    {
    case TUNING_RED:

                if (direction > 0 && edit_red < MAX_RED)
                {
                    if (edit_green < MAX_GREEN)
                    {
                        edit_green++;
                        edit_red = edit_green + edit_yellow;
                    }
                    else if (edit_yellow < MAX_YELLOW)
                    {
                        edit_yellow++;
                        edit_red = edit_green + edit_yellow;
                    }
                }
                else if (direction < 0 && edit_red > MIN_RED)
                {
                    if (edit_green > MIN_GREEN)
                    {
                        edit_green--;
                        edit_red = edit_green + edit_yellow;
                    }
                    else if (edit_yellow > MIN_YELLOW)
                    {
                        edit_yellow--;
                        edit_red = edit_green + edit_yellow;
                    }
                }

                break;

        case TUNING_YELLOW:

            if (direction > 0 && edit_yellow < MAX_YELLOW)
            {
                if ((edit_green + edit_yellow + 1U) <= MAX_RED)
                {
                    edit_yellow++;
                }
            }
            else if (direction < 0 && edit_yellow > MIN_YELLOW)
            {
                edit_yellow--;
            }

            edit_red = edit_green + edit_yellow;

            break;

        case TUNING_GREEN:

            if (direction > 0 && edit_green < MAX_GREEN)
            {
                if ((edit_green + 1U + edit_yellow) <= MAX_RED)
                {
                    edit_green++;
                }
            }
            else if (direction < 0 && edit_green > MIN_GREEN)
            {
                edit_green--;
            }

            edit_red = edit_green + edit_yellow;

            break;

        default:
            break;
    }

    blink_counter = 0U;
    blink_state = 1U;
}

/* --------------------------------------------------
 * Commit current parameter
 * -------------------------------------------------- */

uint8_t Tuning_Commit(void)
{
    if (current_parameter == TUNING_FINISHED)
    {
        return 0U;
    }

    if (edit_red != (edit_green + edit_yellow))
    {
        return 0U;
    }

    if (edit_red < MIN_RED || edit_red > MAX_RED)
    {
        return 0U;
    }

    if (edit_yellow < MIN_YELLOW ||
        edit_yellow > MAX_YELLOW)
    {
        return 0U;
    }

    if (edit_green < MIN_GREEN ||
        edit_green > MAX_GREEN)
    {
        return 0U;
    }

    committed = 1U;

    return 1U;
}

/* --------------------------------------------------
 * Move to next parameter
 * Return 1 when tuning is completed
 * -------------------------------------------------- */

uint8_t Tuning_Next(void)
{
    if (!committed)
    {
        return 0U;
    }

    committed = 0U;

    switch (current_parameter)
    {
        case TUNING_RED:
            current_parameter = TUNING_YELLOW;
            break;

        case TUNING_YELLOW:
            current_parameter = TUNING_GREEN;
            break;

        case TUNING_GREEN:

            red_time = edit_red;
            yellow_time = edit_yellow;
            green_time = edit_green;

            current_parameter = TUNING_FINISHED;

            TrafficFSM_SetTiming(
                green_time * 100U,
                yellow_time * 100U
            );

            return 1U;

        default:
            return 0U;
    }

    blink_counter = 0U;
    blink_state = 1U;

    return 0U;
}

/* --------------------------------------------------
 * Tuning display update
 * Called every 10 ms
 * -------------------------------------------------- */

void Tuning_Update(void)
{
    TrafficLight_State_t display_state;

    if (current_parameter == TUNING_FINISHED)
    {
        return;
    }

    switch (current_parameter)
    {
        case TUNING_RED:
            display_state = LIGHT_RED;
            break;

        case TUNING_YELLOW:
            display_state = LIGHT_YELLOW;
            break;

        case TUNING_GREEN:
            display_state = LIGHT_GREEN;
            break;

        default:
            return;
    }

    blink_counter++;

    if (blink_counter >= BLINK_TICKS)
    {
        blink_counter = 0U;
        blink_state = !blink_state;
    }

    TrafficFSM_TuningDisplay(display_state, blink_state);
}

/* --------------------------------------------------
 * Getters
 * -------------------------------------------------- */

Tuning_Parameter_t Tuning_GetParameter(void)
{
    return current_parameter;
}

uint16_t Tuning_GetRed(void)
{
    return edit_red;
}

uint16_t Tuning_GetYellow(void)
{
    return edit_yellow;
}

uint16_t Tuning_GetGreen(void)
{
    return edit_green;
}

uint8_t Tuning_IsCommitted(void)
{
    return committed;
}
