#pragma once
#include <stddef.h>

// Fixed LCD layout: [partial 1][digit][digit][-][digit][digit].
#define DATE_DISPLAY_SHADOW "1__-__"
#define DATE_DISPLAY_SLOT_COUNT 6
#define DATE_DISPLAY_BUFFER_SIZE (DATE_DISPLAY_SLOT_COUNT + 1)

// Advances from Clasio_8o_24.pbf: all digits and '_' are 18 px, '-' is 11 px.
#define DATE_DISPLAY_DIGIT_ADVANCE 18
#define DATE_DISPLAY_DASH_ADVANCE 11
#define DATE_DISPLAY_WIDTH (5 * DATE_DISPLAY_DIGIT_ADVANCE + DATE_DISPLAY_DASH_ADVANCE)

// Format the active segments. A space means leave that slot entirely inactive.
void date_display_format(char *buffer, size_t capacity, int month, int day);
// X offset of a slot (0 through DATE_DISPLAY_SLOT_COUNT - 1).
int date_display_slot_x(int slot);
