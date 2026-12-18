#pragma once
#include <pebble.h>
#include "theme_config.h"

// Keep the field order compatible with previously persisted Clay settings.
typedef struct {
#define THEME_MEMBER(field, key, value) GColor field;
  THEME_COLOR_FIELDS(THEME_MEMBER)
#undef THEME_MEMBER
} Theme;

Theme theme_defaults(void);
Theme theme_load(void);
void theme_save(const Theme *theme);
void theme_update_from_message(Theme *theme, DictionaryIterator *iter);
