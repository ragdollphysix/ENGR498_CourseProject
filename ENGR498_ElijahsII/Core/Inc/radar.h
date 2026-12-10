/*
 * radar.h
 *
 *  Created on: Dec 9, 2026
 *      Author: funkg
 */

#ifndef INC_RADAR_H_
#define INC_RADAR_H_

#include "stm32l476xx.h"

void Radar_init(void);
void Radar_Start(void);
void Radar_Stop(void);

volatile uint16_t *Radar_GetAdcBuffer(void);

#endif /* INC_RADAR_H_ */
