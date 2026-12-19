# Theme configuration

F-640's settings page presents named presets instead of individual color pickers.
Tap a preview to select a palette, then **Apply settings** to close Clay and send
the complete palette and watch preferences to the watch.

## Adding or editing themes

- `src/pkjs/theme.json` defines the nine native fields, existing AppMessage
  keys, and the default Original palette. Original uses these values unchanged.
- `src/pkjs/theme-presets.json` is the list of named presets. Each entry has an
  ID, name, description and a map of color overrides keyed by the existing
  message keys. Missing overrides inherit Original. Keep IDs stable so users'
  saved selections can be restored.
- Use the Pebble 64-color RGB palette: each channel is 00, 55, AA or FF. The
  watch receives only these native values; the phone preview uses the measured
  appearance of each native color.
- `src/pkjs/presets.js` resolves each preset and converts its colors into
  numeric AppMessage values.
- `tools/generate_theme.py` generates `src/c/theme_config.h` from the default
  manifest during the build. Run with `--check` to verify it separately.
- `src/c/theme.c` still loads/saves and applies the same nine native colors.
  The theme ID is phone-side only. Existing saved watch palettes are retained
  until a new preset is explicitly applied.

## Preview

`src/pkjs/preview-mask.json` is a shared indexed pixel mask rendered from the
project's existing PBF glyphs and PNG decorations using Emery layout dimensions.
All preset thumbnails are recolored from that single mask at page load; changing
a palette does not require regenerating images. It is a representative preview,
not a live watch screenshot or exact emulator render.

### Reflective display calibration

`src/pkjs/display-calibration.json` stores the measured CIELAB triplets for all
64 native colors in RGB222 index order (red level × 16 + green level × 4 + blue
level). The initial data comes from a quick camera pass, not a calibrated Nix
measurement. Only L*, a*, and b* are used; the mislabeled BGR camera columns are
not included. `src/pkjs/display-preview.js` assumes D65 and converts Lab to sRGB
for the phone thumbnails, applying a configurable 1.35× L* contrast around
L*=50 while preserving a* and b*. Set `previewContrast` to 1 for the unadjusted
Lab-to-sRGB appearance. This adjustment never affects the native palette or
AppMessage. The fixed black display background is calibrated too.

The original LCD remains unchanged and is the design reference: inactive gap
4.2 L*, chromatic gap about 2.3 in the a*/b* plane. The revised presets target
roughly 4–5 L* inactive contrast, minimal chromatic mismatch, and at least 25 L*
active contrast. On-watch viewing should confirm these provisional estimates. To regenerate it after
artwork or geometry changes, run `python3 tools/generate_preview.py` with
Pillow installed. Pillow is not required for a normal Pebble build.

The configuration page is a separate WebView, and Clay returns settings via
`pebblejs://close#` on submission. It does not expose the PebbleKit JS
AppMessage bridge there. The page previews selections locally and sends the
watch one message on Apply; it does not attempt unsupported live updates.

The outer black background and transparent backgrounds remain outside the
palette. The backlight and beeps are independent watch preferences, not part of
a theme.

## Watch preferences

- `src/pkjs/preferences.js` defines five tunable RGB888 backlight choices:
  Amber (original), F-91W green, EL blue, Cool white, and Red. These are backlight
  RGB values, not limited to the 64-color reflective display palette. Amber
  retains the original `0xFF4400`; the other four are starting points to tune on
  hardware.
- `src/c/preferences_config.h` contains the native factory defaults (amber,
  beeps enabled); keep them in sync with the phone defaults.
- `src/c/preferences.c` owns their AppMessage updates and persistence. Missing
  keys retain existing settings. The watch applies them when it loads and on
  receipt of changed settings. Phone selections are persisted after the watch
  acknowledges them. Changing themes does not reset either preference.
- All application sounds go through `audio_play()`, which honors the Beeps
  toggle and the compile-time `AUDIO_ENABLED`. This does not control system
  sounds or sounds from other apps.
