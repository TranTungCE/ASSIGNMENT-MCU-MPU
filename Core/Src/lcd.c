/*
 * lcd.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "lcd.h"
#include <stdio.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDR (0x27 << 1)

#define LCD_BACKLIGHT 0x08
#define LCD_ENABLE    0x04
#define LCD_RS        0x01

static void LCD_Write4Bits(uint8_t data)
{
    uint8_t value = data | LCD_BACKLIGHT;

    HAL_I2C_Master_Transmit(
        &hi2c1,
        LCD_ADDR,
        &value,
        1,
        10
    );

    value |= LCD_ENABLE;

    HAL_I2C_Master_Transmit(
        &hi2c1,
        LCD_ADDR,
        &value,
        1,
        10
    );

    value &= ~LCD_ENABLE;

    HAL_I2C_Master_Transmit(
        &hi2c1,
        LCD_ADDR,
        &value,
        1,
        10
    );
}

static void LCD_SendByte(uint8_t data, uint8_t mode)
{
    uint8_t high = data & 0xF0;
    uint8_t low = (data << 4) & 0xF0;

    LCD_Write4Bits(high | mode);
    LCD_Write4Bits(low | mode);
}

static void LCD_SendCommand(uint8_t command)
{
    LCD_SendByte(command, 0);
}

static void LCD_SendData(uint8_t data)
{
    LCD_SendByte(data, LCD_RS);
}

void LCD_Init(void)
{
    HAL_Delay(50);

    LCD_Write4Bits(0x30);
    HAL_Delay(5);

    LCD_Write4Bits(0x30);
    HAL_Delay(1);

    LCD_Write4Bits(0x30);
    HAL_Delay(1);

    LCD_Write4Bits(0x20);
    HAL_Delay(1);

    LCD_SendCommand(0x28);
    LCD_SendCommand(0x0C);
    LCD_SendCommand(0x06);
    LCD_SendCommand(0x01);

    HAL_Delay(2);
}

void LCD_Clear(void)
{
    LCD_SendCommand(0x01);
    HAL_Delay(2);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t address;

    if (row == 0)
        address = 0x80 + col;
    else
        address = 0xC0 + col;

    LCD_SendCommand(address);
}

void LCD_SendString(char *str)
{
    while (*str)
    {
        LCD_SendData(*str++);
    }
}

void LCD_SendNumber(int number)
{
    char buffer[16];

    sprintf(buffer, "%d", number);

    LCD_SendString(buffer);
}

void LCD_SendFloat(float number)
{
    char buffer[16];

    sprintf(buffer, "%.1f", number);

    LCD_SendString(buffer);
}
