/**
 ******************************************************************************
 * @file    Core/Src/tim.c
 * @brief   TIM1_CH2N - back light PWM for the on-board TFT (PE10).
 *
 *   TIM1 runs at 200 MHz (APB2 timer clock):
 *     PSC = 12-1, ARR = 1000-1  ->  ~16.7 kHz PWM, 0..999 duty.
 *   PE10 is the *inverted* output (CH2N): a larger compare value means a
 *   larger low-time, and for an active-low back light that means brighter.
 ******************************************************************************
 */

#include "board.h"

TIM_HandleTypeDef htim1;

void tim1_pwm_init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  __HAL_RCC_TIM1_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();

  htim1.Instance                   = TIM1;
  htim1.Init.Prescaler             = 12 - 1;
  htim1.Init.CounterMode           = TIM_COUNTERMODE_UP;
  htim1.Init.Period                = 1000 - 1;
  htim1.Init.ClockDivision         = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter     = 0;
  htim1.Init.AutoReloadPreload     = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK) {
    ERROR_HANDLER();
  }

  sMasterConfig.MasterOutputTrigger  = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode      = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK) {
    ERROR_HANDLER();
  }

  sConfigOC.OCMode       = TIM_OCMODE_PWM1;
  sConfigOC.Pulse        = 0;
  sConfigOC.OCPolarity   = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity  = TIM_OCNPOLARITY_LOW;
  sConfigOC.OCFastMode   = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState  = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, LCD_BL_TIMER) != HAL_OK) {
    ERROR_HANDLER();
  }

  sBreakDeadTimeConfig.OffStateRunMode  = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel        = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime         = 0;
  sBreakDeadTimeConfig.BreakState       = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity    = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter      = 0;
  sBreakDeadTimeConfig.Break2State      = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity   = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter     = 0;
  sBreakDeadTimeConfig.AutomaticOutput  = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK) {
    ERROR_HANDLER();
  }

  /* PE10 -> TIM1_CH2N */
  GPIO_InitStruct.Pin       = GPIO_PIN_10;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF1_TIM1;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  if (HAL_TIMEx_PWMN_Start(&htim1, LCD_BL_TIMER) != HAL_OK) {
    ERROR_HANDLER();
  }
}

void board_backlight_set(uint32_t brightness)
{
  if (brightness > LCD_BRIGHTNESS_MAX) {
    brightness = LCD_BRIGHTNESS_MAX;
  }
  __HAL_TIM_SET_COMPARE(&htim1, LCD_BL_TIMER, brightness);
}
