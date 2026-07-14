/**
  ******************************************************************************
  * @file    i2c.c
  * @brief   I2C1 init — PB6=SCL, PB7=SDA, 100kHz
  ******************************************************************************
  */
#include "i2c.h"

I2C_HandleTypeDef hi2c1;

void MX_I2C1_Init(void)
{
  hi2c1.Instance              = CW_I2C1;
  hi2c1.Init.ClockSpeed       = 100000;
  hi2c1.Init.DutyCycle        = 0x00000000U;
  hi2c1.Init.OwnAddress1      = 0;
  hi2c1.Init.AddressingMode   = 0x00000000U;  /* 7-bit */
  hi2c1.Init.DualAddressMode  = 0x00000000U;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK) { Error_Handler(); }
}

void HAL_I2C_MspInit(I2C_HandleTypeDef *i2cHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (i2cHandle->Instance == CW_I2C1)
  {
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /* PB6=SCL, PB7=SDA (AF OD) */
    GPIO_InitStruct.Pin   = GPIO_PIN_6 | GPIO_PIN_7;
    GPIO_InitStruct.Mode  = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(CW_GPIOB, &GPIO_InitStruct);
    /* AF4 = I2C1 for PB6/PB7 on CW32L012 */
    HAL_GPIO_ConfigAlternateFunction(CW_GPIOB, GPIO_PIN_6, GPIO_AF4);
    HAL_GPIO_ConfigAlternateFunction(CW_GPIOB, GPIO_PIN_7, GPIO_AF4);
    __HAL_RCC_I2C1_CLK_ENABLE();
  }
}

void HAL_I2C_MspDeInit(I2C_HandleTypeDef *i2cHandle)
{
  if (i2cHandle->Instance == CW_I2C1)
  {
    __HAL_RCC_I2C1_CLK_DISABLE();
    HAL_GPIO_DeInit(CW_GPIOB, GPIO_PIN_6);
    HAL_GPIO_DeInit(CW_GPIOB, GPIO_PIN_7);
  }
}
