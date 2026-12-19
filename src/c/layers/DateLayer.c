#include "DateLayer.h"
#include "../date_display.h"
#include <string.h>

#define DATE_RIGHT_MARGIN 5
#define DATE_TOP_MARGIN 8
#define DATE_HEIGHT 32
#define DATE_GLYPH_BOX_WIDTH 32

typedef struct {
  GFont font;
  GColor digits;
  GColor shadow;
  char active[DATE_DISPLAY_BUFFER_SIZE];
} DateLayerData;

static void draw_slots(GContext *ctx, GFont font, const char *slots, GColor color) {
  graphics_context_set_text_color(ctx, color);
  for (int i = 0; i < DATE_DISPLAY_SLOT_COUNT && slots[i]; ++i) {
    if (slots[i] == ' ') {
      continue;
    }
    const char glyph[] = {slots[i], '\0'};
    // Single-character calls in a box wider than any glyph cannot wrap.
    // Drawing origins are identical for the shadow and the active glyphs.
    graphics_draw_text(ctx, glyph, font,
                       GRect(date_display_slot_x(i), 0, DATE_GLYPH_BOX_WIDTH, DATE_HEIGHT),
                       GTextOverflowModeFill, GTextAlignmentLeft, NULL);
  }
}

static void date_layer_update_proc(Layer *layer, GContext *ctx) {
  DateLayerData *data = layer_get_data(layer);
  draw_slots(ctx, data->font, DATE_DISPLAY_SHADOW, data->shadow);
  draw_slots(ctx, data->font, data->active, data->digits);
}

Layer *date_layer_create(GRect screen_frame, GColor digits, GColor shadow) {
  // Preserve the original right edge, but reserve the complete 83 px shadow.
  GRect frame = GRect(screen_frame.origin.x + screen_frame.size.w - DATE_RIGHT_MARGIN - DATE_DISPLAY_WIDTH,
                      screen_frame.origin.y + DATE_TOP_MARGIN,
                      DATE_DISPLAY_WIDTH, DATE_HEIGHT);
  Layer *layer = layer_create_with_data(frame, sizeof(DateLayerData));
  if (!layer) {
    return NULL;
  }
  DateLayerData *data = layer_get_data(layer);
  data->font = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_Clasio_8o_24));
  if (!data->font) {
    layer_destroy(layer);
    return NULL;
  }
  data->digits = digits;
  data->shadow = shadow;
  data->active[0] = '\0';
  layer_set_update_proc(layer, date_layer_update_proc);
  return layer;
}

void date_layer_destroy(Layer *layer) {
  if (!layer) {
    return;
  }
  DateLayerData *data = layer_get_data(layer);
  GFont font = data->font;
  layer_destroy(layer);
  fonts_unload_custom_font(font);
}

void date_layer_set_date(Layer *layer, int month, int day) {
  if (!layer) {
    return;
  }
  DateLayerData *data = layer_get_data(layer);
  char next[DATE_DISPLAY_BUFFER_SIZE] = {0};
  date_display_format(next, sizeof(next), month, day);
  if (strcmp(data->active, next) != 0) {
    memcpy(data->active, next, sizeof(next));
    layer_mark_dirty(layer);
  }
}

void date_layer_set_colors(Layer *layer, GColor digits, GColor shadow) {
  if (!layer) {
    return;
  }
  DateLayerData *data = layer_get_data(layer);
  data->digits = digits;
  data->shadow = shadow;
  layer_mark_dirty(layer);
}
