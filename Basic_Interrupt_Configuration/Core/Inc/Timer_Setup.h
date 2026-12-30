/*
 * Timer_Setup.h
 *
 *  Created on: 30-Dec-2026
 *      Author: Dell
 */

#ifndef INC_TIMER_SETUP_H_
#define INC_TIMER_SETUP_H_
#include "GPIO_Setup.h"
typedef struct
{
	volatile uint32_t TIMx_CR1;
	volatile uint32_t TIMx_CR2;
	volatile uint32_t TIMx_SMCR;
	volatile uint32_t TIMx_DIER;
	volatile uint32_t TIMx_SR;
	volatile uint32_t TIMx_EGR;
	volatile uint32_t TIMx_CCMR1;
	volatile uint32_t TIMx_CCMR2;
	volatile uint32_t TIMx_CCER;
	volatile uint32_t TIMx_CNT;
	volatile uint32_t TIMx_PSC;
	volatile uint32_t TIMx_ARR;
	volatile uint32_t TIMx_RCR;
	volatile uint32_t TIMx_CCR1;
	volatile uint32_t TIMx_CCR2;
	volatile uint32_t TIMx_CCR3;
	volatile uint32_t TIMx_CCR4;
	volatile uint32_t TIMx_BDTR;
	volatile uint32_t TIMx_DCR;
	volatile uint32_t TIMx_DMAR;
}TIMx_Struct;
#define MY_TIM1_BASE_ADDRESS (0X40010000)
#define MY_TIM1 ((volatile TIMx_Struct*)(MY_TIM1_BASE_ADDRESS))
#define MY_RCC_BASE (0X40023800)
#define MY_APB2_OFFSET (0X44)
#define MY_RCC_APB2 ((volatile uint32_t*)(MY_RCC_BASE+MY_APB2_OFFSET))
void TIM1_CLOCK_Init(void)
{
	*MY_RCC_APB2|=(1U<<0);//ENABLING TIM1 CLOCK
}
#define MY_TIM2_BASE_ADDRESS (0X40000000)
#define MY_TIM2 ((volatile TIMx_Struct*)(MY_TIM2_BASE_ADDRESS))
#define MY_RCC_BASE (0X40023800)
#define MY_APB1_OFFSET (0X40)
#define MY_RCC_APB1 ((volatile uint32_t*)(MY_RCC_BASE+MY_APB1_OFFSET))
void TIM2_CLOCK_Init(void)
{
	*MY_RCC_APB1|=(1U<<0);//ENABLING TIM2 CLOCK
}

void TIM1_Init(void)
{
	TIM1_CLOCK_Init();
	MY_TIM1->TIMx_CR1&=~(1U<<4);//UPCOUNT MODE
	MY_TIM1->TIMx_CR1|=(1U<<2);//ONLY OVERFLOW OR DMA REQUEST MAKES UEV
	//ARPE BIT IS 0 MEANING RELOAD VALUE TAKES EFFECT AFTER FIRST UEV
	MY_TIM1->TIMx_PSC=1599U;//EVERY COUNT TAKES 100MICROSECONDS
	MY_TIM1->TIMx_ARR=4999U;//500MILLISECONDS DELAY
	MY_TIM1->TIMx_RCR=0U;//UEV GENERATED AFTER EVERY COUNT FINISHED
	MY_TIM1->TIMx_EGR |= (1U << 0);//TO RELOAD THE COUNTER
	MY_TIM1->TIMx_SR&=~(1U<<0);//CLEAR UIF FLAG AS SETTING EGR GENERATED UEV WHICH SETS UIF
	MY_TIM1->TIMx_DIER |= (1U<<0);//ENABLING UIE BIT
}
void TIM1_Delay(void)
{
	MY_TIM1->TIMx_CR1|=(1U<<0);//COUNTER ENABLE
}
void TIM2_Init(void)
{
	TIM2_CLOCK_Init();
	MY_TIM2->TIMx_CR1&=~(1U<<4);//UPCOUNT MODE
	MY_TIM2->TIMx_CR1|=(1U<<2);//ONLY OVERFLOW OR DMA REQUEST MAKES UEV
	//ARPE BIT IS 0 MEANING RELOAD VALUE TAKES EFFECT AFTER FIRST UEV
	MY_TIM2->TIMx_PSC=1599U;//EVERY COUNT TAKES 100MICROSECONDS
	MY_TIM2->TIMx_ARR=14999U;//1500MILLISECONDS DELAY
	MY_TIM2->TIMx_EGR |= (1U << 0);//TO RELOAD THE COUNTER
	MY_TIM2->TIMx_SR&=~(1U<<0);//CLEAR UIF FLAG AS SETTING EGR GENERATED UEV WHICH SETS UIF
	MY_TIM2->TIMx_DIER |= (1U<<0);//ENABLING UIE BIT
}
void TIM2_Delay(void)
{
	MY_TIM2->TIMx_CR1|=(1U<<0);//COUNTER ENABLE
}
void CLEAR_UIF(volatile TIMx_Struct* Timer)
{
	Timer->TIMx_SR &= ~(1U<<0);
}
uint8_t CHECK_TIM1_IRQ_SOURCE(void)
{
	uint8_t status=0U;
	if((((MY_TIM1->TIMx_SR>>0)&0X01)==1))
	{
		status=1U;
	}
	return status;
}
void TIM1_UP_TIM10_IRQHandler(void)
{
	if(CHECK_TIM1_IRQ_SOURCE())
	{
		PIN_TOGGLE(MY_GPIOA,0);
		CLEAR_UIF(MY_TIM1);


	}
}
void TIM2_IRQHandler(void)
{
	PIN_TOGGLE(MY_GPIOA,1);
	CLEAR_UIF(MY_TIM2);
}


#endif /* INC_TIMER_SETUP_H_ */
