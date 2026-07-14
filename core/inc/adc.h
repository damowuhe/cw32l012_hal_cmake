/**
  ******************************************************************************
  * @file    adc.h
  * @brief   ADC1 initialization header
  ******************************************************************************
  */
#ifndef __ADC_H
#define __ADC_H
#ifdef __cplusplus
extern "C" {
#endif
#include "main.h"
extern ADC_HandleTypeDef hadc1;
void MX_ADC1_Init(void);
#ifdef __cplusplus
}
#endif
#endif
