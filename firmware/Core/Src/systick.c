/**
 ******************************************************************************
 * @file    Core/Src/systick.c
 * @brief   Free running 1 ms tick (SysTick) and blocking delay.
 *
 * SysTick uses the processor clock (CLKSOURCE = 1), i.e. the CPU frequency.
 * NOTE: the H7 core (Cortex-M7) does NOT support the /8 external reference
 * of older cores - writing "AHB/8" here would make the tick 8x too fast and
 * every ST7735 power-up delay 8x too short, which keeps the panel blank.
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
  /* SysTick_Config() sets CLKSOURCE = 1 (processor clock), so the reload must
   * be based on the *current* CPU clock. HAL_Init() calls HAL_InitTick()
   * before clock_init(), i.e. while the CPU still runs from HSI, so the value
   * has to be read from the RCC registers instead of a cached constant. */
  uint32_t cpu_hz = HAL_RCC_GetSysClockFreq();
  if (cpu_hz == 0U) {
    cpu_hz = HSI_VALUE;
  }
  if (SysTick_Config(cpu_hz / 1000U) != 0U) {
    ERROR_HANDLER();
  }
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
