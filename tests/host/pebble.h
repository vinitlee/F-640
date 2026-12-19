// Minimal Pebble API mock used only by the host preferences/audio test.
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef union { int32_t int32; } TupleValue;
typedef struct { TupleValue *value; } Tuple;
typedef struct { Tuple *backlight; Tuple *beeps; } DictionaryIterator;
enum { MESSAGE_KEY_BacklightColor = 10009, MESSAGE_KEY_BeepsEnabled = 10010 };
typedef enum { SpeakerWaveformSquare } SpeakerWaveform;

bool persist_exists(uint32_t key);
int32_t persist_read_int(uint32_t key);
bool persist_read_bool(uint32_t key);
int persist_write_int(uint32_t key, int32_t value);
int persist_write_bool(uint32_t key, bool value);
Tuple *dict_find(DictionaryIterator *iter, uint32_t key);
void speaker_play_tone(uint32_t frequency, uint32_t duration, uint32_t gap,
                       SpeakerWaveform waveform);
