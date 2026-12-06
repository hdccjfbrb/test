/**
 ******************************************************************************
 * @file    Core/Inc/lcd.h
 * @brief   Minimal ST7735S low level interface used by the LVGL port.
 *
 * Only the primitives LVGL's generic MIPI driver needs are exposed:
 *   - command / data transfer with the DC pin handling
 *   - address window + pixel stream (RGB565, big endian on the wire)
 ******************************************************************************
 */

#ifndef LCD_H
#define LCD_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* CS / DC control (spi.c) */
void lcd_cs(uint8_t level);
void lcd_dc(uint8_t level);
void lcd_spi_write(const uint8_t *data, uint32_t len);

/* command with optional parameter block (dc low, then dc high) */
void lcd_cmd(uint8_t cmd, const uint8_t *param, uint32_t param_len);

/* set the RAM window (absolute ST7735 coordinates, no gap correction) */
void lcd_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);

/* start a pixel stream into the current window */
void lcd_write_pixels_begin(void);

/* very first initialisation of the panel: software reset + wake up, then
 * the LVGL st7735 driver can take over */
void lcd_hw_init(void);

#ifdef __cplusplus
}
#endif

#endif /* LCD_H */
