/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : CW32L012 HAL blink + UART — STM32 CubeMX style
  ******************************************************************************
  */
#include "main.h"
#include "gpio.h"
#include "usart.h"

void SystemClock_Config(void);

int main(void)
{
  SystemClock_Config();
  HAL_Init();
  MX_GPIO_Init();
  MX_USART1_UART_Init();

  while (1)
  {
    HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
    HAL_UART_Transmit(&huart1, (const uint8_t *)"CW32L012 UART OK\r\n", 16, 1000);
    HAL_Delay(500);
  }
}

/**
  * @brief  Clock: HSI 96MHz, Flash 3WS
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /* Flash 3WS BEFORE raising HCLK to 96MHz */
  uint32_t cr2 = CW_SYSCTRL->CR2 & 0xFFFFU;
  cr2 &= ~(7UL << 4);
  cr2 |= (3UL << 4);               /* 3WS for 72~96MHz */
  CW_SYSCTRL->CR2 = 0x5A5A0000U | cr2;

  /* HSI DIV=1 → 96MHz */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState        = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDivider      = RCC_HSI_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    Error_Handler();

  /* SYSCLK=HSI, bus /1 */
  RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
    Error_Handler();
}

void Error_Handler(void) { __disable_irq(); while (1) {} }

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line) { (void)file; (void)line; while (1) {} }
#endif
