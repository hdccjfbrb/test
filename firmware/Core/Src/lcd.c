/**
 ******************************************************************************
 * @file    Core/Src/lcd.c
 * @brief   ST7735S transport: commands and pixels over SPI4.
 *
 * The controller has no reset line on the WeAct board (LCD_RST is wired to the
 * MCU NRST), so the panel is re-initialised with a software reset (0x01).
 ******************************************************************************
 */

#include "board.h"
#include "lcd.h"

#define ST7735_CMD_SW_RESET      0x01U
#define ST7735_CMD_SLEEP_OUT     0x11U
#define ST7735_CMD_DISPLAY_OFF   0x28U
#define ST7735_CMD_DISPLAY_ON    0x29U
#define ST7735_CMD_CASET         0x2AU
#define ST7735_CMD_RASET         0x2BU
#define ST7735_CMD_RAMWR         0x2CU

void lcd_cmd(uint8_t cmd, const uint8_t *param, uint32_t param_len)
{
  lcd_cs(0);
  lcd_dc(0);
  lcd_spi_write(&cmd, 1);
  if (param_len > 0U) {
    lcd_dc(1);
    lcd_spi_write(param, param_len);
  }
  lcd_cs(1);
}

void lcd_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
  uint8_t buf[4];

  buf[0] = (uint8_t)(x0 >> 8);
  buf[1] = (uint8_t)(x0 & 0xFFU);
  buf[2] = (uint8_t)(x1 >> 8);
  buf[3] = (uint8_t)(x1 & 0xFFU);
  lcd_cmd(ST7735_CMD_CASET, buf, 4);

  buf[0] = (uint8_t)(y0 >> 8);
  buf[1] = (uint8_t)(y0 & 0xFFU);
  buf[2] = (uint8_t)(y1 >> 8);
  buf[3] = (uint8_t)(y1 & 0xFFU);
  lcd_cmd(ST7735_CMD_RASET, buf, 4);
}

void lcd_write_pixels_begin(void)
{
  uint8_t cmd = ST7735_CMD_RAMWR;
  lcd_cs(0);
  lcd_dc(0);
  lcd_spi_write(&cmd, 1);
  lcd_dc(1);
}

void lcd_hw_init(void)
{
  uint8_t zero = 0;

  /* make sure the panel restarts from a known state */
  lcd_cmd(ST7735_CMD_SW_RESET, &zero, 0);
  delay_ms(120);
  lcd_cmd(ST7735_CMD_SW_RESET, &zero, 0);
  delay_ms(120);

  lcd_cmd(ST7735_CMD_SLEEP_OUT, &zero, 1);
  delay_ms(120);
  lcd_cmd(ST7735_CMD_DISPLAY_OFF, &zero, 0);
}
