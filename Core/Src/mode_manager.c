/*
 * mode_manager.c
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#include "mode_manager.h"

#include "button.h"
#include "traffic_fsm.h"
#include "tuning.h"

static SystemMode_t current_mode;
static uint8_t show_sensor = 0U;

void ModeManager_Init(void)
{
    current_mode = MODE_AUTOMATIC;
    show_sensor = 0U;

    Tuning_Init();
    TrafficFSM_SetAutomatic();
}

SystemMode_t ModeManager_GetMode(void)
{
    return current_mode;
}

uint8_t ModeManager_IsSensorDisplay(void)
{
    return show_sensor;
}

void ModeManager_Update(void)
{
    uint8_t mode_pressed;
    uint8_t set_pressed;
    uint8_t up_pressed;
    uint8_t down_pressed;

    /*
     * Read each button event once.
     * Button_IsPressed() clears the event after reading.
     */
    mode_pressed = Button_IsPressed(BTN_MODE);
    set_pressed  = Button_IsPressed(BTN_SET);
    up_pressed   = Button_IsPressed(BTN_UP);
    down_pressed = Button_IsPressed(BTN_DOWN);

    switch (current_mode)
    {
        case MODE_AUTOMATIC:

            if (mode_pressed)
            {
                show_sensor = 0U;
                current_mode = MODE_MANUAL;
                TrafficFSM_SetManual();
            }
            else if (set_pressed)
            {
                show_sensor = !show_sensor;
            }

            (void)up_pressed;
            (void)down_pressed;

            break;

        case MODE_MANUAL:

            if (mode_pressed)
            {
                current_mode = MODE_TUNING;
                Tuning_Enter();
            }
            else if (up_pressed)
            {
                TrafficFSM_ManualToggle();
            }

            (void)set_pressed;
            (void)down_pressed;

            break;

        case MODE_TUNING:

            if (set_pressed)
            {
                Tuning_Commit();
            }

            if (up_pressed)
            {
                Tuning_Adjust(1);
            }

            if (down_pressed)
            {
                Tuning_Adjust(-1);
            }

            if (mode_pressed)
            {
                if (Tuning_Next())
                {
                    current_mode = MODE_AUTOMATIC;
                    TrafficFSM_SetAutomatic();
                }
            }

            break;

        default:

            show_sensor = 0U;
            current_mode = MODE_AUTOMATIC;
            TrafficFSM_SetAutomatic();

            break;
    }
}
