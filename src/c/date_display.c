#include "date_display.h"
#include <string.h>

void date_display_format(char *buffer, size_t capacity, int month, int day) {
  if (!buffer || capacity == 0) {
    return;
  }
  if (capacity < DATE_DISPLAY_BUFFER_SIZE || month < 1 || month > 12 ||
      day < 1 || day > 31) {
    buffer[0] = '\0';
    return;
  }

  // The extra leading '1' in the requested shadow is an inactive spare slot.
  // Months and days occupy their respective right-aligned two-digit fields.
  memcpy(buffer, "   -  ", DATE_DISPLAY_BUFFER_SIZE);
  if (month >= 10) {
    buffer[1] = '0' + month / 10;
  }
  buffer[2] = '0' + month % 10;
  if (day >= 10) {
    buffer[4] = '0' + day / 10;
  }
  buffer[5] = '0' + day % 10;
}

int date_display_slot_x(int slot) {
  if (slot <= 3) {
    return slot * DATE_DISPLAY_DIGIT_ADVANCE;
  }
  return 3 * DATE_DISPLAY_DIGIT_ADVANCE + DATE_DISPLAY_DASH_ADVANCE +
         (slot - 4) * DATE_DISPLAY_DIGIT_ADVANCE;
}
