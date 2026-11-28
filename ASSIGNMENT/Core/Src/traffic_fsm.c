/*
 * traffic_fsm.c
 *
 *  Created on: Nov 27, 2026
 *      Author: LAPTOP
 */

#include "traffic_fsm.h"
#include "traffic_light.h"
#include "button.h"

/* Default timing configuration */
#define DEFAULT_GREEN_TIME       500U
#define DEFAULT_YELLOW_TIME      200U

/* Tuning limits (unit: 10 ms/tick) */
#define MIN_GREEN_TIME           100U
#define MAX_GREEN_TIME           1000U

#define MIN_YELLOW_TIME          50U
#define MAX_YELLOW_TIME          500U

#define TIME_STEP                10U

/* FSM variables */
static TrafficMode currentMode = MODE_AUTO;
static TrafficState currentState = STATE_GREEN_1;

static uint32_t elapsedTicks = 0U;

static uint32_t greenTime = DEFAULT_GREEN_TIME;
static uint32_t yellowTime = DEFAULT_YELLOW_TIME;

static TuningParameter selectedParameter = PARAM_GREEN_TIME;

/* Apply current traffic light state */
static void FSM_Apply_State(void)
{
    switch (currentState)
    {
        case STATE_GREEN_1:
            TRAFFIC_SetLight(TRAFFIC_1, LIGHT_GREEN);
            TRAFFIC_SetLight(TRAFFIC_2, LIGHT_RED);
            break;

        case STATE_YELLOW_1:
            TRAFFIC_SetLight(TRAFFIC_1, LIGHT_YELLOW);
            TRAFFIC_SetLight(TRAFFIC_2, LIGHT_RED);
            break;

        case STATE_GREEN_2:
            TRAFFIC_SetLight(TRAFFIC_1, LIGHT_RED);
            TRAFFIC_SetLight(TRAFFIC_2, LIGHT_GREEN);
            break;

        case STATE_YELLOW_2:
            TRAFFIC_SetLight(TRAFFIC_1, LIGHT_RED);
            TRAFFIC_SetLight(TRAFFIC_2, LIGHT_YELLOW);
            break;

        default:
            TRAFFIC_SetLight(TRAFFIC_1, LIGHT_RED);
            TRAFFIC_SetLight(TRAFFIC_2, LIGHT_RED);
            break;
    }
}

/* Get duration of current state */
static uint32_t FSM_Get_State_Duration(void)
{
    switch (currentState)
    {
        case STATE_GREEN_1:
        case STATE_GREEN_2:
            return greenTime;

        case STATE_YELLOW_1:
        case STATE_YELLOW_2:
            return yellowTime;

        default:
            return greenTime;
    }
}

/* Move to the next traffic light state */
static void FSM_Next_State(void)
{
    currentState++;

    if (currentState > STATE_YELLOW_2)
    {
        currentState = STATE_GREEN_1;
    }

    elapsedTicks = 0U;
    FSM_Apply_State();
}

/* Change operating mode */
static void FSM_Next_Mode(void)
{
    switch (currentMode)
    {
        case MODE_AUTO:
            currentMode = MODE_MANUAL;
            break;

        case MODE_MANUAL:
            currentMode = MODE_TUNING;
            selectedParameter = PARAM_GREEN_TIME;
            break;

        case MODE_TUNING:
        default:
            currentMode = MODE_AUTO;
            currentState = STATE_GREEN_1;
            elapsedTicks = 0U;
            FSM_Apply_State();
            break;
    }
}

/* Increase selected tuning parameter */
static void FSM_Increase_Parameter(void)
{
    if (selectedParameter == PARAM_GREEN_TIME)
    {
        if (greenTime + TIME_STEP <= MAX_GREEN_TIME)
        {
            greenTime += TIME_STEP;
        }
    }
    else
    {
        if (yellowTime + TIME_STEP <= MAX_YELLOW_TIME)
        {
            yellowTime += TIME_STEP;
        }
    }
}

/* Decrease selected tuning parameter */
static void FSM_Decrease_Parameter(void)
{
    if (selectedParameter == PARAM_GREEN_TIME)
    {
        if (greenTime >= MIN_GREEN_TIME + TIME_STEP)
        {
            greenTime -= TIME_STEP;
        }
    }
    else
    {
        if (yellowTime >= MIN_YELLOW_TIME + TIME_STEP)
        {
            yellowTime -= TIME_STEP;
        }
    }
}

/* Initialize FSM */
void FSM_Init(void)
{
    currentMode = MODE_AUTO;
    currentState = STATE_GREEN_1;

    elapsedTicks = 0U;

    greenTime = DEFAULT_GREEN_TIME;
    yellowTime = DEFAULT_YELLOW_TIME;

    selectedParameter = PARAM_GREEN_TIME;

    FSM_Apply_State();
}

/* Update automatic traffic light sequence */
void FSM_Update(void)
{
    if (currentMode != MODE_AUTO)
    {
        return;
    }

    elapsedTicks++;

    if (elapsedTicks >= FSM_Get_State_Duration())
    {
        FSM_Next_State();
    }
}

/* Handle button events */
void FSM_Handle_Buttons(void)
{
    uint8_t events = BUTTON_GetEvents();

    if (events & BUTTON_1)
    {
        FSM_Next_Mode();
    }

    if (currentMode == MODE_MANUAL)
    {
        if (events & BUTTON_2)
        {
            FSM_Next_State();
        }
    }
    else if (currentMode == MODE_TUNING)
    {
        if (events & BUTTON_2)
        {
            if (selectedParameter == PARAM_GREEN_TIME)
            {
                selectedParameter = PARAM_YELLOW_TIME;
            }
            else
            {
                selectedParameter = PARAM_GREEN_TIME;
            }
        }

        if (events & BUTTON_3)
        {
            FSM_Decrease_Parameter();
        }

        if (events & BUTTON_4)
        {
            FSM_Increase_Parameter();
        }
    }
}

/* Scheduler task */
void Task_Traffic_FSM(void)
{
    FSM_Update();
}

/* Getter functions */
TrafficMode FSM_Get_Mode(void)
{
    return currentMode;
}

TrafficState FSM_Get_State(void)
{
    return currentState;
}

uint32_t FSM_Get_Green_Time(void)
{
    return greenTime;
}

uint32_t FSM_Get_Yellow_Time(void)
{
    return yellowTime;
}

TuningParameter FSM_Get_Selected_Parameter(void)
{
    return selectedParameter;
}



