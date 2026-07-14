/**
  ******************************************************************************
  * @file    tim.h
  * @brief   TIM1 (ATIM) initialization header
  ******************************************************************************
  */
#ifndef __TIM_H
#define __TIM_H
#ifdef __cplusplus
extern "C" {
#endif
#include "main.h"
extern TIM_HandleTypeDef htim1;
void MX_TIM1_Init(void);
#ifdef __cplusplus
}
#endif
#endif
