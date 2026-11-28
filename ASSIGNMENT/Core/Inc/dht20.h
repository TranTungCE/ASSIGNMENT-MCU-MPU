/*
 * dht20.h
 *
 *  Created on: Nov 28, 2026
 *      Author: LAPTOP
 */

#ifndef DHT20_H
#define DHT20_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

#define DHT20_I2C_ADDR (0x38U << 1)

void DHT20_Init(I2C_HandleTypeDef *hi2c);
void DHT20_Task(void);

float DHT20_GetTemperature(void);
float DHT20_GetHumidity(void);
uint8_t DHT20_IsReady(void);

#endif /* INC_DHT20_H_ */
