#include "main.h"
#include "GPIO_Setup.h"
#include "Interrupt_Configuration.h"
#include "Timer_Setup.h"
void SystemClock_Config(void);

int main(void)
{
    HAL_Init();

    SystemClock_Config();
    PORT_Init();//GPIOA INITIALIZATION. PA0,PA1 SET TO OUTPUT
    TIM1_Init();//TIM1 INITIALIZATION
    TIM2_Init();
    SET_INTERRUPT_PRIORITY(25, 0x00);
    SET_INTERRUPT_PRIORITY(28, 0x10);
    CLEAR_PENDING_INTERRUPTS();
    NVIC_ISER_ENABLE(25);
    NVIC_ISER_ENABLE(28);
    PIN_SET(MY_GPIOA,0);
    PIN_SET(MY_GPIOA,1);
    TIM1_Delay();//TURNING ON TIMER1
    TIM2_Delay();//TURNING ON TIMER2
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
