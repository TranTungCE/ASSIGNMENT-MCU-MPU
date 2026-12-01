/*
 * dht20.c
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#include "dht20.h"

extern I2C_HandleTypeDef hi2c1;

#define DHT20_ADDR      (0x38 << 1)

#define DHT20_CMD_INIT  0xBE
#define DHT20_CMD_MEASURE 0xAC
#define DHT20_CMD_RESET 0xBA

HAL_StatusTypeDef DHT20_Init(void)
{
    uint8_t cmd[3];
    uint8_t status;

    HAL_StatusTypeDef ret;

    ret = HAL_I2C_IsDeviceReady(&hi2c1,
                                DHT20_ADDR,
                                3,
                                100);

    if (ret != HAL_OK)
        return ret;

    HAL_Delay(40);

    HAL_I2C_Master_Receive(&hi2c1,
                           DHT20_ADDR,
                           &status,
                           1,
                           100);

    if ((status & 0x18) != 0x18)
    {
        cmd[0] = DHT20_CMD_INIT;
        cmd[1] = 0x08;
        cmd[2] = 0x00;

        HAL_I2C_Master_Transmit(&hi2c1,
                                DHT20_ADDR,
                                cmd,
                                3,
                                100);

        HAL_Delay(10);
    }

    return HAL_OK;
}

HAL_StatusTypeDef DHT20_Read(DHT20_Data_t *data)
{
    uint8_t cmd[3];
    uint8_t rx[7];

    uint32_t raw_humidity;
    uint32_t raw_temperature;

    HAL_StatusTypeDef ret;

    cmd[0] = DHT20_CMD_MEASURE;
    cmd[1] = 0x33;
    cmd[2] = 0x00;

    ret = HAL_I2C_Master_Transmit(&hi2c1,
                                  DHT20_ADDR,
                                  cmd,
                                  3,
                                  100);

    if (ret != HAL_OK)
        return ret;

    HAL_Delay(80);

    ret = HAL_I2C_Master_Receive(&hi2c1,
                                 DHT20_ADDR,
                                 rx,
                                 7,
                                 100);

    if (ret != HAL_OK)
        return ret;

    if (rx[0] & 0x80)
        return HAL_BUSY;

    raw_humidity =
        ((uint32_t)rx[1] << 12) |
        ((uint32_t)rx[2] << 4) |
        ((uint32_t)(rx[3] >> 4));

    raw_temperature =
        (((uint32_t)rx[3] & 0x0F) << 16) |
        ((uint32_t)rx[4] << 8) |
        rx[5];

    data->humidity =
        ((float)raw_humidity * 100.0f) / 1048576.0f;

    data->temperature =
        ((float)raw_temperature * 200.0f) / 1048576.0f
        - 50.0f;

    return HAL_OK;
}
