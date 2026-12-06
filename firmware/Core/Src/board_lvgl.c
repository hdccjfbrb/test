/**
 ******************************************************************************
 * @file    Core/Src/board_lvgl.c
 * @brief   LVGL 9.3 port for the WeAct MiniSTM32H7xx 0.96" ST7735S TFT.
 *
 * Uses the official LVGL ST7735 display driver (lv_st7735, which is built on
 * top of the generic MIPI DCS driver lv_lcd_generic_mipi):
 *   - the application (and LVGL) works in portrait, 80 x 160.
 *   - the visible window of the panel starts at (26, 1) in frame memory,
 *     so a pixel (x, y) of the LVGL frame is placed at (26 + x, 1 + y).
 *   - address mode and inversion follow WeAct's BSP for the 0.96" HannStar
 *     panel in portrait: MADCTL = MY | MX | BGR = 0xC8 and INVON.
 *   - a single full-frame buffer lives in the (not cached) AXI SRAM, so the
 *     panel is refreshed with one SPI burst and no cache maintenance is
 *     needed.
 ******************************************************************************
 */

#include "board.h"
#include "lcd.h"
#include "lvgl.h"
#include "drivers/display/st7735/lv_st7735.h"

LV_ATTRIBUTE_MEM_ALIGN
static uint8_t fb[LCD_WIDTH * LCD_HEIGHT * 2];

/* --- low level callbacks for lv_st7735 ---------------------------------- */

static void st7735_send_cmd_cb(lv_display_t *disp, const uint8_t *cmd, size_t cmd_size,
                               const uint8_t *param, size_t param_size)
{
  LV_UNUSED(disp);
  LV_UNUSED(cmd_size);
  lcd_cmd(cmd[0], param, param_size);
}

static void st7735_send_color_cb(lv_display_t *disp, const uint8_t *cmd, size_t cmd_size,
                                 uint8_t *param, size_t param_size)
{
  LV_UNUSED(cmd);
  LV_UNUSED(cmd_size);

  /* window was already programmed by lv_lcd_generic_mipi (gaps included) */
  lcd_write_pixels_begin();
  lcd_spi_write(param, param_size);
  lcd_cs(1);

  lv_display_flush_ready(disp);
}

/* ------------------------------------------------------------------------- */
/* public                                                                    */
/* ------------------------------------------------------------------------- */

lv_display_t *board_lvgl_display_create(void)
{
  /* bring the controller into a known state, LVGL programs the rest */
  lcd_hw_init();

  lv_display_t *disp = lv_st7735_create(LCD_WIDTH, LCD_HEIGHT, LV_LCD_FLAG_NONE,
                                        st7735_send_cmd_cb, st7735_send_color_cb);
  if (disp == NULL) {
    return NULL;
  }

  lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(disp, fb, NULL, sizeof(fb), LV_DISPLAY_RENDER_MODE_FULL);

  /* MADCTL: MY | MX | BGR = 0xC8 (portrait, as in WeAct's BSP) */
  lv_lcd_generic_mipi_set_address_mode(disp, LCD_MIRROR_X, LCD_MIRROR_Y,
                                       LCD_SWAP_XY, LCD_BGR);
  lv_st7735_set_gap(disp, LCD_GAP_X, LCD_GAP_Y);
  lv_st7735_set_invert(disp, LCD_INVERT);

  lv_obj_t *scr = lv_display_get_screen_active(disp);
  if (scr) {
    lv_obj_set_style_bg_color(scr, lv_color_black(), 0);
  }

  return disp;
}
