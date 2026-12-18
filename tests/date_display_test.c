#include <assert.h>
#include <string.h>
#include "../src/c/date_display.h"

int main(void) {
  char date[DATE_DISPLAY_BUFFER_SIZE];
  assert(strcmp(DATE_DISPLAY_SHADOW, "1_-__") == 0);
  date_display_format(date, sizeof(date), 6, 8);
  assert(strcmp(date, " 6-08") == 0);
  date_display_format(date, sizeof(date), 9, 9);
  assert(strcmp(date, " 9-09") == 0);
  date_display_format(date, sizeof(date), 10, 9);
  assert(strcmp(date, "10-09") == 0);
  date_display_format(date, sizeof(date), 12, 15);
  assert(strcmp(date, "12-15") == 0);
  for (int month = 1; month <= 12; ++month) {
    for (int day = 1; day <= 31; ++day) {
      date_display_format(date, sizeof(date), month, day);
      assert(strlen(date) == DATE_DISPLAY_SLOT_COUNT);
      assert(date[0] == (month < 10 ? ' ' : '1'));
      assert(date[1] == '0' + month % 10);
      assert(date[2] == '-');
      assert(date[3] == '0' + day / 10);
      assert(date[4] == '0' + day % 10);
    }
  }
  const int expected[] = {0, 18, 36, 47, 65};
  for (int i = 0; i < DATE_DISPLAY_SLOT_COUNT; ++i) {
    assert(date_display_slot_x(i) == expected[i]);
  }
  assert(DATE_DISPLAY_WIDTH == 83);
  date_display_format(date, sizeof(date), 13, 1);
  assert(date[0] == '\0');
  return 0;
}
