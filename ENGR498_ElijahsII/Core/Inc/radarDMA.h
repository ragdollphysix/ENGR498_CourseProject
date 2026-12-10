/*
 * radarDMA.h
 *
 *  Created on: Dec 9, 2026
 *      Author: funkg
 */

#ifndef INC_RADARDMA_H_
#define INC_RADARDMA_H_

#include <stdint.h>

#define RADAR_ADC_BUFFER_LENGTH 256U

void RadarDMA_init(void);
void RadarDMA_Start(void);
void RadarDMA_Stop(void);

volatile uint16_t *RadarDMA_getBuffer(void);


#endif /* INC_RADARDMA_H_ */
