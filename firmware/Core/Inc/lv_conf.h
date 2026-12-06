/**
 * @file lv_conf.h
 * LVGL v9.3 configuration for the WeAct MiniSTM32H7xx (STM32H743VIT6) demo.
 *
 * The file is on the include path, so lv_conf_internal.h picks it up because
 * LV_CONF_INCLUDE_SIMPLE is defined in the Makefile.
 */
#ifndef LV_CONF_H
#define LV_CONF_H

/*====================
   COLOR SETTINGS
 *====================*/
/* 16 bit RGB565: the ST7735 in SPI mode only accepts 16 bit pixels. */
#define LV_COLOR_DEPTH 16
/* The ST7735 expects every pixel big endian on the wire. Defining this makes
 * LVGL swap the whole flushed area (fast 32 bit loop) before the flush_cb. */
#define LV_COLOR_16_SWAP 1

/*=========================
   STDLIB WRAPPER SETTINGS
 *=========================*/
/* The firmware runs without a C library: use LVGL's built-in minimal libc. */
#define LV_USE_STDLIB_MALLOC  LV_STDLIB_BUILTIN
#define LV_USE_STDLIB_STRING  LV_STDLIB_BUILTIN
#define LV_USE_STDLIB_SPRINTF LV_STDLIB_BUILTIN

/* 128 KiB of RAM for LVGL objects, styles and the like. It is allocated
 * statically into .bss -> AXI SRAM (not cached), no cache maintenance. */
#define LV_MEM_SIZE (128U * 1024U)
#define LV_MEM_POOL_EXPAND_SIZE 0
#define LV_MEM_ADR 0

/*====================
   HAL SETTINGS
 *====================*/
#define LV_DEF_REFR_PERIOD 16   /* ~60 Hz */
#define LV_DPI_DEF         165  /* 0.96" 80x160 panel */
#define LV_USE_OS          LV_OS_NONE

/*=====================
   RENDERING
 *=====================*/
#define LV_DRAW_BUF_STRIDE_ALIGN 4
#define LV_ATTRIBUTE_MEM_ALIGN_SIZE 4
#define LV_ATTRIBUTE_MEM_ALIGN __attribute__((aligned(LV_ATTRIBUTE_MEM_ALIGN_SIZE)))
#define LV_ATTRIBUTE_FAST_MEM
#define LV_ATTRIBUTE_LARGE_CONST
#define LV_USE_DRAW_SW 1
#define LV_DRAW_SW_DRAW_UNIT_CNT 1
#define LV_USE_VECTOR_GRAPHIC 0
#define LV_USE_MATRIX 0
#define LV_USE_FLOAT 0

/*-------------
   Logging
 *-----------*/
/* no printf available */
#define LV_USE_LOG 0

/*-------------
   Asserts
 *-----------*/
#define LV_USE_ASSERT_NULL          1
#define LV_USE_ASSERT_MALLOC        1
#define LV_USE_ASSERT_STYLE         0
#define LV_USE_ASSERT_MEM_INTEGRITY 0
#define LV_USE_ASSERT_OBJ           0
/* An LVGL failure is a bug: stop the CPU with the LED flashing instead of
 * silently continuing with half-built objects (that is what masks problems
 * on a board without a debugger). */
#define LV_ASSERT_HANDLER_INCLUDE   <stdint.h>
void lv_assert_failed(void);
#define LV_ASSERT_HANDLER           lv_assert_failed();

/*========================
 * FEATURE CONFIGURATION
 *========================*/
#define LV_USE_FLEX 1
#define LV_USE_GRID 1
#define LV_USE_OBJ_ID 0
#define LV_USE_OBJ_PROPERTY 0

/*==================
 * DIPLAY DRIVERS
 *==================*/
#define LV_USE_ST7735       1
#define LV_USE_GENERIC_MIPI 1
#define LV_USE_ST7789       0
#define LV_USE_ST7796       0
#define LV_USE_ILI9341      0

/*==================
 * THEMES
 *==================*/
#define LV_USE_THEME_DEFAULT 1
#if LV_USE_THEME_DEFAULT
  #define LV_THEME_DEFAULT_DARK 1
  #define LV_THEME_DEFAULT_GROW 1
  #define LV_THEME_DEFAULT_TRANSITION_TIME 80
#endif
#define LV_USE_THEME_SIMPLE 1
#define LV_USE_THEME_MONO   0

/*==================
 * FONTS
 *==================*/
#define LV_FONT_MONTSERRAT_8  1
#define LV_FONT_MONTSERRAT_14 0
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_28 0
#define LV_FONT_UNSCII_8      0
#define LV_FONT_DEFAULT       &lv_font_montserrat_16

/*==================
 * WIDGETS
 *==================*/
#define LV_USE_LABEL    1
#define LV_USE_CALENDAR 0
#define LV_USE_CALENDAR_HEADER_DROPDOWN 0
#define LV_USE_CALENDAR_HEADER_ARROW 0
#define LV_USE_ARC      1
#define LV_USE_BAR      1
#define LV_USE_IMAGE    1
#define LV_USE_LINE     1
#define LV_USE_ANIMIMG  1
#define LV_USE_BUTTON   1
#define LV_USE_BUTTONMATRIX 1
#define LV_USE_TABLE    1
#define LV_USE_SLIDER   1
#define LV_USE_SWITCH   1
#define LV_USE_CHECKBOX 1
#define LV_USE_SPINNER  1
#define LV_USE_SPAN     0
#define LV_USE_TEXTAREA 0
#define LV_USE_KEYBOARD 0
#define LV_USE_DROPDOWN 0
#define LV_USE_ROLLER   0
#define LV_USE_CANVAS   0
#define LV_USE_CHART    0
#define LV_USE_LIST     0
#define LV_USE_MENU     0
#define LV_USE_MSGBOX   0
#define LV_USE_SCALE    0
#define LV_USE_TABVIEW  0
#define LV_USE_TILEVIEW 0
#define LV_USE_WIN      0
#define LV_USE_SPINBOX  0

/*==================
 * OTHERS
 *==================*/
#define LV_USE_SNAPSHOT 0
#define LV_USE_SYSMON   0
#define LV_USE_FS_STDIO 0
#define LV_USE_FS_POSIX 0
#define LV_USE_FS_FATFS 0
#define LV_USE_LODEPNG  0
#define LV_USE_TINY_TTF 0
#define LV_USE_QRCODE   0
#define LV_USE_BARCODE  0

#endif /* LV_CONF_H */
