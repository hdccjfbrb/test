/**
 ******************************************************************************
 * @file    Core/Src/main.c
 * @brief   WeAct MiniSTM32H7xx (STM32H743VIT6) demo.
 *
 *   "Hello world!" is scrolled on the on-board 0.96" ST7735S TFT from right
 *   to left, over a blue gradient. Rendering is done by LVGL 9.3 using its
 *   official ST7735 driver (lv_st7735 -> lv_lcd_generic_mipi).
 *
 *   Hardware: WeAct MiniSTM32H7xx core board
 *             https://github.com/WeActStudio/MiniSTM32H7xx
 *   CPU     : STM32H743VIT6 @ 400 MHz, 2 MiB flash, 1 MiB RAM
 ******************************************************************************
 */

#include "main.h"
#include "board.h"
#include "lvgl.h"

#define MARQUEE_TEXT     "Hello world!"
#define MARQUEE_BAND_W   160                 /* text band width  (px) */
#define MARQUEE_BAND_Y   70                  /* vertical position     */
#define MARQUEE_BAND_H   40
#define MARQUEE_PERIOD   10                  /* 10 ms per pixel step  */
#define MARQUEE_SPEED    2                   /* 2 pixels per step     */

/* implemented in board_lvgl.c */
lv_display_t *board_lvgl_display_create(void);
void          board_lvgl_build_ui(void);

int main(void)
{
  /* --- HAL, clocks ------------------------------------------------ */
  HAL_Init();
  clock_init();
  systick_init();

  /* --- board hardware --------------------------------------------- */
  gpio_init();
  spi4_init();
  tim1_pwm_init();
  board_backlight_set(0);

  /* --- GUI --------------------------------------------------------- */
  lv_init();
  lv_tick_set_cb(systick_get);
  lv_delay_set_cb(delay_ms);

  lv_display_t *disp = board_lvgl_display_create();
  if (disp != NULL) {
    board_lvgl_build_ui();
  }

  /* fade the back light in */
  for (uint32_t b = 0; b <= LCD_BRIGHTNESS_MAX; b += 53U) {
    board_backlight_set(b);
    delay_ms(6);
  }
  board_backlight_set(LCD_BRIGHTNESS_MAX);

  /* --- super loop -------------------------------------------------- */
  uint32_t last_blink = 0;

  for (;;) {
    lv_timer_handler();

    /* heartbeat: 1 Hz blink on the user LED (PE3, active low) */
    if ((systick_get() - last_blink) >= 500U) {
      static int led_on;
      last_blink = systick_get();
      led_on = !led_on;
      board_led_set(led_on);
    }
  }
}
