/**
 ******************************************************************************
 * @file    Core/Src/clock.c
 * @brief   System clock configuration.
 *
 *  HSE 25 MHz (WeAct crystal) -> PLL1 -> SYSCLK 400 MHz
 *     PLL1: M = 5, N = 160, P = 2, Q = 4, R = 2   (VCO = 800 MHz)
 *     CPU / AXI  : 400 MHz   (VOS0, FLASH 2 WS)
 *     HCLK       : 200 MHz   (AHB / 2)
 *     APB1..4    : 100 MHz   (APB  / 2, timers keep 200 MHz)
 *  SPI4 kernel clock: PCLK2 = 100 MHz (SPI4 / 10 -> 10 MHz SCK)
 *  SysTick: HCLK / 8 = 25 MHz -> 1 ms tick, works from any AXI clock.
 ******************************************************************************
 */

#include "main.h"

void clock_init(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /* LDO supply, VOS0 is required above 200 MHz */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);
  while (!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {
  }

  /* 25 MHz HSE -> 800 MHz VCO -> 400 MHz SYSCLK */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState       = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState       = RCC_HSI_OFF;
  RCC_OscInitStruct.CSIState       = RCC_CSI_OFF;
  RCC_OscInitStruct.PLL.PLLState   = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource  = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM       = 5;
  RCC_OscInitStruct.PLL.PLLN       = 160;
  RCC_OscInitStruct.PLL.PLLP       = 2;
  RCC_OscInitStruct.PLL.PLLQ       = 4;
  RCC_OscInitStruct.PLL.PLLR       = 2;
  RCC_OscInitStruct.PLL.PLLRGE     = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL  = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN   = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
    ERROR_HANDLER();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 |
                                RCC_CLOCKTYPE_D3PCLK1 | RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider  = RCC_SYSCLK_DIV1;   /* 400 MHz CPU */
  RCC_ClkInitStruct.AHBCLKDivider  = RCC_HCLK_DIV2;     /* 200 MHz AXI */
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) {
    ERROR_HANDLER();
  }

  HAL_RCC_EnableCSS(); /* clock security system */
}

uint32_t clock_get_cpu_freq(void)
{
  return HAL_RCC_GetHCLKFreq() / (READ_BIT(RCC->D1CFGR, RCC_D1CFGR_D1CPRE) ? 1U : 1U);
}
