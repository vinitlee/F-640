#pragma once
#include <pebble.h>
#include "../theme.h"

typedef struct DialLayer DialLayer;

DialLayer *dial_layer_create(GRect frame, const Theme *theme);
void dial_layer_destroy(DialLayer *self);
Layer *dial_layer_get_layer(DialLayer *self);
void dial_layer_layout(DialLayer *self);
void dial_layer_set_theme(DialLayer *self, const Theme *theme);
GRect dial_layer_get_subframe(DialLayer *self);

// void dial_layer_init(DialLayer *dial_layer, const GRect *frame);
// void dial_layer_deinit(DialLayer *dial_layer);