/*
 * radar.c
 *
 *  Created on: Dec 9, 2026
 *      Author: funkg
 */

#include "radar.h"
#include "main.h"

static uint16_t radar_ADC_buffer[ADC_BUFFER_LENGTH];

extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim6;

void Radar_init(void)
{
	//enable peripheral clocks
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN; //GPIOC
	RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN; //DMA
	RCC->AHB2ENR |= RCC_AHB2ENR_ADCEN; //ADC1
	RCC->APB1ENR1 |= RCC_APB1ENR1_TIM6EN; //TIM6

	__DSB();

	//configure PC0 and PC1 as analog input
	GPIOC->MODER &= ~((3UL << 0*2) | (3UL << 1*2));
	GPIOC->MODER |= (3UL << 0*2) | (3UL << 1*2);

	//disable pullup and pulldown resistors
	GPIOC->PUPDR &= ~((3UL << 0*2) | (3UL << 1*2));

	//connect PC0 and PC1 to ADC analog circuit
	GPIOC->ASCR |= (1UL << 0) | (1UL << 1);

	//configure ADC clock
	//ADC clock = HCLK / 4
	//HCLK = 80MHz, ADC clock = 20 MHz
	ADC123_COMMON->CCR &= ~(3UL << 16);
	ADC123_COMMON->CCR |= (3UL << 16);

	if (ADC1->CR & (1UL << 0))
	{
		ADC1->CR |= (1UL << 1);

		while (ADC1->CR & (1UL << 0))
		{
			//wait for ADC to disable
		}
	}

	//exit deep power down mode and enable voltage regulator
	//ADVREGEN - bit 29
	//DEEPPWD - bit 28
	ADC1->CR &= ~(1UL << 29);
	ADC1->CR |= (1UL << 28);

	for (volatile uint32_t delay = 0; delay < 1000; delay++)
	{
		//delay to allow voltage regulator to start
	}

}
