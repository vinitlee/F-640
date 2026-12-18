// Run from repo root:
// cc -std=c99 -Wall -Wextra -Werror -Itests/host -Isrc/c tests/preferences_test.c src/c/preferences.c src/c/audio.c -o /tmp/f640-preferences-test && /tmp/f640-preferences-test
#include <assert.h>
#include <stdio.h>
#include "preferences.h"
#include "audio.h"
#include "audio_config.h"

static bool present[3];
static int32_t stored[3];
static int tones;

bool persist_exists(uint32_t key) {
  assert(key == 1 || key == 2);
  return present[key];
}
int32_t persist_read_int(uint32_t key) { return stored[key]; }
bool persist_read_bool(uint32_t key) { return stored[key] != 0; }
int persist_write_int(uint32_t key, int32_t value) {
  assert(key == 1 || key == 2);
  present[key] = true;
  stored[key] = value;
  return sizeof(value);
}
int persist_write_bool(uint32_t key, bool value) {
  return persist_write_int(key, value);
}
Tuple *dict_find(DictionaryIterator *iter, uint32_t key) {
  return key == MESSAGE_KEY_BacklightColor ? iter->backlight : iter->beeps;
}
void speaker_play_tone(uint32_t frequency, uint32_t duration, uint32_t gap,
                       SpeakerWaveform waveform) {
  assert(frequency == AUDIO_APPEAR_FREQUENCY_HZ);
  assert(duration == AUDIO_APPEAR_DURATION_MS);
  assert(gap == AUDIO_APPEAR_GAP_MS);
  assert(waveform == SpeakerWaveformSquare);
  tones++;
}

int main(void) {
  Preferences p = preferences_load();
  assert(p.backlight_rgb == 0xFF4400);
  assert(p.beeps_enabled);
  audio_init();
  audio_set_enabled(p.beeps_enabled);
  audio_play(AUDIO_CUE_APPEAR);
  assert(tones == (AUDIO_ENABLED ? 1 : 0));

  TupleValue color = { .int32 = 0x00BFFF };
  TupleValue enabled = { .int32 = 0 };
  Tuple c = { .value = &color }, e = { .value = &enabled };
  DictionaryIterator message = { .backlight = &c, .beeps = &e };
  assert(preferences_update_from_message(&p, &message));
  assert(!preferences_update_from_message(&p, &message)); // No redundant writes.
  assert(p.backlight_rgb == 0x00BFFF && !p.beeps_enabled);
  audio_set_enabled(p.beeps_enabled);
  int count = tones;
  audio_play(AUDIO_CUE_APPEAR);
  assert(tones == count);
  preferences_save(&p);
  p = preferences_load();
  assert(p.backlight_rgb == 0x00BFFF && !p.beeps_enabled);
  audio_set_enabled(p.beeps_enabled);
  audio_play(AUDIO_CUE_APPEAR);
  assert(tones == count);

  // Missing keys (including theme-only messages) preserve settings.
  message = (DictionaryIterator){0};
  assert(!preferences_update_from_message(&p, &message));
  assert(p.backlight_rgb == 0x00BFFF && !p.beeps_enabled);
  message.backlight = &c;
  color.int32 = 0xFF0000;
  assert(preferences_update_from_message(&p, &message));
  assert(p.backlight_rgb == 0xFF0000 && !p.beeps_enabled);
  color.int32 = 0x1000000;
  assert(!preferences_update_from_message(&p, &message));
  message.backlight = NULL;
  message.beeps = &e;
  enabled.int32 = 2;
  assert(!preferences_update_from_message(&p, &message));
  enabled.int32 = 1;
  assert(preferences_update_from_message(&p, &message));
  assert(p.beeps_enabled && p.backlight_rgb == 0xFF0000);
  audio_set_enabled(p.beeps_enabled);
  audio_play(AUDIO_CUE_APPEAR);
  assert(tones == count + (AUDIO_ENABLED ? 1 : 0));
  audio_deinit();

  printf("Preferences persistence, partial updates and audio gate passed.\n");
  return 0;
}
