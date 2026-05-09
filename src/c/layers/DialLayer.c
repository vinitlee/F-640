#include "DialLayer.h"

struct DialLayer
{
    Layer *layer;
};

typedef struct
{
    GColor dial_color;
    GColor digits_color;
    GColor screen_color;
    GColor shadow_color;
    GColor outer_bezel_color;
    GColor deco_1_color;
    GColor lines_color;
    GColor deco_3_color;
    GColor mini_button_color;
    GColor deco_1_palette[2];
    GColor deco_2_palette[2];
    GColor deco_3_palette[2];
    GBitmap *back_bmp;
    GBitmap *up_bmp;
    GBitmap *down_bmp;
    GBitmap *select_bmp;
    GBitmap *logo_bmp;
    GBitmap *subtitle_bmp;
    GBitmap *core_bmp;
    GBitmap *ip_rating_bmp;
    GRect outer_bezel_rect;
    GRect screen_rect;
    GRect inner_bezel_rect;
    GRect logo_rect;
    GRect subtitle_rect;
    GRect ip_rating_rect;
    GRect core_rect;
    GPoint divider_line[2];
} DialLayerData;

static DialLayerData *dial_layer_get_data(DialLayer *self)
{
    return (DialLayerData *)layer_get_data(self->layer);
}

static void dial_layer_update_proc(Layer *layer, GContext *ctx)
{
    DialLayerData *data = (DialLayerData *)layer_get_data(layer);
    GRect bounds = layer_get_bounds(layer);

    // Background
    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, bounds, 0, GCornerNone);

    // Screen Area
    graphics_context_set_antialiased(ctx, true);
    // Outer Bezel
    GRect outer_bezel_rect = data->outer_bezel_rect;
    graphics_context_set_fill_color(ctx, data->dial_color);
    graphics_fill_rect(ctx, outer_bezel_rect, 30, GCornersAll);
    graphics_context_set_stroke_color(ctx, data->outer_bezel_color);
    graphics_context_set_stroke_width(ctx, 4);
    graphics_draw_round_rect(ctx, outer_bezel_rect, 30);

    // Screen
    GRect screen_rect = data->screen_rect;
    graphics_context_set_fill_color(ctx, data->screen_color);
    graphics_fill_rect(ctx, screen_rect, 11, GCornersAll);

    // Inner Bezel
    GRect inner_bezel_rect = data->inner_bezel_rect;
    graphics_context_set_stroke_color(ctx, data->lines_color);
    graphics_context_set_stroke_width(ctx, 1);
    graphics_draw_round_rect(ctx, inner_bezel_rect, 15);

    // Top
    graphics_context_set_antialiased(ctx, false);
    // Divider
    graphics_context_set_stroke_color(ctx, data->lines_color);
    graphics_context_set_stroke_width(ctx, 1);
    graphics_draw_line(ctx, data->divider_line[0], data->divider_line[1]);

    // Button Labels
    // Rects
    GRect label_rect = GRect(0, 0, 11, 5);
    graphics_context_set_fill_color(ctx, data->mini_button_color);
    label_rect.origin = data->divider_line[0];
    label_rect.origin.y += 4;

    graphics_context_set_compositing_mode(ctx, GCompOpSet);

    graphics_fill_rect(ctx, label_rect, 1, GCornersAll);
    graphics_draw_bitmap_in_rect(ctx, data->back_bmp, GRect(label_rect.origin.x + (11 + 2), label_rect.origin.y, 24, 5));

    label_rect.origin.x = data->divider_line[1].x - 11 + 1;
    graphics_fill_rect(ctx, label_rect, 1, GCornersAll);
    graphics_draw_bitmap_in_rect(ctx, data->up_bmp, GRect(label_rect.origin.x - (24 + 2), label_rect.origin.y, 24, 5));

    label_rect.origin.y += 5 + 3;
    graphics_fill_rect(ctx, label_rect, 1, GCornersAll);
    graphics_draw_bitmap_in_rect(ctx, data->select_bmp, GRect(label_rect.origin.x - (24 + 2), label_rect.origin.y, 24, 5));

    label_rect.origin.y += 5 + 3;
    graphics_fill_rect(ctx, label_rect, 1, GCornersAll);
    graphics_draw_bitmap_in_rect(ctx, data->down_bmp, GRect(label_rect.origin.x - (24 + 2), label_rect.origin.y, 24, 5));

    graphics_draw_bitmap_in_rect(ctx, data->logo_bmp, data->logo_rect);
    graphics_draw_bitmap_in_rect(ctx, data->subtitle_bmp, data->subtitle_rect);
    graphics_draw_bitmap_in_rect(ctx, data->ip_rating_bmp, data->ip_rating_rect);
    graphics_draw_bitmap_in_rect(ctx, data->core_bmp, data->core_rect);
}
DialLayer *dial_layer_create(GRect frame)
{
    DialLayer *self = malloc(sizeof(*self));
    if (!self)
    {
        return NULL;
    }

    self->layer = layer_create_with_data(frame, sizeof(DialLayerData));
    if (!self->layer)
    {
        free(self);
        return NULL;
    }

    DialLayerData *data = dial_layer_get_data(self);

    GBitmap *labels_atlas = gbitmap_create_with_resource(RESOURCE_ID_BUTTON_LABELS);
    GRect sub_rect = GRect(0, 0, 24, 5);
    data->back_bmp = gbitmap_create_as_sub_bitmap(labels_atlas, sub_rect);
    sub_rect.origin.y += 5;
    data->up_bmp = gbitmap_create_as_sub_bitmap(labels_atlas, sub_rect);
    sub_rect.origin.y += 5;
    data->select_bmp = gbitmap_create_as_sub_bitmap(labels_atlas, sub_rect);
    sub_rect.origin.y += 5;
    data->down_bmp = gbitmap_create_as_sub_bitmap(labels_atlas, sub_rect);

    data->logo_bmp = gbitmap_create_with_resource(RESOURCE_ID_DECO_EMERY);
    data->subtitle_bmp = gbitmap_create_with_resource(RESOURCE_ID_DECO_SUBTITLE);
    data->ip_rating_bmp = gbitmap_create_with_resource(RESOURCE_ID_DECO_IP_RATING);
    data->core_bmp = gbitmap_create_with_resource(RESOURCE_ID_DECO_CORE);

    dial_layer_layout(self);
    dial_layer_set_colors(self,
                          GColorBlack,
                          GColorBlack,
                          GColorPastelYellow,
                          GColorRajah,
                          GColorBlue,
                          GColorWhite,
                          GColorLightGray,
                          GColorBrass,
                          GColorDarkCandyAppleRed);

    layer_set_update_proc(self->layer, dial_layer_update_proc);

    layer_mark_dirty(self->layer);

    return self;
}
Layer *dial_layer_get_layer(DialLayer *self)
{
    if (self)
    {
        return self->layer;
    }
    return NULL;
}
void dial_layer_layout(DialLayer *self)
{
    DialLayerData *data = dial_layer_get_data(self);
    GRect bounds = layer_get_bounds(self->layer);

    data->screen_rect = grect_inset(bounds, GEdgeInsets(80, 14, 0, 14));
    data->screen_rect.size.h = 96;

    data->inner_bezel_rect = grect_inset(data->screen_rect, GEdgeInsets(-3));

    data->outer_bezel_rect = grect_inset(bounds, GEdgeInsets(6, 5));

    data->divider_line[0] = GPoint(bounds.origin.x + 14, data->screen_rect.origin.y - 32);
    data->divider_line[1] = GPoint(bounds.origin.x + bounds.size.w - 14 - 1, data->divider_line[0].y);

    data->logo_rect = gbitmap_get_bounds(data->logo_bmp);
    data->subtitle_rect = gbitmap_get_bounds(data->subtitle_bmp);
    data->logo_rect.origin = data->divider_line[0];
    data->logo_rect.origin.y -= (data->divider_line[0].y - 6) / 2;
    data->subtitle_rect.origin = data->logo_rect.origin;
    data->logo_rect.origin.y -= data->logo_rect.size.h / 2;
    data->subtitle_rect.origin.y -= data->subtitle_rect.size.h / 2;
    data->logo_rect.origin.x += 6;
    data->subtitle_rect.origin.x = data->divider_line[1].x - data->subtitle_rect.size.w - 6;
    data->ip_rating_rect = gbitmap_get_bounds(data->ip_rating_bmp);
    data->core_rect = gbitmap_get_bounds(data->core_bmp);
    data->ip_rating_rect.origin = data->screen_rect.origin;
    data->ip_rating_rect.origin.x = data->divider_line[0].x;
    data->ip_rating_rect.origin.y += data->screen_rect.size.h + 10;
    data->core_rect.origin = data->ip_rating_rect.origin;
    data->core_rect.origin.x = data->divider_line[1].x - data->core_rect.size.w;
    data->ip_rating_rect.origin.x += 6;
    data->core_rect.origin.x -= 6;
}
void dial_layer_set_colors(DialLayer *self,
                           GColor dial_color,
                           GColor digits_color,
                           GColor screen_color,
                           GColor shadow_color,
                           GColor outer_bezel_color,
                           GColor deco_1_color,
                           GColor lines_color,
                           GColor deco_3_color,
                           GColor mini_button_color)
{
    DialLayerData *data = dial_layer_get_data(self);
    data->dial_color = dial_color;
    data->digits_color = digits_color;
    data->screen_color = screen_color;
    data->shadow_color = shadow_color;
    data->outer_bezel_color = outer_bezel_color;
    data->deco_1_color = deco_1_color;
    data->lines_color = lines_color;
    data->deco_3_color = deco_3_color;
    data->mini_button_color = mini_button_color;

    data->deco_1_palette[1] = GColorClear;
    data->deco_2_palette[1] = GColorClear;
    data->deco_3_palette[1] = GColorClear;

    data->deco_1_palette[0] = data->deco_1_color;
    data->deco_2_palette[0] = data->lines_color;
    data->deco_3_palette[0] = data->deco_3_color;

    gbitmap_set_palette(data->logo_bmp, data->deco_1_palette, false);

    gbitmap_set_palette(data->back_bmp, data->deco_2_palette, false);
    gbitmap_set_palette(data->up_bmp, data->deco_2_palette, false);
    gbitmap_set_palette(data->select_bmp, data->deco_2_palette, false);
    gbitmap_set_palette(data->down_bmp, data->deco_2_palette, false);
    gbitmap_set_palette(data->ip_rating_bmp, data->deco_2_palette, false);

    gbitmap_set_palette(data->subtitle_bmp, data->deco_3_palette, false);
    gbitmap_set_palette(data->core_bmp, data->deco_3_palette, false);

    layer_mark_dirty(self->layer);
}
GRect dial_layer_get_subframe(DialLayer *self)
{
    DialLayerData *data = dial_layer_get_data(self);
    return data->screen_rect;
}
void dial_layer_destroy(DialLayer *self)
{
    if (self)
    {
        layer_destroy(self->layer);
    }
}