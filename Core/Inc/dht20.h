/*
 * dht20.h
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#ifndef DHT20_H
#define DHT20_H

#include "main.h"

typedef struct
{
    float temperature;
    float humidity;
} DHT20_Data_t;

HAL_StatusTypeDef DHT20_Init(void);
HAL_StatusTypeDef DHT20_Read(DHT20_Data_t *data);

#endif /* INC_DHT20_H_ */
