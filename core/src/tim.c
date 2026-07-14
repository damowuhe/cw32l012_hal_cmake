/**
  ******************************************************************************
  * @file    tim.c
  * @brief   TIM1 (ATIM) init — PA8=CH1, PWM output, 1kHz
  ******************************************************************************
  */
#include "tim.h"

TIM_HandleTypeDef htim1;

void MX_TIM1_Init(void)
{
  TIM_OC_InitTypeDef sConfigOC = {0};

  htim1.Instance               = (void *)CW_ATIM;
  htim1.Init.Prescaler         = 0;                /* PCLK=96MHz, /1 */
  htim1.Init.CounterMode       = 0x00000000U;      /* Up */
  htim1.Init.Period            = 95999;            /* 96M/96000=1kHz */
  htim1.Init.ClockDivision     = 0x00000000U;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = 0x00000000U;      /* Disable */
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK) { Error_Handler(); }

  sConfigOC.OCMode     = 0x00000006U;  /* PWM1 */
  sConfigOC.Pulse      = 48000;        /* 50% duty */
  sConfigOC.OCPolarity = 0x00000000U;  /* High */
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
    { Error_Handler(); }

  HAL_TIM_MspPostInit(&htim1);
}

void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *tim_pwmHandle)
{
  if (tim_pwmHandle->Instance == (void *)CW_ATIM)
  {
    __HAL_RCC_TIM1_CLK_ENABLE();
  }
}

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *timHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (timHandle->Instance == (void *)CW_ATIM)
  {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    /* PA8 — TIM1_CH1 (AF7) */
    GPIO_InitStruct.Pin   = GPIO_PIN_8;
    GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(CW_GPIOA, &GPIO_InitStruct);
    HAL_GPIO_ConfigAlternateFunction(CW_GPIOA, GPIO_PIN_8, GPIO_AF7);
  }
}

void HAL_TIM_PWM_MspDeInit(TIM_HandleTypeDef *tim_pwmHandle)
{
  if (tim_pwmHandle->Instance == (void *)CW_ATIM)
  {
    __HAL_RCC_TIM1_CLK_DISABLE();
  }
}
