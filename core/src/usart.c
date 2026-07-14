/**
  ******************************************************************************
  * @file    usart.c
  * @brief   USART1 init — PA9=TX, PA10=RX, 115200-8N1
  ******************************************************************************
  */
#include "usart.h"

UART_HandleTypeDef huart1;

void MX_USART1_UART_Init(void)
{
  huart1.Instance          = CW_UART1;
  huart1.Init.BaudRate     = 115200;
  huart1.Init.WordLength   = 0x00000000U;
  huart1.Init.StopBits     = UART_STOPBITS_1;
  huart1.Init.Parity       = UART_PARITY_NONE;
  huart1.Init.Mode         = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl    = 0x00000000U;
  huart1.Init.OverSampling = 0x00000000U;
  if (HAL_UART_Init(&huart1) != HAL_OK) { Error_Handler(); }
}

void HAL_UART_MspInit(UART_HandleTypeDef *uartHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (uartHandle->Instance == CW_UART1)
  {
    __HAL_RCC_USART1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* PA9 — UART1_TXD (AF1) - per manual §9.3.5 */
    HAL_GPIO_WritePin(CW_GPIOA, GPIO_PIN_9, GPIO_PIN_SET);  /* idle high */
    GPIO_InitStruct.Pin   = GPIO_PIN_9;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(CW_GPIOA, &GPIO_InitStruct);
    CW_GPIOA->AFRH = (CW_GPIOA->AFRH & ~(0xFU << 4)) | (1U << 4);  /* PA9 AF1 */

    /* PA10 — UART1_RXD (AF1) - per manual §9.3.5 */
    GPIO_InitStruct.Pin   = GPIO_PIN_10;
    GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull  = GPIO_PULLUP;  /* per official SDK */
    HAL_GPIO_Init(CW_GPIOA, &GPIO_InitStruct);
    CW_GPIOA->AFRH = (CW_GPIOA->AFRH & ~(0xFU << 8)) | (1U << 8);  /* PA10 AF1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef *uartHandle)
{
  if (uartHandle->Instance == CW_UART1)
  {
    __HAL_RCC_USART1_CLK_DISABLE();
    HAL_GPIO_DeInit(CW_GPIOA, GPIO_PIN_9 | GPIO_PIN_10);
  }
}
