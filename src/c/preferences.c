#include "preferences.h"
#include "preferences_config.h"

// Theme uses persistence key 0. Keep these independent of its layout.
#define BACKLIGHT_SETTINGS_KEY 1
#define BEEPS_SETTINGS_KEY 2

Preferences preferences_load(void) {
  Preferences preferences = {
    .backlight_rgb = DEFAULT_BACKLIGHT_RGB,
    .beeps_enabled = DEFAULT_BEEPS_ENABLED,
  };
  if (persist_exists(BACKLIGHT_SETTINGS_KEY)) {
    int32_t color = persist_read_int(BACKLIGHT_SETTINGS_KEY);
    if (color >= 0 && color <= 0xFFFFFF) {
      preferences.backlight_rgb = (uint32_t)color;
    }
  }
  if (persist_exists(BEEPS_SETTINGS_KEY)) {
    preferences.beeps_enabled = persist_read_bool(BEEPS_SETTINGS_KEY);
  }
  return preferences;
}

void preferences_save(const Preferences *preferences) {
  persist_write_int(BACKLIGHT_SETTINGS_KEY, (int32_t)preferences->backlight_rgb);
  persist_write_bool(BEEPS_SETTINGS_KEY, preferences->beeps_enabled);
}

bool preferences_update_from_message(Preferences *preferences, DictionaryIterator *iter) {
  bool changed = false;
  Tuple *backlight = dict_find(iter, MESSAGE_KEY_BacklightColor);
  if (backlight) {
    int32_t color = backlight->value->int32;
    if (color >= 0 && color <= 0xFFFFFF && preferences->backlight_rgb != (uint32_t)color) {
      preferences->backlight_rgb = (uint32_t)color;
      changed = true;
    }
  }
  Tuple *beeps = dict_find(iter, MESSAGE_KEY_BeepsEnabled);
  if (beeps) {
    int32_t enabled = beeps->value->int32;
    if ((enabled == 0 || enabled == 1) && preferences->beeps_enabled != (enabled == 1)) {
      preferences->beeps_enabled = enabled == 1;
      changed = true;
    }
  }
  return changed;
}
