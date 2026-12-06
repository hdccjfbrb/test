/**
 ******************************************************************************
 * @file    Core/Inc/board.h
 * @brief   WeAct MiniSTM32H7xx (STM32H743VIT6) board definitions.
 *
 * Pin mapping taken from the official board schematic
 * (https://github.com/WeActStudio/MiniSTM32H7xx, Hardware/STM32H7xx SchDoc V12)
 * and from the WeAct SDK example   03-LCD_Test.
 *
 *  On-board 0.96" 80x160 IPS TFT (ST7735S controller, SPI4):
 *    PE11  LCD_CS      (chip select,      active low)
 *    PE13  LCD_DC/RS   (data / command)
 *    PE12  SPI4_SCK
 *    PE14  SPI4_MOSI
 *    PE10  TIM1_CH2N   back light PWM (active low)
 *    NRST  LCD reset   (tied to the MCU reset) -> software reset only
 *  User key K1: PC13 (active low)
 *  User LED   : PE3  (active low)
 ******************************************************************************
 */

#ifndef BOARD_H
#define BOARD_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* --- display ----------------------------------------------------------- */
/* The ST7735S frame memory is 132 (columns) x 162 (rows). The WeAct 0.96"
 * module shows an 80 x 160 window inside it. This demo (and LVGL) works in
 * portrait: 80 px wide, 160 px tall.
 *
 * With MV = 0 the controller maps the CASET window onto the 132-column axis
 * and the RASET window onto the 162-row axis, i.e. x -> 26..105, y -> 1..160,
 * which is exactly what WeAct's BSP does for ORIENTATION_PORTRAIT of the
 * 0.96" HannStar panel. The matching MADCTL value is MY | MX | BGR = 0xC8
 * (orientation table in WeAct's st7735.c). */
#define LCD_WIDTH            80   /* application (LVGL) width  in pixels   */
#define LCD_HEIGHT           160  /* application (LVGL) height in pixels   */

#define LCD_SWAP_XY          0    /* MV: 1 = landscape 160x80 (0xE8)       */
#define LCD_MIRROR_X         1    /* MX                                    */
#define LCD_MIRROR_Y         1    /* MY                                    */
#define LCD_BGR              1    /* BGR instead of RGB                    */
#define LCD_INVERT           1    /* HannStar panel: WeAct sends INVON     */

/* Visible-area offset inside the ST7735 frame memory (added to the CASET /
 * RASET window addresses). With the address mode above a pixel (x, y) of the
 * LVGL frame lives at frame memory position (26 + x, 1 + y). */
#define LCD_GAP_X            26  /* added to the column (X) address        */
#define LCD_GAP_Y            1   /* added to the page   (Y) address        */

#define LCD_BL_TIMER         TIM_CHANNEL_2
#define LCD_BRIGHTNESS_MAX   999  /* TIM1 period is 1000 */

/* --- user I/O ---------------------------------------------------------- */
#define LED_GPIO_Port        GPIOE
#define LED_Pin              GPIO_PIN_3
#define KEY_GPIO_Port        GPIOC
#define KEY_Pin              GPIO_PIN_13

/* low level helpers, implemented in board.c */
void     board_early_init(void);       /* GPIOs / caches, no clocks changed  */
void     board_display_reset(void);    /* software reset of the LCD          */
void     board_backlight_set(uint32_t brightness); /* 0..LCD_BRIGHTNESS_MAX   */
void     board_led_set(int on);
int      board_key_pressed(void);      /* 1 while K1 is pressed              */

#ifdef __cplusplus
}
#endif

#endif /* BOARD_H */
