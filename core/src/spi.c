/**
  ******************************************************************************
  * @file    spi.c
  * @brief   SPI1 init — PA5=SCK, PA6=MISO, PA7=MOSI
  ******************************************************************************
  */
#include "spi.h"

SPI_HandleTypeDef hspi1;

void MX_SPI1_Init(void)
{
  hspi1.Instance               = CW_SPI1;
  hspi1.Init.Mode              = 0x00000001U;  /* Master */
  hspi1.Init.Direction         = 0x00000000U;  /* 2 Lines */
  hspi1.Init.DataSize          = 0x00000007U;  /* 8-bit */
  hspi1.Init.CLKPolarity       = 0x00000000U;  /* Low */
  hspi1.Init.CLKPhase          = 0x00000000U;  /* 1 Edge */
  hspi1.Init.NSS               = 0x00000001U;  /* Soft */
  hspi1.Init.BaudRatePrescaler = 0x00000000U;  /* /4 */
  hspi1.Init.FirstBit          = 0x00000000U;  /* MSB */
  if (HAL_SPI_Init(&hspi1) != HAL_OK) { Error_Handler(); }
}

void HAL_SPI_MspInit(SPI_HandleTypeDef *spiHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (spiHandle->Instance == CW_SPI1)
  {
    __HAL_RCC_SPI1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    /* PA5=SCK, PA7=MOSI (AF PP) */
    GPIO_InitStruct.Pin   = GPIO_PIN_5 | GPIO_PIN_7;
    GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(CW_GPIOA, &GPIO_InitStruct);
    /* PA6=MISO (input) */
    GPIO_InitStruct.Pin   = GPIO_PIN_6;
    GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    HAL_GPIO_Init(CW_GPIOA, &GPIO_InitStruct);
    /* AF: PA5/6/7 → AF0 (SPI1 default — no AF needed on some MCUs) */
  }
}

void HAL_SPI_MspDeInit(SPI_HandleTypeDef *spiHandle)
{
  if (spiHandle->Instance == CW_SPI1)
  {
    __HAL_RCC_SPI1_CLK_DISABLE();
    HAL_GPIO_DeInit(CW_GPIOA, GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7);
  }
}
