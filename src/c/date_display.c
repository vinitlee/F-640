#include "date_display.h"

void date_display_format(char *buffer, size_t capacity, int month, int day) {
  if (!buffer || capacity == 0) {
    return;
  }
  if (capacity < DATE_DISPLAY_BUFFER_SIZE || month < 1 || month > 12 ||
      day < 1 || day > 31) {
    buffer[0] = '\0';
    return;
  }

  // The month tens slot is a partial '1': inactive in January-September.
  // Month units and the zero-padded day always occupy their fixed LCD slots.
  buffer[0] = month >= 10 ? '1' : ' ';
  buffer[1] = '0' + month % 10;
  buffer[2] = '-';
  buffer[3] = '0' + day / 10;
  buffer[4] = '0' + day % 10;
  buffer[5] = '\0';
}

int date_display_slot_x(int slot) {
  if (slot <= 2) {
    return slot * DATE_DISPLAY_DIGIT_ADVANCE;
  }
  return 2 * DATE_DISPLAY_DIGIT_ADVANCE + DATE_DISPLAY_DASH_ADVANCE +
         (slot - 3) * DATE_DISPLAY_DIGIT_ADVANCE;
}
