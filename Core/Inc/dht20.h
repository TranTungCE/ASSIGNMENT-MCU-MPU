/*
 * dht20.h
 *
 *  Created on: Nov 29, 2026
 *      Author: LAPTOP
 */

#ifndef DHT20_H
#define DHT20_H

#include "main.h"

HAL_StatusTypeDef DHT20_Init(void);

HAL_StatusTypeDef DHT20_Read(float *temperature, float *humidity);

#endif /* INC_DHT20_H_ */
