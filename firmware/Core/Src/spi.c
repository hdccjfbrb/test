/**
 ******************************************************************************
 * @file    Core/Src/spi.c
 * @brief   SPI4 - 8 bit, master, mode 0 - drives the on-board ST7735S TFT.
 *
 *   PE12 -> SPI4_SCK   (AF5)
 *   PE14 -> SPI4_MOSI  (AF5)
 *   PE11 -> LCD_CS     (GPIO, active low)
 *   PE13 -> LCD_DC     (GPIO, 0 = command, 1 = data)
 *
 * SPI4 kernel clock = PCLK2 = 100 MHz, prescaler 8 -> 12.5 MHz SCK.
 * (The ST7735S is specified up to 15 MHz. 8 bit frames keep the single
 * byte transfers used by the LVGL driver cheap.)
 ******************************************************************************
 */

#include "board.h"
#include "libc_shim.h"   /* memset */

SPI_HandleTypeDef hspi4;

/* ---- low level, used by the display driver ----------------------------- */

void lcd_cs(uint8_t level)
{
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_11, level ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void lcd_dc(uint8_t level)
{
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_13, level ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void lcd_spi_write(const uint8_t *data, uint32_t len)
{
  while (len > 0U) {
    uint16_t chunk = (len > 0xFFFFU) ? 0xFFFFU : (uint16_t)len;
    if (HAL_SPI_Transmit(&hspi4, data, chunk, 1000U) != HAL_OK) {
      ERROR_HANDLER();
    }
    data += chunk;
    len  -= chunk;
  }
}

/* ---- initialisation ---------------------------------------------------- */

void spi4_init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_SPI4_CLK_ENABLE();

  /* SPI4 kernel clock = PCLK2 (100 MHz) */
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_SPI4;
  PeriphClkInit.Spi45ClockSelection  = RCC_SPI45CLKSOURCE_D2PCLK2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK) {
    ERROR_HANDLER();
  }

  /* GPIO: CS / DC as plain outputs, idle high */
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_11 | GPIO_PIN_13, GPIO_PIN_SET);
  GPIO_InitStruct.Pin   = GPIO_PIN_11 | GPIO_PIN_13;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /* GPIO: SCK / MOSI alternate function */
  GPIO_InitStruct.Pin       = GPIO_PIN_12 | GPIO_PIN_14;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF5_SPI4;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /* every field is written explicitly - never rely on zero-initialised .bss */
  memset(&hspi4, 0, sizeof(hspi4));
  hspi4.Instance                        = SPI4;
  hspi4.Init.Mode                       = SPI_MODE_MASTER;
  hspi4.Init.Direction                  = SPI_DIRECTION_1LINE; /* MOSI only   */
  hspi4.Init.DataSize                   = SPI_DATASIZE_8BIT;
  hspi4.Init.CLKPolarity                = SPI_POLARITY_LOW;
  hspi4.Init.CLKPhase                   = SPI_PHASE_1EDGE;
  hspi4.Init.NSS                        = SPI_NSS_SOFT;
  hspi4.Init.BaudRatePrescaler          = SPI_BAUDRATEPRESCALER_8;
  hspi4.Init.FirstBit                   = SPI_FIRSTBIT_MSB;
  hspi4.Init.TIMode                     = SPI_TIMODE_DISABLE;
  hspi4.Init.CRCCalculation             = SPI_CRCCALCULATION_DISABLE;
  hspi4.Init.CRCLength                  = SPI_CRC_LENGTH_DATASIZE;
  hspi4.Init.CRCPolynomial              = 0;
  hspi4.Init.NSSPMode                   = SPI_NSS_PULSE_DISABLE;
  hspi4.Init.NSSPolarity                = SPI_NSS_POLARITY_LOW;
  hspi4.Init.FifoThreshold              = SPI_FIFO_THRESHOLD_01DATA;
  hspi4.Init.TxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
  hspi4.Init.RxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
  hspi4.Init.MasterSSIdleness           = SPI_MASTER_SS_IDLENESS_00CYCLE;
  hspi4.Init.MasterInterDataIdleness    = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE;
  hspi4.Init.MasterReceiverAutoSusp     = SPI_MASTER_RX_AUTOSUSP_DISABLE;
  hspi4.Init.MasterKeepIOState          = SPI_MASTER_KEEP_IO_STATE_ENABLE;
  hspi4.Init.IOSwap                     = SPI_IO_SWAP_DISABLE;
  if (HAL_SPI_Init(&hspi4) != HAL_OK) {
    ERROR_HANDLER();
  }
}
