#include "theme.h"

#define THEME_SETTINGS_KEY 0

Theme theme_defaults(void) {
  return (Theme){
#define THEME_DEFAULT(field, key, value) .field = GColorFromHEX(value),
    THEME_COLOR_FIELDS(THEME_DEFAULT)
#undef THEME_DEFAULT
  };
}

Theme theme_load(void) {
  Theme defaults = theme_defaults();
  // Same key and field order as the previous ClaySettings struct.
  // An appended field retains its default when loading an older record.
  int size = persist_get_size(THEME_SETTINGS_KEY);
  if (size > 0 && (size_t)size <= sizeof(Theme)) {
    Theme stored = defaults;
    if (persist_read_data(THEME_SETTINGS_KEY, &stored, (size_t)size) == size) {
      return stored;
    }
  }
  return defaults;
}

void theme_save(const Theme *theme) {
  persist_write_data(THEME_SETTINGS_KEY, theme, sizeof(*theme));
}

void theme_update_from_message(Theme *theme, DictionaryIterator *iter) {
#define THEME_UPDATE(field, key, default_hex) \
  do { \
    Tuple *tuple = dict_find(iter, MESSAGE_KEY_##key); \
    if (tuple) { \
      theme->field = GColorFromHEX(tuple->value->int32); \
    } \
  } while (0);
  THEME_COLOR_FIELDS(THEME_UPDATE)
#undef THEME_UPDATE
}
