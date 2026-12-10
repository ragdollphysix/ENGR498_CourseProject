/*
 * radar.c
 *
 *  Created on: Dec 9, 2026
 *      Author: funkg
 */

#include "radar.h"
#include "radarDMA.h"
#include "stm32l476xx.h"

void Radar_init(void)
{
    //make sure ADC is disabled before calibration
    if (ADC1->CR & (1UL << 0))
    {
        ADC1->CR |= (1UL << 1);

        while (ADC1->CR & (1UL << 0))
        {
            //wait for ADC to disable
        }
    }

    //single ended calibration
    ADC1->CR &= ~(1UL << 30);

    //start ADC calibration
    ADC1->CR |= (1UL << 31);

    while (ADC1->CR & (1UL << 31))
    {
        //wait for calibration to finish
    }

    //configure DMA
    RadarDMA_init();
}

void Radar_Start(void)
{
	//enable ADC DMA requests and circular DMA mode
	ADC1->CFGR &= ~((1UL << 0) | (1UL << 1));
	ADC1->CFGR |= (1UL << 0) | (1UL << 1);

	//start DMA before allowing ADC conversions
	RadarDMA_Start();

	//clear ADC ready flag
	ADC1->ISR = (1UL << 0);

	//enable ADC1
	ADC1->CR |= (1UL << 0);

	while ((ADC1->ISR & (1UL << 0)) == 0UL)
	{
		//wait for ADC to get ready
	}

	//arm ADC for TIM6 external trigger
	ADC1->CR |= (1UL << 2);

	//reset and clear TIM6 status reg
	TIM6->CNT = 0;
	TIM6->SR &= ~(1UL << 0);

	//start TIM6
	TIM6->CR1 |= (1UL << 0);
}

void Radar_Stop(void)
{
	//stop TIM6 first so no new ADC conversions occur
	TIM6->CR1 &= ~(1UL << 0);

	/*stop active ADC conversions
	* ADSTART = bit 2
	* ADSTP = bit 4
	*/
	if (ADC1->CR & (1UL << 2))
	{
		ADC1->CR |= (1UL << 4);

		while (ADC1->CR & (1UL << 2))
		{
			//wait for ADC conversion to stop
		}
	}

	/*
	 * disable ADC1
	 * ADEN = bit 0
	 * ADDIS = bit 1
	 */
	if (ADC1->CR & (1UL << 0))
	{
		ADC1->CR |= (1UL << 1);

		while (ADC1->CR & (1UL << 0))
		{
			//wait for ADC to disable
		}
	}

	RadarDMA_Stop();
}

volatile uint16_t *Radar_GetAdcBuffer(void)
{
	return RadarDMA_getBuffer();
}
