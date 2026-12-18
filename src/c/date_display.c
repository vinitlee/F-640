#include "date_display.h"
#include <stdio.h>

void date_display_format(char *buffer, size_t capacity, int month, int day) {
  if (!buffer || capacity == 0) {
    return;
  }
  if (month < 1 || month > 12 || day < 1 || day > 31) {
    buffer[0] = '\0';
    return;
  }
  snprintf(buffer, capacity, "%2d-%02d", month, day);
}
