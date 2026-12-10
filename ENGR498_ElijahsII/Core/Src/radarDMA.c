/*
 * radarDMA.c
 *
 *  Created on: Dec 9, 2026
 *      Author: funkg
 */
#include "stm32l476xx.h"
#include "radarDMA.h"

static volatile uint16_t radar_adc_buffer[RADAR_ADC_BUFFER_LENGTH];

void RadarDMA_init(void)
{
	//disable DMA1 Channel1
	DMA1_Channel1->CCR &= ~(1UL << 0);

	while (DMA1_Channel1->CCR & (1UL << 0))
	{
		//wait for DMA to disable
	}

	//clear DMA1 Channel 1 flags
	DMA1->IFCR = (15UL << 0);

	//set ADC1 as source
	DMA1_Channel1->CPAR = (uint32_t)&ADC1->DR;

	//set radar_adc_buffer as destination
	DMA1_Channel1->CMAR = (uint32_t)radar_adc_buffer;

	//configure number of transfers
	DMA1_Channel1->CNDTR = RADAR_ADC_BUFFER_LENGTH;

}

volatile uint16_t *RadarDMA_getBuffer(void)
{
	return radar_adc_buffer;
}

void RadarDMA_Start(void)
{
	//clear any flags sticking around
	DMA1->IFCR = (15UL << 0);

	//reload trasnfer count
	DMA1_Channel1->CNDTR = RADAR_ADC_BUFFER_LENGTH;

	//enable DMA1 Channel 1
	DMA1_Channel1->CCR |= (1UL << 0);
}

void RadarDMA_Stop(void)
{
	//disable DMA1 Channel 1
	DMA1_Channel1->CCR &= ~(1UL << 0);

	while (DMA1_Channel1->CCR & (1UL << 0))
	{
		//wait for DMA to disable
	}

	DMA1->IFCR = (15UL << 0);
}
