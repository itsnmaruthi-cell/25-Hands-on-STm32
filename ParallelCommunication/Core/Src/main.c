#include "main.h"

void SystemClock_Config(void);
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
	pinSetPortSet(MY_GPIOC,0U);//simple for loop can be used
	pinSetPortSet(MY_GPIOC,1U);
	pinSetPortSet(MY_GPIOC,2U);
	pinSetPortSet(MY_GPIOC,3U);
	pinSetPortSet(MY_GPIOC,4U);
	pinSetPortSet(MY_GPIOC,5U);
	pinSetPortSet(MY_GPIOC,6U);
	pinSetPortSet(MY_GPIOC,7U);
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
	checkBit(PORT, Alphabet,0U);//simple for loop can be used
	checkBit(PORT, Alphabet,1U);
	checkBit(PORT, Alphabet,2U);
	checkBit(PORT, Alphabet,3U);
	checkBit(PORT, Alphabet,4U);
	checkBit(PORT, Alphabet,5U);
	checkBit(PORT, Alphabet,6U);
	checkBit(PORT, Alphabet,7U);
}
void displayCharacter(char Alphabet)
{
	sendChar(MY_GPIOC,Alphabet);
}
int main(void)
{
    HAL_Init();

    SystemClock_Config();
    pinInit();//Initializing
    displayCharacter('D');

    while (1)
    {

    }
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}

void Error_Handler(void)
{
    __disable_irq();

    while (1)
    {

    }
}

#ifdef USE_FULL_ASSERT

void assert_failed(uint8_t *file, uint32_t line)
{

}

#endif
