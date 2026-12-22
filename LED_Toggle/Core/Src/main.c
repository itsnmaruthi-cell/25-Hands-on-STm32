
#include "main.h"

void SystemClock_Config(void);
#define MY_RCC_AHB1ENR_Offset (0x30)
#define MY_RCC (0x40023800)
#define MY_RCC_AHB1ENR ((volatile uint32_t*)(MY_RCC+MY_RCC_AHB1ENR_Offset))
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
#define MY_GPIOA_BASE (0X40020000)
#define MY_GPIOA ((GPIOA_Struct*)MY_GPIOA_BASE)
void turnOnClock(void);
void setPin(void);
void togglePinSixLED(void);
int main(void)
{
    HAL_Init();

    SystemClock_Config();
    turnOnClock();
    setPin();

    while (1)
    {
    	togglePinSixLED();
    	HAL_Delay(1000);
    }
}
void turnOnClock(void){
	*MY_RCC_AHB1ENR|=(1U<<0);//Turning ON clock for GPIOA
}
void setPin(void){
	GPIOA->MODER&=~(3U<<12);//CLEARING BITS 12-13
	GPIOA->MODER|=(1U<<12);//SETTING GPIOA PIN 6 TO OUTPUT
	GPIOA->OTYPER&=~(1U<<6);//SETTING OUTPUT TYPE TO NORMAL STATE
	GPIOA->OSPEEDR&=~(3U<<12);//SETTING PIN 6 OUTPUT TO LOW SPEED
	GPIOA->PUPDR &= ~(3U << 12);//SETTING NO PULL-UP/DOWN
}
void togglePinSixLED(void){
	GPIOA->ODR^=(1U<<6);//TOGGLING PIN 6 OF GPIOA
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
