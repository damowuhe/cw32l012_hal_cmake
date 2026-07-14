/**
  ******************************************************************************
  * @file    adc.c
  * @brief   ADC1 init — PA0=IN0, PA1=IN1, 12-bit single conversion
  ******************************************************************************
  */
#include "adc.h"

ADC_HandleTypeDef hadc1;

void MX_ADC1_Init(void)
{
  hadc1.Instance                   = CW_ADC1;
  hadc1.Init.ClockPrescaler        = 0x00000000U;  /* PCLK/2 */
  hadc1.Init.Resolution            = 0x00000000U;  /* 12-bit */
  hadc1.Init.DataAlign             = 0x00000000U;  /* Right align */
  hadc1.Init.ScanConvMode          = 0x00000000U;  /* Disable */
  hadc1.Init.ContinuousConvMode    = 0x00000000U;  /* Single */
  hadc1.Init.NbrOfConversion       = 1;
  if (HAL_ADC_Init(&hadc1) != HAL_OK) { Error_Handler(); }
}

void HAL_ADC_MspInit(ADC_HandleTypeDef *adcHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (adcHandle->Instance == CW_ADC1)
  {
    __HAL_RCC_ADC1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    /* PA0=ADC1_IN0, PA1=ADC1_IN1 (analog) */
    GPIO_InitStruct.Pin  = GPIO_PIN_0 | GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    HAL_GPIO_Init(CW_GPIOA, &GPIO_InitStruct);
  }
}

void HAL_ADC_MspDeInit(ADC_HandleTypeDef *adcHandle)
{
  if (adcHandle->Instance == CW_ADC1)
  {
    __HAL_RCC_ADC1_CLK_DISABLE();
    HAL_GPIO_DeInit(CW_GPIOA, GPIO_PIN_0 | GPIO_PIN_1);
  }
}
