#pragma once
#include <stddef.h>

// Longest date is "12-31" plus NUL.
#define DATE_DISPLAY_BUFFER_SIZE 6

// Keep the right-hand day field two digits wide. A single-digit month
// has a leading space, while October-December occupy both month slots.
void date_display_format(char *buffer, size_t capacity, int month, int day);
