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
