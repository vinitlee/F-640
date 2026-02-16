#pragma once
#include <pebble.h>

typedef struct DialLayer DialLayer;

DialLayer *dial_layer_create(GRect frame);
void dial_layer_destroy(DialLayer *self);
Layer *dial_layer_get_layer(DialLayer *self);
void dial_layer_layout(DialLayer *self);
void dial_layer_set_colors(DialLayer *self,
                           GColor dial_color,
                           GColor digits_color,
                           GColor screen_color,
                           GColor shadow_color,
                           GColor outer_bezel_color,
                           GColor deco_1_color,
                           GColor lines_color,
                           GColor deco_3_color,
                           GColor mini_button_color);
GRect dial_layer_get_subframe(DialLayer *self);

// void dial_layer_init(DialLayer *dial_layer, const GRect *frame);
// void dial_layer_deinit(DialLayer *dial_layer);