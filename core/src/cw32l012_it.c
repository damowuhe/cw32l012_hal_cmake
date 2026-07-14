/**
  ******************************************************************************
  * @file           : cw32l012_it.c — Interrupt handlers (STM32 CubeMX style)
  ******************************************************************************
  */
#include "main.h"
#include "cw32l012_it.h"

void SysTick_Handler(void)   { HAL_IncTick(); }

void NMI_Handler(void)       { while (1) {} }
void HardFault_Handler(void) { while (1) {} }
