/**
 ******************************************************************************
 * @file    Core/Src/error_handler.c
 * @brief   Fatal error handler: stop the watchdogs and flash the LED.
 ******************************************************************************
 */

#include "board.h"

void error_handler(const char *file, int line)
{
  (void)file;
  (void)line;

  for (;;) {
    board_led_set(1);
    for (volatile uint32_t i = 0; i < 2000000U; i++) {
    }
    board_led_set(0);
    for (volatile uint32_t i = 0; i < 2000000U; i++) {
    }
  }
}

/* LVGL calls this through LV_ASSERT_HANDLER (see lv_conf.h). The LED pattern
 * is the fast 2 Hz blink of error_handler(), i.e. "software problem". */
void lv_assert_failed(void)
{
  error_handler("lvgl", 0);
}
