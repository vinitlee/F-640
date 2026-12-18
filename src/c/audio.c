#include <pebble.h>
#include "audio.h"
#include "audio_config.h"

void audio_init(void) {
}

void audio_deinit(void) {
}

void audio_play(AudioCue cue) {
#if AUDIO_ENABLED
  switch (cue) {
    case AUDIO_CUE_APPEAR:
      speaker_play_tone(AUDIO_APPEAR_FREQUENCY_HZ,
                        AUDIO_APPEAR_DURATION_MS,
                        AUDIO_APPEAR_GAP_MS,
                        SpeakerWaveformSquare);
      break;
    default:
      break;
  }
#else
  (void)cue;
#endif
}
