/**
 ******************************************************************************
 * @file    Core/Src/ui.c
 * @brief   Demo screen: a "Hello world!" marquee (LVGL animation).
 *
 * Layout (portrait 80 x 160):
 *   - top    : "WeAct Studio / MiniSTM32H7xx"  (Montserrat 8, 2 lines)
 *   - middle : blue gradient band with the scrolling "Hello world!" label
 *              (Montserrat 20)
 *   - bottom : frame counter        (proof of life)
 ******************************************************************************
 */

#include "board.h"
#include "lvgl.h"

extern const lv_font_t lv_font_montserrat_8;
extern const lv_font_t lv_font_montserrat_20;

#define MARQUEE_TEXT    "Hello world!"
#define BAND_H          40
#define MARQUEE_STEP_MS 12      /* duration of one pixel step            */
#define MARQUEE_PIXELS  2       /* pixels per step -> ~166 px/s          */

static lv_obj_t *s_marquee;
static uint32_t  s_frames;          /* frames drawn during the last second */
static uint32_t  s_fps;             /* last measured value                 */

/* ------------------------------------------------------------------------- */
/* marquee                                                                   */
/* ------------------------------------------------------------------------- */

static void marquee_exec(void *var, int32_t value)
{
  lv_obj_set_x((lv_obj_t *)var, value);
}

static void marquee_start(void)
{
  int32_t text_w = lv_obj_get_width(s_marquee);
  uint32_t dist = (uint32_t)(LCD_WIDTH + text_w);

  lv_anim_t a;
  lv_anim_init(&a);
  lv_anim_set_var(&a, s_marquee);
  lv_anim_set_exec_cb(&a, marquee_exec);
  lv_anim_set_values(&a, LCD_WIDTH, -text_w);
  lv_anim_set_path_cb(&a, lv_anim_path_linear);
  lv_anim_set_duration(&a, (dist / MARQUEE_PIXELS) * MARQUEE_STEP_MS);
  lv_anim_start(&a);
}

static void marquee_completed_cb(lv_anim_t *a)
{
  LV_UNUSED(a);
  marquee_start();   /* loop forever */
}

/* ------------------------------------------------------------------------- */
/* stats                                                                     */
/* ------------------------------------------------------------------------- */

/* Called on every rendered frame (LV_EVENT_RENDER_READY). Counting here is
 * what makes the "N fps" label a real measurement instead of the 1 Hz timer
 * frequency. */
static void frame_rendered_cb(lv_event_t *e)
{
  LV_UNUSED(e);
  s_frames++;
}

/* Once a second: show the measured frame rate and toggle the heartbeat LED. */
static void stats_timer_cb(lv_timer_t *t)
{
  lv_obj_t *label = (lv_obj_t *)lv_timer_get_user_data(t);
  char buf[40];

  s_fps = s_frames;
  s_frames = 0;
  lv_snprintf(buf, sizeof(buf), "%u fps", (unsigned)s_fps);
  lv_label_set_text(label, buf);

  static uint32_t blinks;
  board_led_set((blinks++ & 1U) ? 1 : 0);
}

/* ------------------------------------------------------------------------- */
/* UI                                                                        */
/* ------------------------------------------------------------------------- */

void board_lvgl_build_ui(void)
{
  lv_obj_t *scr = lv_screen_active();

  /* dark background */
  lv_obj_set_style_bg_color(scr, lv_color_hex(0x101820), 0);
  lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
  lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

  /* title (two lines: the panel is only 80 px wide) */
  lv_obj_t *title = lv_label_create(scr);
  lv_label_set_text(title, "WeAct Studio\nMiniSTM32H7xx");
  lv_obj_set_style_text_font(title, &lv_font_montserrat_8, 0);
  lv_obj_set_style_text_color(title, lv_color_hex(0x9FB4C8), 0);
  lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 5);

  /* gradient band that contains the marquee */
  lv_obj_t *band = lv_obj_create(scr);
  lv_obj_remove_style_all(band);
  lv_obj_set_size(band, LCD_WIDTH, BAND_H);
  lv_obj_align(band, LV_ALIGN_TOP_MID, 0, 52);
  lv_obj_set_style_bg_color(band, lv_color_hex(0x1E6FD9), 0);
  lv_obj_set_style_bg_grad_color(band, lv_color_hex(0x8B3FC4), 0);
  lv_obj_set_style_bg_grad_dir(band, LV_GRAD_DIR_VER, 0);
  lv_obj_set_style_bg_opa(band, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(band, 0, 0);
  lv_obj_remove_flag(band, LV_OBJ_FLAG_SCROLLABLE);
  /* the label runs in and out of the band, so it must not be clipped */
  lv_obj_add_flag(band, LV_OBJ_FLAG_OVERFLOW_VISIBLE);

  /* the scrolling text */
  s_marquee = lv_label_create(band);
  lv_label_set_text(s_marquee, MARQUEE_TEXT);
  lv_obj_set_style_text_font(s_marquee, &lv_font_montserrat_20, 0);
  lv_obj_set_style_text_color(s_marquee, lv_color_white(), 0);
  lv_obj_set_y(s_marquee, (BAND_H - lv_obj_get_height(s_marquee)) / 2);

  /* count real rendered frames, not timer ticks (see frame_rendered_cb) */
  lv_display_t *disp = lv_obj_get_display(scr);
  if (disp != NULL) {
    lv_display_add_event_cb(disp, frame_rendered_cb, LV_EVENT_RENDER_READY, NULL);
  }

  /* stats label (also proves that the GUI is alive) */
  lv_obj_t *stats = lv_label_create(scr);
  lv_label_set_text(stats, "Hello!");
  lv_obj_set_style_text_font(stats, &lv_font_montserrat_8, 0);
  lv_obj_set_style_text_color(stats, lv_color_hex(0x9FB4C8), 0);
  lv_obj_align(stats, LV_ALIGN_BOTTOM_MID, 0, -6);
  lv_timer_create(stats_timer_cb, 1000, stats);

  /* kick off the marquee once the label has been laid out */
  lv_obj_update_layout(scr);
  lv_anim_t a;
  lv_anim_init(&a);
  lv_anim_set_var(&a, s_marquee);
  lv_anim_set_exec_cb(&a, marquee_exec);
  lv_anim_set_values(&a, LCD_WIDTH, -(int32_t)lv_obj_get_width(s_marquee));
  lv_anim_set_path_cb(&a, lv_anim_path_linear);
  lv_anim_set_duration(&a, ((uint32_t)(LCD_WIDTH + lv_obj_get_width(s_marquee)) /
                            MARQUEE_PIXELS) * MARQUEE_STEP_MS);
  lv_anim_set_completed_cb(&a, marquee_completed_cb);
  lv_anim_start(&a);
}
