/*
 * dht20.c
 *
 *  Created on: Nov 28, 2026
 *      Author: LAPTOP
 */

#include "dht20.h"

#define DHT20_CMD_TRIGGER 0xACU

static I2C_HandleTypeDef *dht20_i2c = NULL;

static float dht20_temperature = 0.0f;
static float dht20_humidity = 0.0f;
static uint8_t dht20_ready = 0U;

typedef enum
{
    DHT20_IDLE = 0,
    DHT20_WAIT
} DHT20_State;

static DHT20_State dht20_state = DHT20_IDLE;
static uint32_t dht20_start_tick = 0U;
static uint32_t dht20_last_tick = 0U;

static uint8_t DHT20_CRC8(const uint8_t *data, uint8_t length)
{
    uint8_t crc = 0xFFU;

    for (uint8_t i = 0U; i < length; i++)
    {
        crc ^= data[i];

        for (uint8_t j = 0U; j < 8U; j++)
        {
            if (crc & 0x80U)
                crc = (uint8_t)((crc << 1U) ^ 0x31U);
            else
                crc <<= 1U;
        }
    }

    return crc;
}

void DHT20_Init(I2C_HandleTypeDef *hi2c)
{
    uint8_t command = 0xBAU;

    dht20_i2c = hi2c;
    dht20_temperature = 0.0f;
    dht20_humidity = 0.0f;
    dht20_ready = 0U;
    dht20_state = DHT20_IDLE;
    dht20_last_tick = HAL_GetTick();

    /*
     * DHT20 is normally ready after power-up.
     * 0xBA is the reset command; if the device does not need reset,
     * an ACK is harmless on a normal DHT20.
     */
    HAL_I2C_Master_Transmit(dht20_i2c,
                            DHT20_I2C_ADDR,
                            &command,
                            1U,
                            100U);

    HAL_Delay(20U);
}

static HAL_StatusTypeDef DHT20_StartMeasurement(void)
{
    uint8_t command[3];

    command[0] = DHT20_CMD_TRIGGER;
    command[1] = 0x33U;
    command[2] = 0x00U;

    return HAL_I2C_Master_Transmit(dht20_i2c,
                                   DHT20_I2C_ADDR,
                                   command,
                                   3U,
                                   100U);
}

static HAL_StatusTypeDef DHT20_ReadMeasurement(void)
{
    uint8_t data[7];

    if (HAL_I2C_Master_Receive(dht20_i2c,
                               DHT20_I2C_ADDR,
                               data,
                               7U,
                               100U) != HAL_OK)
    {
        return HAL_ERROR;
    }

    if (data[0] & 0x80U)
        return HAL_BUSY;

    if (DHT20_CRC8(data, 6U) != data[6])
        return HAL_ERROR;

    uint32_t raw_humidity =
        ((uint32_t)data[1] << 12U) |
        ((uint32_t)data[2] << 4U) |
        ((uint32_t)data[3] >> 4U);

    uint32_t raw_temperature =
        ((uint32_t)(data[3] & 0x0FU) << 16U) |
        ((uint32_t)data[4] << 8U) |
        (uint32_t)data[5];

    dht20_humidity =
        ((float)raw_humidity * 100.0f) / 1048576.0f;

    dht20_temperature =
        ((float)raw_temperature * 200.0f) / 1048576.0f - 50.0f;

    dht20_ready = 1U;

    return HAL_OK;
}

void DHT20_Task(void)
{
    uint32_t now = HAL_GetTick();

    if (dht20_state == DHT20_IDLE)
    {
        if ((now - dht20_last_tick) >= 1000U)
        {
            if (DHT20_StartMeasurement() == HAL_OK)
            {
                dht20_start_tick = now;
                dht20_state = DHT20_WAIT;
            }
        }
    }
    else
    {
        if ((now - dht20_start_tick) >= 80U)
        {
            HAL_StatusTypeDef status = DHT20_ReadMeasurement();

            if (status != HAL_BUSY)
            {
                dht20_state = DHT20_IDLE;
                dht20_last_tick = now;
            }
        }
    }
}

float DHT20_GetTemperature(void)
{
    return dht20_temperature;
}

float DHT20_GetHumidity(void)
{
    return dht20_humidity;
}

uint8_t DHT20_IsReady(void)
{
    return dht20_ready;
}
