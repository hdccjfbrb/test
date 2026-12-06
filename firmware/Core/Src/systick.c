/**
 ******************************************************************************
 * @file    Core/Src/systick.c
 * @brief   Free running 1 ms tick (SysTick) and blocking delay.
 *
 * SysTick is clocked from AXI clock / 8 (= 25 MHz at 400 MHz CPU) so the tick
 * is correct regardless of the AXI divider configuration.
 ******************************************************************************
 */

#include "main.h"

static volatile uint32_t s_tick_ms;

void SysTick_Handler(void)
{
  s_tick_ms++;
}

void systick_init(void)
{
  /* reload = (AXI / 8) / 1000 - 1 = 24999 @ 200 MHz AXI */
  SysTick_Config(HAL_RCC_GetHCLKFreq() / 8U / 1000U);
  NVIC_SetPriority(SysTick_IRQn, TICK_INT_PRIORITY);
}

uint32_t systick_get(void)
{
  return s_tick_ms;
}

void delay_ms(uint32_t ms)
{
  uint32_t start = s_tick_ms;
  while ((s_tick_ms - start) < ms) {
    __WFI();
  }
}

/* HAL time base: HAL_Delay / timeouts. HAL_Init() enables SysTick itself, but
 * we drive it from systick_init() to keep full control over the priority. */
HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
{
  (void)TickPriority;
  systick_init();
  return HAL_OK;
}

uint32_t HAL_GetTick(void)
{
  return s_tick_ms;
}

void HAL_Delay(uint32_t Delay)
{
  delay_ms(Delay);
}
