#pragma once
#include <stdbool.h>

typedef enum {
  AUDIO_CUE_APPEAR
} AudioCue;

void audio_init(void);
void audio_deinit(void);
void audio_set_enabled(bool enabled);
void audio_play(AudioCue cue);
