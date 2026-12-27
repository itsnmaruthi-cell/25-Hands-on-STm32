/*
 * ADC_Driver.h
 *
 *  Created on: 27-Dec-2026
 *      Author: Dell
 */

#ifndef INC_ADC_DRIVER_H_
#define INC_ADC_DRIVER_H_
#define MY_RCC_BASE (0X40023800)
#define MY_APB2_OFFSET (0X44)
#define MY_RCC_APB2 ((volatile uint32_t*)(MY_RCC_BASE+MY_APB2_OFFSET))
typedef struct
{
	volatile uint32_t ADC_SR;
	volatile uint32_t ADC_CR1;
	volatile uint32_t ADC_CR2;
	volatile uint32_t ADC_SMPR1;
	volatile uint32_t ADC_SMPR2;
	volatile uint32_t ADC_JOFR1;
	volatile uint32_t ADC_JOFR2;
	volatile uint32_t ADC_JOFR3;
	volatile uint32_t ADC_JOFR4;
	volatile uint32_t ADC_HTR;
	volatile uint32_t ADC_LTR;
	volatile uint32_t ADC_SQR1;
	volatile uint32_t ADC_SQR2;
	volatile uint32_t ADC_SQR3;
	volatile uint32_t ADC_JQSR;
	volatile uint32_t ADC_JDR1;
	volatile uint32_t ADC_JDR2;
	volatile uint32_t ADC_JDR3;
	volatile uint32_t ADC_JDR4;
	volatile uint32_t ADC_DR;
}ADC_PERIPHERALS;
#define MY_ADC1_BASE (0X40012000)
#define MY_ADC1 ((volatile ADC_PERIPHERALS*)(MY_ADC1_BASE))
#define MY_ADC_CCR ((volatile uint32_t*)(0X40012304))
void clock_Init_ADC(void)
{
	*MY_RCC_APB2 |= (1U<<8);//ADC1 ENABLE BIT SETTING
}
void Conversion_Start(void){
	MY_ADC1->ADC_CR2 |=  (1U<<0);//AD ON
	MY_ADC1->ADC_CR2 &= ~(1U<<11);//RIGHT ALIGNEMENT
	MY_ADC1->ADC_CR2 |= (1U<<30);//START CONVERSION
}
void ADC_peripheral_Init(void)
{
	clock_Init_ADC();
	MY_ADC1->ADC_SQR3 &= ~(0X1F<<0);//CLEARING SQ1 BITS
	MY_ADC1->ADC_SQR3 |= (0X10<<0);//CHOOSING CHANNEL 16
	*MY_ADC_CCR &= ~(1U<<22);//CLEARING VBATE BIT
	*MY_ADC_CCR |= (1U<<23);//SETTING TEMPERATURE SENSOR BIT
	*MY_ADC_CCR &= ~(3U<<16);//SETTING PSC OF ADC TO 2
	//ADC PERIPHERAL NOW RECIEVES A CLOCK OF 8MHz (16/2)
	MY_ADC1->ADC_CR1 &= ~(3U<<24);
	MY_ADC1->ADC_CR1 |= (2U<<24);//8BIT ADC MODE(11 ADCCLK CYCLES)
	MY_ADC1->ADC_SMPR1 &= ~(7U<<18);
	MY_ADC1->ADC_SMPR1 |= (4U<<18);
	//84 CYCLES SAMPLING
	//EACH CYCLE TAKES 0.125MICROSEC AND MIN 10 MICROSEC NEEDED
	//SINGLE ADC OPERATION NOW TAKES 95 CYCLES
}
uint8_t ADC_Operation(void)
{
	for (volatile uint32_t i = 0; i < 25000; i++)
	{
		//APPROXIMATE DELAY JUST TO CLEAR START TIME OF SENSOR
	}
	Conversion_Start();
	while(!(((MY_ADC1->ADC_SR)>>1U)&0X01))
	{
		//WAIT TILL EOC FLAG IS SET
	}
	MY_ADC1->ADC_SR &= ~(1U<<4);//CLEARING STRT BIT
	uint8_t result=MY_ADC1->ADC_DR;
	return result;
}


#endif /* INC_ADC_DRIVER_H_ */
