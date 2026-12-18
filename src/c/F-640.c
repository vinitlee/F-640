#include <pebble.h>
#include "layers/DialLayer.h"
#include "audio.h"
#include "layers/DateLayer.h"
#include "theme.h"
#include "preferences.h"

static Window *s_window;

static TextLayer *s_time_layer;
static TextLayer *s_time_imprint_layer;
static TextLayer *s_sec_layer;
static TextLayer *s_sec_imprint_layer;
static Layer *s_date_layer;

static GFont s_font_time;
static GFont s_font_seconds;

static DialLayer *s_dial_layer;

static Theme s_theme;
static Preferences s_preferences;

static void prv_apply_preferences(void)
{
  light_set_color_rgb888(s_preferences.backlight_rgb);
  audio_set_enabled(s_preferences.beeps_enabled);
}

static void prv_apply_theme(void)
{
  dial_layer_set_theme(s_dial_layer, &s_theme);
  text_layer_set_text_color(s_time_layer, s_theme.digits_color);
  text_layer_set_text_color(s_sec_layer, s_theme.digits_color);
  text_layer_set_text_color(s_time_imprint_layer, s_theme.shadow_color);
  text_layer_set_text_color(s_sec_imprint_layer, s_theme.shadow_color);
  date_layer_set_colors(s_date_layer, s_theme.digits_color, s_theme.shadow_color);
}

static void prv_inbox_received_handler(DictionaryIterator *iter, void *context)
{
  theme_update_from_message(&s_theme, iter);
  prv_apply_theme();
  theme_save(&s_theme);
  if (preferences_update_from_message(&s_preferences, iter)) {
    prv_apply_preferences();
    preferences_save(&s_preferences);
  }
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

  date_layer_set_date(s_date_layer, tick_time->tm_mon + 1, tick_time->tm_mday);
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

  s_theme = theme_load();
  s_dial_layer = dial_layer_create(bounds, &s_theme);
  layer_add_child(window_layer, dial_layer_get_layer(s_dial_layer));

  s_preferences = preferences_load();
  prv_apply_preferences();

  GRect text_frame = dial_layer_get_subframe(s_dial_layer);
  text_frame.origin.x += 4;
  text_frame.origin.y += 40;
  s_time_layer = text_layer_create(text_frame);
  update_time();
  // text_layer_set_font(s_time_layer, fonts_get_system_font(FONT_KEY_LECO_42_NUMBERS));
  text_layer_set_font(s_time_layer, s_font_time);
  text_layer_set_text_color(s_time_layer, s_theme.digits_color);
  text_layer_set_background_color(s_time_layer, GColorClear);
  text_layer_set_text_alignment(s_time_layer, GTextAlignmentLeft);

  s_time_imprint_layer = text_layer_create(text_frame);
  text_layer_set_text(s_time_imprint_layer, "__:__");
  text_layer_set_font(s_time_imprint_layer, s_font_time);
  text_layer_set_text_color(s_time_imprint_layer, s_theme.shadow_color);
  text_layer_set_background_color(s_time_imprint_layer, GColorClear);
  text_layer_set_text_alignment(s_time_imprint_layer, GTextAlignmentLeft);

  text_frame.origin.x += 120;
  text_frame.origin.y += 16;
  text_frame.size.w = 100;
  s_sec_layer = text_layer_create(text_frame);
  text_layer_set_font(s_sec_layer, s_font_seconds);
  text_layer_set_text_color(s_sec_layer, s_theme.digits_color);
  text_layer_set_background_color(s_sec_layer, GColorClear);
  text_layer_set_text_alignment(s_sec_layer, GTextAlignmentLeft);
  text_layer_set_text(s_sec_layer, "00");

  s_sec_imprint_layer = text_layer_create(text_frame);
  text_layer_set_font(s_sec_imprint_layer, s_font_seconds);
  text_layer_set_text_color(s_sec_imprint_layer, s_theme.shadow_color);
  text_layer_set_background_color(s_sec_imprint_layer, GColorClear);
  text_layer_set_text_alignment(s_sec_imprint_layer, GTextAlignmentLeft);
  text_layer_set_text(s_sec_imprint_layer, "__");

  s_date_layer = date_layer_create(dial_layer_get_subframe(s_dial_layer),
                                   s_theme.digits_color, s_theme.shadow_color);

  layer_add_child(window_layer, text_layer_get_layer(s_time_imprint_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_time_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_sec_imprint_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_sec_layer));
  if (s_date_layer) {
    layer_add_child(window_layer, s_date_layer);
  }

  prv_apply_theme();
  update_cal();
  tick_timer_service_subscribe(MINUTE_UNIT, prv_tick_handler);
}

static void prv_window_unload(Window *window)
{
  tick_timer_service_unsubscribe();
  text_layer_destroy(s_time_layer);
  text_layer_destroy(s_time_imprint_layer);
  text_layer_destroy(s_sec_layer);
  text_layer_destroy(s_sec_imprint_layer);
  date_layer_destroy(s_date_layer);
  s_date_layer = NULL;
  dial_layer_destroy(s_dial_layer);
  fonts_unload_custom_font(s_font_time);
  fonts_unload_custom_font(s_font_seconds);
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
  app_message_open(256, 128);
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
