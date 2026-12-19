#pragma once
#include <pebble.h>

typedef struct {
  uint32_t backlight_rgb;
  bool beeps_enabled;
} Preferences;

Preferences preferences_load(void);
void preferences_save(const Preferences *preferences);
bool preferences_update_from_message(Preferences *preferences, DictionaryIterator *iter);
