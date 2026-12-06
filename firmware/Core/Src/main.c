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

/* ------------------------------------------------------------------------- */
/* presentation                                                              */
/* ------------------------------------------------------------------------- */

/* heartbeat: 1 Hz blink on the user LED (PE3, active low). Called from the
 * super loop AND from the long blocking stages below, so the user can always
 * tell "the MCU is alive" from "the MCU is stuck". */
static void heartbeat_poll(void)
{
  static uint32_t last;
  static int      on;

  if ((systick_get() - last) < 500U) {
    return;
  }
  last = systick_get();
  on = !on;
  board_led_set(on);
}

/* Wait visibly: keeps the LED blinking, brightens the back light gradually
 * from \p from to \p to. Used to make progress observable on the panel. */
static void visual_wait(uint32_t ms, uint32_t from, uint32_t to)
{
  uint32_t t0 = systick_get();
  uint32_t elapsed;

  do {
    elapsed = systick_get() - t0;
    if (ms != 0U && to > from) {
      board_backlight_set(from + (to - from) * elapsed / ms);
    }
    heartbeat_poll();
  } while (elapsed < ms);
  board_backlight_set(to);
}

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
  board_backlight_set(0);           /* dark until the first frame is ready */

  /* --- GUI --------------------------------------------------------- */
  lv_init();
  lv_tick_set_cb(systick_get);
  lv_delay_set_cb(delay_ms);

  lv_display_t *disp = board_lvgl_display_create();
  if (disp != NULL) {
    board_lvgl_build_ui();
  } else {
    /* The panel did not answer: blink fast forever (the super loop would
     * hide the failure because lv_timer_handler() would have nothing to do) */
    for (;;) {
      board_led_set(1);
      delay_ms(60);
      board_led_set(0);
      delay_ms(60);
    }
  }

  /* Give LVGL time to push the first complete frame into the panel while the
   * back light is still off: a blank panel after the fade-in below means "the
   * pixels never arrived", not "the light is off". */
  for (uint32_t t = systick_get(); (systick_get() - t) < 400U;) {
    lv_timer_handler();
    heartbeat_poll();
  }

  /* The first frame is in the panel RAM now, so the back light can be turned
   * on. The slow fade is also visible proof that the PWM works. */
  visual_wait(1200, 0, LCD_BRIGHTNESS_MAX);

  /* --- super loop -------------------------------------------------- */
  for (;;) {
    lv_timer_handler();
    heartbeat_poll();
  }
}
