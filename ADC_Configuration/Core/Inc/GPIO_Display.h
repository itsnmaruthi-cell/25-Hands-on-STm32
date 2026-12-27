/*
 * GPIO_Disaplay.h
 *
 *  Created on: 27-Dec-2026
 *      Author: Dell
 */

#ifndef INC_GPIO_DISPLAY_H_
#define INC_GPIO_DISPLAY_H_
#include "stdio.h"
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
#define MY_GPIOC ((volatile GPIO_Struct*)(0X40020800))
#define MY_GPIOB ((volatile GPIO_Struct*)(0X40020400))
#define MY_GPIOA ((volatile GPIO_Struct*)(0X40020000))
#define MY_RCC_BASE (0X40023800)
#define AHB1ENR_OFFSET (0X30U)
#define MY_RCC ((volatile uint32_t*)(MY_RCC_BASE+AHB1ENR_OFFSET))
void pinSetPortSet(volatile GPIO_Struct* PORT,uint8_t pinNumber)
{
	*MY_RCC &= ~(7U<<0);//CLEARING ALL RCC BITS FOR GPIOA,B,C
	if(PORT==(MY_GPIOC)){//GPIOC
		*MY_RCC|=(1U<<2);
	}
	else if(PORT==(MY_GPIOB))//GPIOB
	{
		*MY_RCC|=(1U<<1);
	}
	else{//GPIOA
		*MY_RCC|=(1U<<0);
	}
	PORT->MODER &= ~(3U<<(pinNumber*2U));//CLEARING BITS
	PORT->MODER |= (1U<<(pinNumber*2U));//SETTING PINS TO OUTPUT MODE
	PORT->OTYPER &= ~(1U<<pinNumber);//CLEARING BITS
	PORT->OSPEEDR &= ~(3U<<(pinNumber*2U));//CLEARING BITS
	PORT->PUPDR &= ~(3U<<(pinNumber*2U));//CLEARING BITS
}
void pinInit(void){

	for(uint8_t i=0U;i<8U;i++)
	{
		pinSetPortSet(MY_GPIOC,i);
	}
}
void checkBit(volatile GPIO_Struct* PORT,char Alphabet,uint8_t pinNumber)
{
	if((Alphabet>>pinNumber)&(0X01))
	{
		PORT->ODR |= (1U<<pinNumber);
	}
	else
	{
		PORT->ODR &= ~(1U<<pinNumber);
	}
}
void sendChar(volatile GPIO_Struct* PORT,char Alphabet)
{
	for(uint8_t i=0U;i<8U;i++)
	{
		checkBit(PORT, Alphabet,i);
	}
}
void displayCharacter(char* Alphabet)
{
	while(*Alphabet != '\0')
	{
		sendChar(MY_GPIOC,*Alphabet);
		Alphabet++;
		HAL_Delay(3000);
	}
}
void convert_to_String(uint8_t number)
{
	pinInit();
	char String_Number[9];
	sprintf(String_Number,"%d",number);
	displayCharacter(String_Number);
}


#endif /* INC_GPIO_DISPLAY_H_ */
