# F-640: future PDC font migration

The watchface currently draws its time, seconds, date and inactive LCD segments using PBF fonts in `TextLayer`s (time/seconds) and a custom fixed-slot `DateLayer` (date). The font resources remain PBF.

## Inventory of changes required

1. **Font resources:** Replace the three `Clasio_8o_*` PBF definitions in `package.json` with the PDC master resources (or a generated packed resource). Include all glyphs actually used by the time, seconds, date, and segment shadows: digits 0–9, colon, dash, and full seven-segment underscore. If the PDC digits-only library is reused, punctuation and shadow glyphs need new definitions or dedicated graphics.
2. **Drawing API:** `TextLayer` and `text_layer_set_font` will not render PDCs. Use a custom `Layer` update procedure, loading masters with `gdraw_command_image_create_with_resource` or the PVF library. Draw each glyph at an explicitly computed position. If animating, keep original masters plus separate mutable command images.
3. **Lifetime:** Load glyph/master assets once at window initialization; free all PDC command images and mutable copies when the window unloads. Do not create/load assets on every minute tick or draw.
4. **Typography:** Replace the two time/seconds `GFont` handles and the date layer's `GFont` with font instances at the desired sizes. Store each glyph's advance width, baseline offset, kerning/spacing, and line-height in the manifest or metrics. Explicitly compute time, second, and date frames; do not assume PBF's baseline or bounding boxes will match.
5. **Alignment:** Preserve the fixed right edge of the date and separate month/day slots; do not simply concatenate glyph advances from the left. Verify months 1, 9, 10, 12 and days 1, 9, 10, 31. Retain the shared `date_display_slot_x()` positioning of the date's shadow and foreground; update the PBF-specific 18 px digit and 11 px dash advances for PDC metrics.
6. **Inactive segments:** Draw the dim/inactive date shadow as `1__-__`, behind the active date, with exactly the intended seven-segment background glyphs. The requested six-glyph shadow includes an extra leading partial digit; it stays inactive, while the last two month slots and two day slots display right-aligned values with blank leading digits. Replace the time `__:__` and seconds `__` shadows similarly.
7. **Colors and layering:** The date already uses `DigitsColor` and `ShadowColor`. The time/seconds do not yet use both settings consistently; wire them to the same settings while retaining shadow-before-active z-order.
8. **Updates and animation:** `tick_timer_service` remains at minute precision for the main clock. Any font-weight animation needs its own timer or frame scheduler, active only while animating. Handle layer invalidation with `layer_mark_dirty` rather than changing `TextLayer` strings.
9. **Footprint and performance:** Check heap use, resource size, draw time and frame-rate on Emery hardware; PDC assets plus mutable copies are potentially much heavier than the current PBF fonts.
10. **Acceptance tests:** Verify both 12/24-hour modes, midnight/month rollover, date alignment for 1–12, dark/light colors, inactive segments, wake/appear audio, and clean load/unload without leaked resources.

## Existing architecture

- `src/c/F-640.c`: watchface lifecycle, settings, clock/date update and time/seconds PBF layer setup.
- `src/c/layers/DateLayer.[ch]`: fixed-slot date rendering, shadow/active passes and date-font ownership.
- `src/c/date_display.[ch]`: pure date formatting and slot geometry, shared by both LCD states.
- `src/c/audio.[ch]` and `src/c/audio_config.h`: audio cue API and compile-time tuning.
- `src/c/layers/DialLayer.[ch]`: bezel and decoration rendering.

The date formatter is deliberately independent of the font renderer, so it can be reused during migration. Consider an eventual `ClockDisplayLayer` / `SegmentTextRenderer` module owning all clock/date PDC drawing and layout.
