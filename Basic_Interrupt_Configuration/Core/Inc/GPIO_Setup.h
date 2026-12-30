/*
 * GPIO_Setup.h
 *
 *  Created on: 30-Dec-2026
 *      Author: Dell
 */

#ifndef INC_GPIO_SETUP_H_
#define INC_GPIO_SETUP_H_
typedef struct{
	volatile uint32_t MODER;
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFRL;
	volatile uint32_t AFRH;
}GPIO_Struct;
#define MY_GPIOA ((volatile GPIO_Struct*)(0X40020000))
#define MY_RCC_BASE (0X40023800)
#define AHB1ENR_OFFSET (0X30U)
#define MY_RCC ((volatile uint32_t*)(MY_RCC_BASE+AHB1ENR_OFFSET))
void CLOCK_Init(void)
{
	*MY_RCC |= (1U<<0);//TURNING ON GPIOA CLOCK

}
void PIN_SET_OUTPUT_MODE(volatile GPIO_Struct* PORT,uint8_t pinNumber)
{
	*MY_RCC |= (1U<<0);//TURNING ON GPIOA CLOCK

	PORT->MODER &= ~(3U<<(pinNumber*2U));//CLEARING BITS
	PORT->MODER |= (1U<<(pinNumber*2U));//SETTING PINS TO OUTPUT MODE
	PORT->OTYPER &= ~(1U<<pinNumber);//CLEARING BITS
	PORT->OSPEEDR &= ~(3U<<(pinNumber*2U));//CLEARING BITS
	PORT->PUPDR &= ~(3U<<(pinNumber*2U));//CLEARING BITS
}
void PORT_Init(void)
{
	CLOCK_Init();
	for(uint8_t i=0U;i<2U;i++)
	{
		PIN_SET_OUTPUT_MODE(MY_GPIOA, i);
	}

}
void PIN_SET(volatile GPIO_Struct* PORT,uint8_t pinNumber)
{
	PORT->ODR |= (1U<<pinNumber);
}
void PIN_RESET(volatile GPIO_Struct* PORT,uint8_t pinNumber)
{
	PORT->ODR &= ~(1U<<pinNumber);
}
void PIN_TOGGLE(volatile GPIO_Struct* PORT,uint8_t pinNumber)
{
	PORT->ODR ^= (1U<<pinNumber);
}



#endif /* INC_GPIO_SETUP_H_ */
