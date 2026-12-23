
#include "main.h"
#define MY_RCC_BASE (0X40023800)
#define MY_AHB1ENR_OFFSET (0X30)
#define MY_RCC ((volatile uint32_t*)(MY_RCC_BASE+MY_AHB1ENR_OFFSET))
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
}GPIOC_Struct;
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
}GPIOA_Struct;
#define MY_GPIOA_Base (0X40020000)
#define MY_GPIOC_Base (0X40020800)
#define MY_GPIOC ((volatile GPIOC_Struct*)(MY_GPIOC_Base))
#define MY_GPIOA ((volatile GPIOA_Struct*)(MY_GPIOA_Base))
void SystemClock_Config(void);
void Error_Handler(void);
void ClockInit(void);
void ConfigurePC13(void);
void ConfigurePA6(void);
int main(void)
{
    HAL_Init();

    SystemClock_Config();
    ClockInit();
    ConfigurePC13();
    ConfigurePA6();

    while (1)
    {
    	if(!(((GPIOC->IDR)>>13)&1U)){
    		GPIOA->ODR|=(1U<<6);
    	}
    	else{
    		GPIOA->ODR&=~(1U<<6);
    	}

    }
}
void ClockInit(void){
	*MY_RCC|=(1U<<0);//Initializing clock for GPIOA
	*MY_RCC|=(1U<<2);//Initializing clock for GPIOC
}
void ConfigurePC13(void){
	MY_GPIOC->MODER&=~(3U<<26);//Clearing bits and setting PC13 to input;
	MY_GPIOC->PUPDR&=~(3U<<26);
}
void ConfigurePA6(void){
	MY_GPIOA->MODER&=~(3U<<12);
	MY_GPIOA->MODER|=(1U<<12);
	MY_GPIOA->OTYPER&=~(1U<<6);
	MY_GPIOA->OSPEEDR&=~(3U<<12);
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

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK |
                                  RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 |
                                  RCC_CLOCKTYPE_PCLK2;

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
