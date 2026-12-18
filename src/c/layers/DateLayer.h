#pragma once
#include <pebble.h>

// The layer owns the 24 px date font and draws both LCD segment states.
Layer *date_layer_create(GRect screen_frame, GColor digits, GColor shadow);
void date_layer_destroy(Layer *layer);
void date_layer_set_date(Layer *layer, int month, int day);
void date_layer_set_colors(Layer *layer, GColor digits, GColor shadow);
