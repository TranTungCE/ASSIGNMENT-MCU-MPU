/*
 * lcd.h
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#ifndef LCD_H
#define LCD_H

#include "main.h"

void LCD_Init(void);
void LCD_Clear(void);

void LCD_SetCursor(uint8_t row, uint8_t col);

void LCD_SendString(char *str);

void LCD_SendNumber(int number);

void LCD_SendFloat(float number);

#endif /* INC_LCD_H_ */
