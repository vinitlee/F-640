#include <pebble.h>
#include "layers/DialLayer.h"
#include "audio.h"
#include "date_display.h"

#define SETTINGS_KEY 0

static Window *s_window;

static TextLayer *s_time_layer;
static TextLayer *s_time_imprint_layer;
static TextLayer *s_sec_layer;
static TextLayer *s_sec_imprint_layer;
static TextLayer *s_cal_layer;
static TextLayer *s_cal_imprint_layer;

static GFont s_font_time;
static GFont s_font_seconds;
static GFont s_font_date;

static DialLayer *s_dial_layer;

typedef struct ClaySettings
{
  GColor dial_color;
  GColor digits_color;
  GColor screen_color;
  GColor shadow_color;
  GColor outer_bezel_color;
  GColor deco_1_color;
  GColor lines_color;
  GColor deco_3_color;
  GColor mini_button_color;
} ClaySettings;
static ClaySettings settings;

static void prv_save_settings()
{
  persist_write_data(SETTINGS_KEY, &settings, sizeof(settings));
}

static void prv_load_settings()
{
  persist_read_data(SETTINGS_KEY, &settings, sizeof(settings));
}

static void prv_apply_settings()
{
  dial_layer_set_colors(
      s_dial_layer,
      settings.dial_color,
      settings.digits_color,
      settings.screen_color,
      settings.shadow_color,
      settings.outer_bezel_color,
      settings.deco_1_color,
      settings.lines_color,
      settings.deco_3_color,
      settings.mini_button_color);
  text_layer_set_text_color(s_time_layer, settings.digits_color);
}

static void prv_inbox_received_handler(DictionaryIterator *iter, void *context)
{
  APP_LOG(APP_LOG_LEVEL_DEBUG, "prv_inbox_received_handler start");

  Tuple *dial_color_t = dict_find(iter, MESSAGE_KEY_DialColor);
  if (dial_color_t)
  {
    settings.dial_color = GColorFromHEX(dial_color_t->value->int32);
  }
  Tuple *digits_color_t = dict_find(iter, MESSAGE_KEY_DigitsColor);
  if (digits_color_t)
  {
    settings.digits_color = GColorFromHEX(digits_color_t->value->int32);
  }
  Tuple *screen_color_t = dict_find(iter, MESSAGE_KEY_ScreenColor);
  if (screen_color_t)
  {
    settings.screen_color = GColorFromHEX(screen_color_t->value->int32);
  }
  Tuple *shadow_color_t = dict_find(iter, MESSAGE_KEY_ShadowColor);
  if (shadow_color_t)
  {
    settings.shadow_color = GColorFromHEX(shadow_color_t->value->int32);
  }
  Tuple *outer_bezel_color_t = dict_find(iter, MESSAGE_KEY_OuterBezelColor);
  if (outer_bezel_color_t)
  {
    settings.outer_bezel_color = GColorFromHEX(outer_bezel_color_t->value->int32);
  }
  Tuple *deco_1_color_t = dict_find(iter, MESSAGE_KEY_TitleColor);
  if (deco_1_color_t)
  {
    settings.deco_1_color = GColorFromHEX(deco_1_color_t->value->int32);
  }
  Tuple *lines_color_t = dict_find(iter, MESSAGE_KEY_LinesColor);
  if (lines_color_t)
  {
    settings.lines_color = GColorFromHEX(lines_color_t->value->int32);
  }
  Tuple *deco_3_color_t = dict_find(iter, MESSAGE_KEY_DecalsColor);
  if (deco_3_color_t)
  {
    settings.deco_3_color = GColorFromHEX(deco_3_color_t->value->int32);
  }
  Tuple *mini_button_color_t = dict_find(iter, MESSAGE_KEY_MiniButtonsColor);
  if (mini_button_color_t)
  {
    settings.mini_button_color = GColorFromHEX(mini_button_color_t->value->int32);
  }

  prv_apply_settings();
  prv_save_settings();

  APP_LOG(APP_LOG_LEVEL_DEBUG, "prv_inbox_received_handler end");
}

static void update_time()
{
  // Get a tm structure
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);

  // Write the current hours and minutes into a buffer
  static char s_time_buffer[8];
  // strftime(s_buffer, sizeof(s_buffer), clock_is_24h_style() ? "%H:%M" : "%I:%M", tick_time);
  strftime(
      s_time_buffer,
      sizeof(s_time_buffer),
      clock_is_24h_style() ? "%k:%M" : "%l:%M",
      tick_time);

  // Display this time on the TextLayer
  text_layer_set_text(s_time_layer, s_time_buffer);
}

static void update_cal()
{
  // Get a tm structure
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);

  static char s_cal_buffer[DATE_DISPLAY_BUFFER_SIZE];
  date_display_format(s_cal_buffer, sizeof(s_cal_buffer), tick_time->tm_mon + 1, tick_time->tm_mday);
  text_layer_set_text(s_cal_layer, s_cal_buffer);
}

static void prv_tick_handler(struct tm *tick_time, TimeUnits units_changed)
{
  update_time();
  update_cal();
}

static void prv_window_appear()
{
  update_time();
  update_cal();
  audio_play(AUDIO_CUE_APPEAR);
}

static void prv_window_load(Window *window)
{
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  audio_init();
  s_font_time = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_Clasio_8o_48));
  s_font_seconds = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_Clasio_8o_32));
  s_font_date = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_Clasio_8o_24));

  s_dial_layer = dial_layer_create(bounds);
  layer_add_child(window_layer, dial_layer_get_layer(s_dial_layer));

  tick_timer_service_subscribe(MINUTE_UNIT, prv_tick_handler);

  light_set_color_rgb888(0x00FF4400);

  GRect text_frame = dial_layer_get_subframe(s_dial_layer);
  text_frame.origin.x += 4;
  text_frame.origin.y += 40;
  s_time_layer = text_layer_create(text_frame);
  update_time();
  // text_layer_set_font(s_time_layer, fonts_get_system_font(FONT_KEY_LECO_42_NUMBERS));
  text_layer_set_font(s_time_layer, s_font_time);
  text_layer_set_text_color(s_time_layer, GColorBlack);
  text_layer_set_background_color(s_time_layer, GColorClear);
  text_layer_set_text_alignment(s_time_layer, GTextAlignmentLeft);

  s_time_imprint_layer = text_layer_create(text_frame);
  text_layer_set_text(s_time_imprint_layer, "__:__");
  text_layer_set_font(s_time_imprint_layer, s_font_time);
  text_layer_set_text_color(s_time_imprint_layer, GColorYellow);
  text_layer_set_background_color(s_time_imprint_layer, GColorClear);
  text_layer_set_text_alignment(s_time_imprint_layer, GTextAlignmentLeft);

  text_frame.origin.x += 120;
  text_frame.origin.y += 16;
  text_frame.size.w = 100;
  s_sec_layer = text_layer_create(text_frame);
  text_layer_set_font(s_sec_layer, s_font_seconds);
  text_layer_set_text_color(s_sec_layer, GColorBlack);
  text_layer_set_background_color(s_sec_layer, GColorClear);
  text_layer_set_text_alignment(s_sec_layer, GTextAlignmentLeft);
  text_layer_set_text(s_sec_layer, "00");

  s_sec_imprint_layer = text_layer_create(text_frame);
  text_layer_set_font(s_sec_imprint_layer, s_font_seconds);
  text_layer_set_text_color(s_sec_imprint_layer, GColorYellow);
  text_layer_set_background_color(s_sec_imprint_layer, GColorClear);
  text_layer_set_text_alignment(s_sec_imprint_layer, GTextAlignmentLeft);
  text_layer_set_text(s_sec_imprint_layer, "__");

  text_frame = dial_layer_get_subframe(s_dial_layer);
  text_frame.origin.x += 102;
  text_frame.origin.y += 8;
  // Reserve a fixed-width, right-aligned date field for one- and two-digit months.
  // Its right edge stays fixed, so October-December cannot displace the day.
  text_frame.size.w = dial_layer_get_subframe(s_dial_layer).size.w - 102;
  s_cal_layer = text_layer_create(text_frame);
  text_layer_set_font(s_cal_layer, s_font_date);
  text_layer_set_text_color(s_cal_layer, GColorBlack);
  text_layer_set_background_color(s_cal_layer, GColorClear);
  text_layer_set_text_alignment(s_cal_layer, GTextAlignmentRight);
  text_layer_set_text(s_cal_layer, "1-1");

  s_cal_imprint_layer = text_layer_create(text_frame);
  text_layer_set_font(s_cal_imprint_layer, s_font_date);
  text_layer_set_text_color(s_cal_imprint_layer, GColorYellow);
  text_layer_set_background_color(s_cal_imprint_layer, GColorClear);
  text_layer_set_text_alignment(s_cal_imprint_layer, GTextAlignmentRight);
  text_layer_set_text(s_cal_imprint_layer, "1__-__");

  layer_add_child(window_layer, text_layer_get_layer(s_time_imprint_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_time_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_sec_imprint_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_sec_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_cal_imprint_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_cal_layer));

  // Fallbacks
  settings = (ClaySettings){
      .dial_color = GColorWhite,
      .digits_color = GColorMagenta,
      .screen_color = GColorYellow,
      .shadow_color = GColorMagenta,
      .outer_bezel_color = GColorMagenta,
      .deco_1_color = GColorMagenta,
      .lines_color = GColorMagenta,
      .deco_3_color = GColorMagenta,
      .mini_button_color = GColorMagenta,
  };
  prv_load_settings();
  prv_apply_settings();
}

static void prv_window_unload(Window *window)
{
  text_layer_destroy(s_time_layer);
  text_layer_destroy(s_time_imprint_layer);
  text_layer_destroy(s_sec_layer);
  text_layer_destroy(s_sec_imprint_layer);
  text_layer_destroy(s_cal_layer);
  text_layer_destroy(s_cal_imprint_layer);
  dial_layer_destroy(s_dial_layer);
  fonts_unload_custom_font(s_font_time);
  fonts_unload_custom_font(s_font_seconds);
  fonts_unload_custom_font(s_font_date);
  audio_deinit();
}

static void prv_init(void)
{
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
                                           .load = prv_window_load,
                                           .unload = prv_window_unload,
                                           .appear = prv_window_appear,
                                       });
  const bool animated = false;
  window_stack_push(s_window, animated);

  app_message_register_inbox_received(prv_inbox_received_handler);
  app_message_open(128, 128);
}

static void prv_deinit(void)
{
  window_destroy(s_window);
}

int main(void)
{
  prv_init();

  APP_LOG(APP_LOG_LEVEL_DEBUG, "Done initializing, pushed window: %p", s_window);

  app_event_loop();
  prv_deinit();
}
