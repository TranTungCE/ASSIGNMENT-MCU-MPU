/*
 * traffic_fsm.c
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */


#include "traffic_fsm.h"

typedef enum
{
    STATE_TL1_GREEN = 0,
    STATE_TL1_YELLOW,
    STATE_TL2_GREEN,
    STATE_TL2_YELLOW
} AutomaticState_t;

typedef enum
{
    MANUAL_TL1_ACTIVE = 0,
    MANUAL_TL2_ACTIVE
} ManualDirection_t;

typedef enum
{
    MANUAL_IDLE = 0,
    MANUAL_TRANSITION
} ManualState_t;

#define DEFAULT_GREEN_TICKS     200U
#define DEFAULT_YELLOW_TICKS    300U

static TrafficFSM_Mode_t current_mode = TRAFFIC_MODE_STOP;

static AutomaticState_t automatic_state;
static ManualDirection_t manual_direction;
static ManualState_t manual_state;

static uint32_t green_ticks = DEFAULT_GREEN_TICKS;
static uint32_t yellow_ticks = DEFAULT_YELLOW_TICKS;

static uint32_t elapsed_ticks;

/* --------------------------------------------------
 * Initialize
 * -------------------------------------------------- */

void TrafficFSM_Init(void)
{
    green_ticks = DEFAULT_GREEN_TICKS;
    yellow_ticks = DEFAULT_YELLOW_TICKS;

    elapsed_ticks = 0U;

    current_mode = TRAFFIC_MODE_AUTOMATIC;
    automatic_state = STATE_TL1_GREEN;

    manual_direction = MANUAL_TL1_ACTIVE;
    manual_state = MANUAL_IDLE;

    TrafficLight_Set(TL2, LIGHT_RED);
    TrafficLight_Set(TL1, LIGHT_GREEN);
}

/* --------------------------------------------------
 * Mode control
 * -------------------------------------------------- */

void TrafficFSM_SetAutomatic(void)
{
    current_mode = TRAFFIC_MODE_AUTOMATIC;

    automatic_state = STATE_TL1_GREEN;
    elapsed_ticks = 0U;

    TrafficLight_Set(TL2, LIGHT_RED);
    TrafficLight_Set(TL1, LIGHT_GREEN);
}

void TrafficFSM_SetManual(void)
{
    current_mode = TRAFFIC_MODE_MANUAL;

    manual_direction = MANUAL_TL1_ACTIVE;
    manual_state = MANUAL_IDLE;

    elapsed_ticks = 0U;

    TrafficLight_Set(TL2, LIGHT_RED);
    TrafficLight_Set(TL1, LIGHT_GREEN);
}

void TrafficFSM_SetTuning(void)
{
    current_mode = TRAFFIC_MODE_TUNING;

    elapsed_ticks = 0U;

    TrafficLight_Set(TL1, LIGHT_RED);
    TrafficLight_Set(TL2, LIGHT_RED);
}

/* --------------------------------------------------
 * Set timing configuration
 * -------------------------------------------------- */

void TrafficFSM_SetTiming(uint32_t new_green_ticks,
                          uint32_t new_yellow_ticks)
{
    if (new_green_ticks == 0U || new_yellow_ticks == 0U)
    {
        return;
    }

    green_ticks = new_green_ticks;
    yellow_ticks = new_yellow_ticks;
}

/* --------------------------------------------------
 * Automatic FSM
 * -------------------------------------------------- */

static void Automatic_Update(void)
{
    elapsed_ticks++;

    switch (automatic_state)
    {
        case STATE_TL1_GREEN:

            if (elapsed_ticks >= green_ticks)
            {
                elapsed_ticks = 0U;

                automatic_state = STATE_TL1_YELLOW;

                TrafficLight_Set(TL1, LIGHT_YELLOW);
                TrafficLight_Set(TL2, LIGHT_RED);
            }

            break;

        case STATE_TL1_YELLOW:

            if (elapsed_ticks >= yellow_ticks)
            {
                elapsed_ticks = 0U;

                automatic_state = STATE_TL2_GREEN;

                TrafficLight_Set(TL1, LIGHT_RED);
                TrafficLight_Set(TL2, LIGHT_GREEN);
            }

            break;

        case STATE_TL2_GREEN:

            if (elapsed_ticks >= green_ticks)
            {
                elapsed_ticks = 0U;

                automatic_state = STATE_TL2_YELLOW;

                TrafficLight_Set(TL1, LIGHT_RED);
                TrafficLight_Set(TL2, LIGHT_YELLOW);
            }

            break;

        case STATE_TL2_YELLOW:

            if (elapsed_ticks >= yellow_ticks)
            {
                elapsed_ticks = 0U;

                automatic_state = STATE_TL1_GREEN;

                TrafficLight_Set(TL2, LIGHT_RED);
                TrafficLight_Set(TL1, LIGHT_GREEN);
            }

            break;

        default:
            TrafficFSM_SetAutomatic();
            break;
    }
}

/* --------------------------------------------------
 * Manual FSM
 * -------------------------------------------------- */

void TrafficFSM_ManualToggle(void)
{
    if (current_mode != TRAFFIC_MODE_MANUAL)
    {
        return;
    }

    if (manual_state != MANUAL_IDLE)
    {
        return;
    }

    elapsed_ticks = 0U;
    manual_state = MANUAL_TRANSITION;

    if (manual_direction == MANUAL_TL1_ACTIVE)
    {
        /* TL1 is currently green. */
        TrafficLight_Set(TL1, LIGHT_YELLOW);
        TrafficLight_Set(TL2, LIGHT_RED);
    }
    else
    {
        /* TL2 is currently green. */
        TrafficLight_Set(TL2, LIGHT_YELLOW);
        TrafficLight_Set(TL1, LIGHT_RED);
    }
}

static void Manual_Update(void)
{
    if (manual_state != MANUAL_TRANSITION)
    {
        return;
    }

    elapsed_ticks++;

    if (elapsed_ticks >= yellow_ticks)
    {
        elapsed_ticks = 0U;
        manual_state = MANUAL_IDLE;

        if (manual_direction == MANUAL_TL1_ACTIVE)
        {
            TrafficLight_Set(TL1, LIGHT_RED);
            TrafficLight_Set(TL2, LIGHT_GREEN);

            manual_direction = MANUAL_TL2_ACTIVE;
        }
        else
        {
            TrafficLight_Set(TL2, LIGHT_RED);
            TrafficLight_Set(TL1, LIGHT_GREEN);

            manual_direction = MANUAL_TL1_ACTIVE;
        }
    }
}

/* --------------------------------------------------
 * Tuning LED display
 * -------------------------------------------------- */

void TrafficFSM_TuningDisplay(TrafficLight_State_t state,
                              uint8_t led_on)
{
    if (current_mode != TRAFFIC_MODE_TUNING)
    {
        return;
    }

    /* Keep the other direction red at all times. */
    TrafficLight_Set(TL2, LIGHT_RED);

    if (led_on)
    {
        TrafficLight_Set(TL1, state);
        TrafficLight_Set(TL2, state);
    }
    else
    {
        TrafficLight_Set(TL1, LIGHT_OFF);
        TrafficLight_Set(TL2, LIGHT_OFF);
    }
}

/* --------------------------------------------------
 * Main FSM update
 * Called every 10 ms
 * -------------------------------------------------- */

void TrafficFSM_Update(void)
{
    switch (current_mode)
    {
        case TRAFFIC_MODE_AUTOMATIC:
            Automatic_Update();
            break;

        case TRAFFIC_MODE_MANUAL:
            Manual_Update();
            break;

        case TRAFFIC_MODE_TUNING:
        case TRAFFIC_MODE_STOP:
        default:
            break;
    }
}

static uint16_t Ticks_ToSecCeil(uint32_t total_ticks, uint32_t elapsed)
{
    if (elapsed >= total_ticks)
    {
        return 0U;
    }
    return (uint16_t)((total_ticks - elapsed + 99U) / 100U);
}

TrafficLight_State_t TrafficFSM_GetLightState(TrafficLight_ID_t id)
{
    if (current_mode == TRAFFIC_MODE_AUTOMATIC)
    {
        switch (automatic_state)
        {
            case STATE_TL1_GREEN:  return (id == TL1) ? LIGHT_GREEN  : LIGHT_RED;
            case STATE_TL1_YELLOW: return (id == TL1) ? LIGHT_YELLOW : LIGHT_RED;
            case STATE_TL2_GREEN:  return (id == TL1) ? LIGHT_RED    : LIGHT_GREEN;
            case STATE_TL2_YELLOW: return (id == TL1) ? LIGHT_RED    : LIGHT_YELLOW;
            default:               return LIGHT_OFF;
        }
    }
    else if (current_mode == TRAFFIC_MODE_MANUAL)
    {
        if (manual_state == MANUAL_IDLE)
        {
            if (manual_direction == MANUAL_TL1_ACTIVE)
                return (id == TL1) ? LIGHT_GREEN : LIGHT_RED;
            else
                return (id == TL1) ? LIGHT_RED : LIGHT_GREEN;
        }
        else /* MANUAL_TRANSITION */
        {
            if (manual_direction == MANUAL_TL1_ACTIVE)
                return (id == TL1) ? LIGHT_YELLOW : LIGHT_RED;
            else
                return (id == TL1) ? LIGHT_RED : LIGHT_YELLOW;
        }
    }

    return LIGHT_RED;
}

uint16_t TrafficFSM_GetRemainingSec(TrafficLight_ID_t id)
{
    if (current_mode != TRAFFIC_MODE_AUTOMATIC)
    {
        return 0U;
    }

    uint32_t red_ticks = green_ticks + yellow_ticks;

    switch (automatic_state)
    {
        case STATE_TL1_GREEN:
            return (id == TL1)
                ? Ticks_ToSecCeil(green_ticks, elapsed_ticks)
                : Ticks_ToSecCeil(red_ticks, elapsed_ticks);

        case STATE_TL1_YELLOW:
            return Ticks_ToSecCeil(yellow_ticks, elapsed_ticks);

        case STATE_TL2_GREEN:
            return (id == TL1)
                ? Ticks_ToSecCeil(red_ticks, elapsed_ticks)
                : Ticks_ToSecCeil(green_ticks, elapsed_ticks);

        case STATE_TL2_YELLOW:
            return Ticks_ToSecCeil(yellow_ticks, elapsed_ticks);

        default:
            return 0U;
    }
}
