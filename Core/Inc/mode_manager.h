/*
 * mode_manager.h
 *
 *  Created on: Nov 30, 2026
 *      Author: LAPTOP
 */

#ifndef MODE_MANAGER_H
#define MODE_MANAGER_H

#include <stdint.h>

typedef enum
{
    MODE_AUTOMATIC = 0,
    MODE_MANUAL,
    MODE_TUNING
} SystemMode_t;

void ModeManager_Init(void);
void ModeManager_Update(void);

SystemMode_t ModeManager_GetMode(void);
uint8_t ModeManager_IsSensorDisplay(void);

#endif /* INC_MODE_MANAGER_H_ */
