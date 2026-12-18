#pragma once

typedef enum {
  AUDIO_CUE_APPEAR
} AudioCue;

void audio_init(void);
void audio_deinit(void);
void audio_play(AudioCue cue);
