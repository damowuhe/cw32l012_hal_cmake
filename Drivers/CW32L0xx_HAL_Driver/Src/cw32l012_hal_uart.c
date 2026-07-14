/**
  ******************************************************************************
  * @file    cw32l012_hal_uart.c
  * @brief   UART HAL module driver — direct register operations
  ******************************************************************************
  */

#include "cw32l012_hal_uart.h"
#include "cw32l012_hal_rcc.h"

/* CR1 bit definitions (from cw32l012.h) */
#define UART_CR1_SOURCE_PCLK    (1UL << 12)   /* SOURCE = 01 = PCLK */
#define UART_CR1_OVER_16        (0UL << 9)    /* OVER = 00 = 16x sampling */
#define UART_CR1_RXEN           (1UL << 1)
#define UART_CR1_TXEN           (1UL << 0)

HAL_StatusTypeDef HAL_UART_Init(UART_HandleTypeDef *huart)
{
  uint32_t pclk;
  uint32_t brri;

  if (huart == NULL || huart->Instance == NULL) return HAL_ERROR;

  /* Get PCLK frequency */
  pclk = HAL_RCC_GetPCLK1Freq();
  if (pclk == 0U) return HAL_ERROR;

  /* Calculate baud rate divider: PCLK / (16 * BaudRate) */
  brri = pclk / (16U * huart->Init.BaudRate);
  if (brri == 0U || brri > 0xFFFFU) return HAL_ERROR;

  /* Enable UART clock (APBRST defaults to released, per official SDK) */
  switch ((uint32_t)huart->Instance)
  {
    case UART1_BASE: __HAL_RCC_UART1_CLK_ENABLE(); break;
    case UART2_BASE: __HAL_RCC_UART2_CLK_ENABLE(); break;
    case UART3_BASE: __HAL_RCC_UART3_CLK_ENABLE(); break;
    default: return HAL_ERROR;
  }

  /* Call MSP for GPIO / NVIC */
  HAL_UART_MspInit(huart);

  /* Configure UART — 8N1, PCLK, 16x oversampling */
  huart->Instance->CR1 = UART_CR1_SOURCE_PCLK | UART_CR1_OVER_16
                       | UART_CR1_TXEN | UART_CR1_RXEN;

  /* Set baud rate */
  huart->Instance->BRRI = (uint16_t)brri;
  huart->Instance->BRRF = 0U;

  huart->gState  = 0x20U;  /* ready */
  huart->RxState = 0x20U;  /* ready */
  return HAL_OK;
}

HAL_StatusTypeDef HAL_UART_DeInit(UART_HandleTypeDef *huart)
{
  if (huart == NULL || huart->Instance == NULL) return HAL_ERROR;
  huart->Instance->CR1 = 0U;
  HAL_UART_MspDeInit(huart);
  huart->gState = 0x00U;
  return HAL_OK;
}

HAL_StatusTypeDef HAL_UART_Transmit(UART_HandleTypeDef *huart,
                                     const uint8_t *pData, uint16_t Size,
                                     uint32_t Timeout)
{
  uint32_t tickstart = HAL_GetTick();

  if (huart == NULL || pData == NULL || Size == 0U) return HAL_ERROR;

  while (Size > 0U)
  {
    /* Wait for TXE (transmit data register empty) */
    while (!(huart->Instance->ISR & 0x01U))
    {
      if ((Timeout != HAL_MAX_DELAY) && ((HAL_GetTick() - tickstart) > Timeout))
        return HAL_TIMEOUT;
    }
    huart->Instance->TDR = *pData++;
    Size--;
  }

  /* Wait for TX complete */
  while (huart->Instance->ISR & (1UL << 14))
  {
    if ((Timeout != HAL_MAX_DELAY) && ((HAL_GetTick() - tickstart) > Timeout))
      return HAL_TIMEOUT;
  }

  return HAL_OK;
}

HAL_StatusTypeDef HAL_UART_Receive(UART_HandleTypeDef *huart,
                                    uint8_t *pData, uint16_t Size,
                                    uint32_t Timeout)
{
  uint32_t tickstart = HAL_GetTick();

  if (huart == NULL || pData == NULL || Size == 0U) return HAL_ERROR;

  while (Size > 0U)
  {
    while (!(huart->Instance->ISR & (1UL << 2)))
    {
      if ((Timeout != HAL_MAX_DELAY) && ((HAL_GetTick() - tickstart) > Timeout))
        return HAL_TIMEOUT;
    }
    *pData++ = (uint8_t)(huart->Instance->RDR & 0xFFU);
    huart->Instance->ICR = (uint16_t)(~(1UL << 2));
    Size--;
  }

  return HAL_OK;
}

HAL_StatusTypeDef HAL_UART_Transmit_IT(UART_HandleTypeDef *huart,
                                        const uint8_t *pData, uint16_t Size)
{
  if (huart == NULL || pData == NULL || Size == 0U) return HAL_ERROR;
  huart->pTxBuffPtr = pData;
  huart->TxXferSize  = Size;
  huart->gState      = 0x21U;  /* busy TX */
  huart->Instance->IER |= 0x01U;  /* enable TXE interrupt */
  return HAL_OK;
}

HAL_StatusTypeDef HAL_UART_Receive_IT(UART_HandleTypeDef *huart,
                                       uint8_t *pData, uint16_t Size)
{
  if (huart == NULL || pData == NULL || Size == 0U) return HAL_ERROR;
  huart->pRxBuffPtr = pData;
  huart->RxXferSize  = Size;
  huart->RxState     = 0x22U;  /* busy RX */
  huart->Instance->ICR = 0xFFFFU;  /* clear all flags */
  huart->Instance->IER |= (1UL << 2);  /* enable RC interrupt */
  return HAL_OK;
}

void HAL_UART_IRQHandler(UART_HandleTypeDef *huart)
{
  uint32_t isr = huart->Instance->ISR;

  /* Receive complete */
  if ((isr & (1UL << 2)) && (huart->Instance->IER & (1UL << 2)))
  {
    huart->Instance->ICR = (uint16_t)(~(1UL << 2));
    if (huart->RxXferSize > 0U)
    {
      *huart->pRxBuffPtr++ = (uint8_t)(huart->Instance->RDR & 0xFFU);
      huart->RxXferSize--;
      if (huart->RxXferSize == 0U)
      {
        huart->Instance->IER &= (uint16_t)(~(1UL << 2));
        huart->RxState = 0x20U;
      }
    }
  }

  /* TX empty — send next byte */
  if ((isr & 0x01U) && (huart->Instance->IER & 0x01U))
  {
    if (huart->TxXferSize > 0U)
    {
      huart->Instance->TDR = *huart->pTxBuffPtr++;
      huart->TxXferSize--;
    }
    else
    {
      huart->Instance->IER &= (uint16_t)(~0x01U);
      huart->gState = 0x20U;
    }
  }
}

__WEAK void HAL_UART_MspInit(UART_HandleTypeDef *huart)   { UNUSED(huart); }
__WEAK void HAL_UART_MspDeInit(UART_HandleTypeDef *huart) { UNUSED(huart); }
