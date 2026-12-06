/* host-simulation stand-in for Core/Inc/board.h */
#ifndef BOARD_H
#define BOARD_H
#include "lvgl.h"
#define LCD_WIDTH   80
#define LCD_HEIGHT  160
void board_led_set(int on);
void board_backlight_set(unsigned v);
#endif
