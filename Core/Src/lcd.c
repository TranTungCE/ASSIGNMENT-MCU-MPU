/*
 * lcd.c
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#include "lcd.h"

extern I2C_HandleTypeDef hi2c1;

static void lcd_write_nibble(uint8_t nibble)
{
    uint8_t data_t[2];
    data_t[0] = (nibble & 0xF0) | 0x0C; // en=1, rs=0, bl=1
    data_t[1] = (nibble & 0xF0) | 0x08; // en=0, rs=0, bl=1
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 2, 100);
}

static void lcd_send_cmd(uint8_t cmd)
{
    uint8_t data_u = (cmd & 0xF0);
    uint8_t data_l = ((cmd << 4) & 0xF0);
    uint8_t data_t[4];
    data_t[0] = data_u | 0x0C; // en=1, rs=0, bl=1
    data_t[1] = data_u | 0x08; // en=0, rs=0, bl=1
    data_t[2] = data_l | 0x0C; // en=1, rs=0, bl=1
    data_t[3] = data_l | 0x08; // en=0, rs=0, bl=1
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 100);
}

static void lcd_send_data(uint8_t data)
{
    uint8_t data_u = (data & 0xF0);
    uint8_t data_l = ((data << 4) & 0xF0);
    uint8_t data_t[4];
    data_t[0] = data_u | 0x0D; // en=1, rs=1, bl=1
    data_t[1] = data_u | 0x09; // en=0, rs=1, bl=1
    data_t[2] = data_l | 0x0D; // en=1, rs=1, bl=1
    data_t[3] = data_l | 0x09; // en=0, rs=1, bl=1
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 100);
}

void lcd_init(void)
{
    HAL_Delay(50);

    /* Bắt buộc chỉ gửi 1 nibble (4-bit) cho chuỗi đồng bộ 8-bit -> 4-bit */
    lcd_write_nibble(0x30);
    HAL_Delay(5);
    lcd_write_nibble(0x30);
    HAL_Delay(1);
    lcd_write_nibble(0x30);
    HAL_Delay(1);
    lcd_write_nibble(0x20); // Chuyển sang 4-bit
    HAL_Delay(1);

    /* Từ đây LCD đã ở chế độ 4-bit, dùng lcd_send_cmd (2 nibble) bình thường */
    lcd_send_cmd(0x28); // 4-bit, 2 dòng, font 5x8
    lcd_send_cmd(0x08); // Tắt hiển thị
    lcd_send_cmd(0x01); // Xóa màn hình
    HAL_Delay(2);
    lcd_send_cmd(0x06); // Tự động tăng con trỏ
    lcd_send_cmd(0x0C); // Bật hiển thị, tắt con trỏ
}

void lcd_clear(void)
{
    lcd_send_cmd(0x01);
    HAL_Delay(2);
}

void lcd_goto_XY(uint8_t row, uint8_t col)
{
    uint8_t address = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(address);
}

void lcd_send_string(char *str)
{
    while (*str)
    {
        lcd_send_data((uint8_t)*str++);
    }
}
