/**
  ******************************************************************************
  * @file    spi.h
  * @brief   SPI1 initialization header
  ******************************************************************************
  */
#ifndef __SPI_H
#define __SPI_H
#ifdef __cplusplus
extern "C" {
#endif
#include "main.h"
extern SPI_HandleTypeDef hspi1;
void MX_SPI1_Init(void);
#ifdef __cplusplus
}
#endif
#endif
