/*
 * fsm_tuning.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "lcd.h"

static uint8_t tuning_index = 0;

static void display_tuning(void)
{
    LCD_Clear();

    LCD_SetCursor(0, 0);

    if (tuning_index == 0)
    {
        LCD_SendString("RED:");
        LCD_SendNumber(time_red);
    }
    else if (tuning_index == 1)
    {
        LCD_SendString("GREEN:");
        LCD_SendNumber(time_green);
    }
    else
    {
        LCD_SendString("AMBER:");
        LCD_SendNumber(time_amber);
    }

    LCD_SetCursor(1, 0);
    LCD_SendString("B2+ B3- B4OK");
}

void fsm_tuning_run(void)
{
    if (isButtonPressed(0))
    {
        system_mode = MODE_AUTOMATIC;

        automatic_state = AUTO_RED1_GREEN2;

        setTimer(0, time_green * 100);

        return;
    }

    if (isButtonPressed(1))
    {
        if (tuning_index == 0)
            time_red++;

        else if (tuning_index == 1)
            time_green++;

        else
            time_amber++;

        display_tuning();
    }

    if (isButtonPressed(2))
    {
        if (tuning_index == 0)
        {
            if (time_red > 1)
                time_red--;
        }
        else if (tuning_index == 1)
        {
            if (time_green > 1)
                time_green--;
        }
        else
        {
            if (time_amber > 1)
                time_amber--;
        }

        display_tuning();
    }

    if (isButtonPressed(3))
    {
        tuning_index++;

        if (tuning_index >= 3)
            tuning_index = 0;

        display_tuning();
    }
}
