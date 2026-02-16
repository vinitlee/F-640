#include <pebble.h>
#include "layers/DialLayer.h"

static Window *s_window;
static TextLayer *s_time_layer;
static DialLayer *s_dial_layer;

static void update_time()
{
  // Get a tm structure
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);

  // Write the current hours and minutes into a buffer
  static char s_buffer[8];
  strftime(s_buffer, sizeof(s_buffer), clock_is_24h_style() ? "%H:%M" : "%I:%M", tick_time);

  // Display this time on the TextLayer
  text_layer_set_text(s_time_layer, s_buffer);
}

static void prv_tick_handler(struct tm *tick_time, TimeUnits units_changed)
{
  update_time();
}

static void prv_window_load(Window *window)
{
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_dial_layer = dial_layer_create(bounds);
  // dial_layer_set_colors(s_dial_layer,
  //                       GColorBlack,
  //                       GColorBlack,
  //                       GColorOxfordBlue,
  //                       GColorBlack,
  //                       GColorArmyGreen,
  //                       GColorWhite,
  //                       GColorLightGray,
  //                       GColorArmyGreen,
  //                       GColorRajah);
  // dial_layer_set_colors(s_dial_layer,
  //                       GColorDukeBlue,
  //                       GColorBlack,
  //                       GColorChromeYellow,
  //                       GColorBlack,
  //                       GColorVividCerulean,
  //                       GColorYellow,
  //                       GColorLightGray,
  //                       GColorOrange,
  //                       GColorYellow);
  dial_layer_set_colors(s_dial_layer,
                        GColorBulgarianRose,     // dial_color
                        GColorBlack,             // digits_color
                        GColorCeleste,           // screen_color
                        GColorBlack,             // shadow_color
                        GColorDarkCandyAppleRed, // outer_bezel_color
                        GColorWhite,             // deco_1_color
                        GColorLightGray,         // lines_color
                        GColorYellow,            // deco_3_color
                        GColorYellow             // mini_button_color
  );
  layer_add_child(window_layer, dial_layer_get_layer(s_dial_layer));

  tick_timer_service_subscribe(MINUTE_UNIT, prv_tick_handler);

  GRect text_frame = dial_layer_get_subframe(s_dial_layer);
  text_frame.origin.y += 21;
  s_time_layer = text_layer_create(text_frame);
  update_time();
  text_layer_set_font(s_time_layer, fonts_get_system_font(FONT_KEY_LECO_42_NUMBERS));
  text_layer_set_text_color(s_time_layer, GColorDukeBlue);
  text_layer_set_background_color(s_time_layer, GColorClear);
  text_layer_set_text_alignment(s_time_layer, GTextAlignmentCenter);
  layer_add_child(window_layer, text_layer_get_layer(s_time_layer));
}

static void prv_window_unload(Window *window)
{
  text_layer_destroy(s_time_layer);
}

static void prv_inbox_received_handler(DictionaryIterator *iter, void *context)
{
  // Tuple *dial_color_t = dict_find(iter, MESSAGE_KEY_DialColor);
  // if (dial_color_t)
  // {
  //   GColor dial_color = GColorFromHEX(dial_color_t->value->int32);
  // }
  // Tuple *digits_color_t = dict_find(iter, MESSAGE_KEY_DigitsColor);
  // if (digits_color_t)
  // {
  //   GColor digits_color = GColorFromHEX(digits_color_t->value->int32);
  // }
  // Tuple *screen_color_t = dict_find(iter, MESSAGE_KEY_ScreenColor);
  // if (screen_color_t)
  // {
  //   GColor screen_color = GColorFromHEX(screen_color_t->value->int32);
  // }
  // Tuple *shadow_color_t = dict_find(iter, MESSAGE_KEY_ShadowColor);
  // if (shadow_color_t)
  // {
  //   GColor shadow_color = GColorFromHEX(shadow_color_t->value->int32);
  // }
  // Tuple *outer_bezel_color_t = dict_find(iter, MESSAGE_KEY_OuterBezelColor);
  // if (outer_bezel_color_t)
  // {
  //   GColor outer_bezel_color = GColorFromHEX(outer_bezel_color_t->value->int32);
  // }
  // Tuple *deco_1_color_t = dict_find(iter, MESSAGE_KEY_TitleColor);
  // if (deco_1_color_t)
  // {
  //   GColor deco_1_color = GColorFromHEX(deco_1_color_t->value->int32);
  // }
  // Tuple *lines_color_t = dict_find(iter, MESSAGE_KEY_LinesColor);
  // if (lines_color_t)
  // {
  //   GColor lines_color = GColorFromHEX(lines_color_t->value->int32);
  // }
  // Tuple *deco_3_color_t = dict_find(iter, MESSAGE_KEY_DecalsColor);
  // if (deco_3_color_t)
  // {
  //   GColor deco_3_color = GColorFromHEX(deco_3_color_t->value->int32);
  // }
  // Tuple *mini_button_color_t = dict_find(iter, MESSAGE_KEY_MiniButtonsColor);
  // if (mini_button_color_t)
  // {
  //   GColor mini_button_color = GColorFromHEX(mini_button_color_t->value->int32);
  // }
}

static void prv_init(void)
{
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
                                           .load = prv_window_load,
                                           .unload = prv_window_unload,
                                       });
  const bool animated = false;
  window_stack_push(s_window, animated);

  app_message_register_inbox_received(prv_inbox_received_handler);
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
