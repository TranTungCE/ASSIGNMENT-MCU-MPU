/*
 * lcd.c
 *
 *  Created on: Nov 28, 2026
 *      Author: LAPTOP
 */

#include "lcd.h"
#include <string.h>

#define LCD_RS        0x01U
#define LCD_EN        0x04U
#define LCD_BACKLIGHT 0x08U

static I2C_HandleTypeDef *lcd_i2c = NULL;
static uint8_t lcd_backlight = LCD_BACKLIGHT;

static void LCD_WriteByte(uint8_t data)
{
    HAL_I2C_Master_Transmit(lcd_i2c, LCD_I2C_ADDR, &data, 1U, 100U);
}

static void LCD_PulseEnable(uint8_t data)
{
    LCD_WriteByte((uint8_t)(data | LCD_EN));
    HAL_Delay(1U);
    LCD_WriteByte((uint8_t)(data & (uint8_t)~LCD_EN));
    HAL_Delay(1U);
}

static void LCD_Write4Bits(uint8_t data)
{
    uint8_t value = (uint8_t)(data | lcd_backlight);
    LCD_WriteByte(value);
    LCD_PulseEnable(value);
}

static void LCD_Send(uint8_t value, uint8_t mode)
{
    LCD_Write4Bits((uint8_t)((value & 0xF0U) | mode));
    LCD_Write4Bits((uint8_t)(((value << 4U) & 0xF0U) | mode));
}

static void LCD_Command(uint8_t command)
{
    LCD_Send(command, 0U);

    if (command == 0x01U || command == 0x02U)
        HAL_Delay(2U);
}

static void LCD_Data(uint8_t data)
{
    LCD_Send(data, LCD_RS);
}

void LCD_Init(I2C_HandleTypeDef *hi2c)
{
    lcd_i2c = hi2c;
    lcd_backlight = LCD_BACKLIGHT;

    HAL_Delay(50U);

    LCD_Write4Bits(0x30U);
    HAL_Delay(5U);

    LCD_Write4Bits(0x30U);
    HAL_Delay(1U);

    LCD_Write4Bits(0x30U);
    HAL_Delay(1U);

    LCD_Write4Bits(0x20U);
    HAL_Delay(1U);

    LCD_Command(0x28U);
    LCD_Command(0x08U);
    LCD_Command(0x01U);
    LCD_Command(0x06U);
    LCD_Command(0x0CU);
}

void LCD_Clear(void)
{
    LCD_Command(0x01U);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t address = (row == 0U)
                    ? col
                    : (uint8_t)(0x40U + col);

    LCD_Command((uint8_t)(0x80U | address));
}

void LCD_Print(const char *str)
{
    if (str == NULL)
        return;

    while (*str != '\0')
        LCD_Data((uint8_t)*str++);
}

void LCD_PrintLine(uint8_t row, const char *str)
{
    char line[17];
    uint8_t i = 0U;

    for (i = 0U; i < 16U; i++)
        line[i] = ' ';

    line[16] = '\0';

    if (str != NULL)
    {
        for (i = 0U; i < 16U && str[i] != '\0'; i++)
            line[i] = str[i];
    }

    LCD_SetCursor(row, 0U);
    LCD_Print(line);
}

void LCD_Backlight(uint8_t state)
{
    lcd_backlight = state ? LCD_BACKLIGHT : 0U;
    LCD_WriteByte(lcd_backlight);
}

