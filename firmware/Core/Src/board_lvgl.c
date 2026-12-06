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

/* --- panel init sequence ------------------------------------------------ */
/*
 * The sequence that LVGL's lv_st7735 driver sends was taken from a
 * BuyDisplay ER-TFTM018-3 module. The WeAct 0.96" module uses a different
 * panel (HannStar H096IGB / similar), and WeAct's own BSP sends a noticeably
 * different power/gamma table. On this board the WeAct values are used: a
 * panel that is left with the wrong VCOM / power settings stays dark or
 * washed out even though everything else works.
 *
 * Format: { command, num_params, param0.., ... } as expected by
 * lv_st7735_send_cmd_list(); LV_LCD_CMD_DELAY_MS delays (num * 10) ms.
 */
static const uint8_t weact_init_cmd_list[] = {
  0xB1, 3, 0x01, 0x2C, 0x2D,                      /* frame rate: normal     */
  0xB2, 3, 0x01, 0x2C, 0x2D,                      /* frame rate: idle       */
  0xB3, 6, 0x01, 0x2C, 0x2D, 0x01, 0x2C, 0x2D,    /* frame rate: partial    */
  0xB4, 1, 0x07,                                  /* inversion control      */
  0xC0, 3, 0xA2, 0x02, 0x84,                      /* power control 1        */
  0xC1, 1, 0xC5,                                  /* power control 2        */
  0xC2, 2, 0x0A, 0x00,                            /* power control 3        */
  0xC3, 2, 0x8A, 0x2A,                            /* power control 4        */
  0xC4, 2, 0x8A, 0xEE,                            /* power control 5        */
  0xC5, 1, 0x0E,                                  /* VCOM                   */
  0x20, 0,                                        /* inversion OFF          */
  0x3A, 1, 0x55,                                  /* COLMOD: 16 bit/px      */
  0xE0, 16, 0x02, 0x1C, 0x07, 0x12, 0x37, 0x32, 0x29, 0x2D,
            0x29, 0x25, 0x2B, 0x39, 0x00, 0x01, 0x03, 0x10,
  0xE1, 16, 0x03, 0x1D, 0x07, 0x06, 0x2E, 0x2C, 0x29, 0x2D,
            0x2E, 0x2E, 0x37, 0x3F, 0x00, 0x00, 0x02, 0x10,
  0x13, 0,                                        /* normal display mode on */
  0x29, 0,                                        /* display on             */
  0xFF, 0xFF                                      /* end of list            */
};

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

  /* Replace the ER-TFTM018-3 defaults of lv_st7735_create() with the values
   * that WeAct's BSP uses for the 0.96" panel. */
  lv_st7735_send_cmd_list(disp, weact_init_cmd_list);

  lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
  lv_display_set_buffers(disp, fb, NULL, sizeof(fb), LV_DISPLAY_RENDER_MODE_FULL);

  /* MADCTL: MY | MX | BGR = 0xC8 (portrait, as in WeAct's BSP) */
  lv_lcd_generic_mipi_set_address_mode(disp, LCD_MIRROR_X, LCD_MIRROR_Y,
                                       LCD_SWAP_XY, LCD_BGR);
  lv_st7735_set_gap(disp, LCD_GAP_X, LCD_GAP_Y);
  lv_st7735_set_invert(disp, LCD_INVERT);   /* HannStar panel: INVON */

  lv_obj_t *scr = lv_display_get_screen_active(disp);
  if (scr) {
    lv_obj_set_style_bg_color(scr, lv_color_black(), 0);
  }

  return disp;
}
