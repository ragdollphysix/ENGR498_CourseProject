/*
 * radar.h
 *
 *  Created on: Dec 9, 2026
 *      Author: funkg
 */

#ifndef INC_RADAR_H_
#define INC_RADAR_H_

#define ADC_BUFFER_LENGTH 256U

void Radar_init(void);
void Radar_Start(void);
void Radar_Stop(void);

uint16_t *Radar_GetAdcBuffer(void);

#endif /* INC_RADAR_H_ */
