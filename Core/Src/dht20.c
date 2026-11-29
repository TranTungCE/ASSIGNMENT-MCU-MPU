/*
 * dht20.c
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#include "dht20.h"

extern I2C_HandleTypeDef hi2c1;

#define DHT20_ADDR (0x38 << 1)

HAL_StatusTypeDef DHT20_Init(void)
{
    uint8_t cmd[3];

    cmd[0] = 0xBE;
    cmd[1] = 0x08;
    cmd[2] = 0x00;

    return HAL_I2C_Master_Transmit(
        &hi2c1,
        DHT20_ADDR,
        cmd,
        3,
        100
    );
}

HAL_StatusTypeDef DHT20_Read(float *temperature, float *humidity)
{
    uint8_t cmd[3] = {0xAC, 0x33, 0x00};
    uint8_t data[7];

    HAL_StatusTypeDef status;

    status = HAL_I2C_Master_Transmit(
        &hi2c1,
        DHT20_ADDR,
        cmd,
        3,
        100
    );

    if (status != HAL_OK)
        return status;

    HAL_Delay(80);

    status = HAL_I2C_Master_Receive(
        &hi2c1,
        DHT20_ADDR,
        data,
        7,
        100
    );

    if (status != HAL_OK)
        return status;

    if ((data[0] & 0x80) != 0)
        return HAL_BUSY;

    uint32_t raw_humidity =
        ((uint32_t)data[1] << 12) |
        ((uint32_t)data[2] << 4) |
        ((data[3] >> 4) & 0x0F);

    uint32_t raw_temperature =
        ((uint32_t)(data[3] & 0x0F) << 16) |
        ((uint32_t)data[4] << 8) |
        data[5];

    *humidity =
        ((float)raw_humidity * 100.0f) / 1048576.0f;

    *temperature =
        ((float)raw_temperature * 200.0f) / 1048576.0f
        - 50.0f;

    return HAL_OK;
}
