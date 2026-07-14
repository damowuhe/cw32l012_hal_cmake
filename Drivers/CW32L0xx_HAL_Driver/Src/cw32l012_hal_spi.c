/**
  ******************************************************************************
  * @file    cw32l012_hal_spi.c
  * @brief   SPI HAL module driver — direct register operations
  ******************************************************************************
  */
#include "cw32l012_hal_spi.h"
#include "cw32l012_hal_rcc.h"

HAL_StatusTypeDef HAL_SPI_Init(SPI_HandleTypeDef *hspi)
{
  uint32_t cr1 = 0U;

  if (hspi == NULL || hspi->Instance == NULL) return HAL_ERROR;

  /* Enable SPI clock */
  if (hspi->Instance == CW_SPI1)
    __HAL_RCC_SPI1_CLK_ENABLE();

  /* CR1: master, 8-bit(WIDTH=4), CPOL=0, CPHA=0, soft NSS, MSB first, /4 prescaler */
  cr1 = (0x1UL << 0)     /* MSTR */
      | (0x4UL << 8)     /* 8-bit: WIDTH=4 (manual: bits=WIDTH+4) */
      | (0x1UL << 1)     /* SSM (software NSS) */
      | (0x0UL << 7)     /* MSB first */
      | (0x1UL << 24);   /* BR[0]=1 → PCLK/4 */
  hspi->Instance->CR1 = cr1;
  hspi->Instance->CR2 = (1UL << 0);  /* EN */
  hspi->State = 0x01U;
  return HAL_OK;
}

HAL_StatusTypeDef HAL_SPI_Transmit(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
  uint32_t tickstart = HAL_GetTick();
  if (hspi == NULL || pData == NULL || Size == 0U) return HAL_ERROR;
  while (Size--) {
    while (!(hspi->Instance->ISR & 0x01U)) { /* TXE */
      if ((Timeout != HAL_MAX_DELAY) && ((HAL_GetTick() - tickstart) > Timeout)) return HAL_TIMEOUT;
    }
    hspi->Instance->DR = *pData++;
  }
  while (hspi->Instance->ISR & (1UL << 8)) {} /* BUSY */
  return HAL_OK;
}

HAL_StatusTypeDef HAL_SPI_Receive(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
  uint32_t tickstart = HAL_GetTick();
  if (hspi == NULL || pData == NULL || Size == 0U) return HAL_ERROR;
  while (Size--) {
    hspi->Instance->DR = 0xFFU; /* dummy write to generate clock */
    while (!(hspi->Instance->ISR & 0x02U)) { /* RXNE */
      if ((Timeout != HAL_MAX_DELAY) && ((HAL_GetTick() - tickstart) > Timeout)) return HAL_TIMEOUT;
    }
    *pData++ = (uint8_t)hspi->Instance->DR;
  }
  return HAL_OK;
}

void HAL_SPI_IRQHandler(SPI_HandleTypeDef *hspi) { UNUSED(hspi); }
__WEAK void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi) { UNUSED(hspi); }
