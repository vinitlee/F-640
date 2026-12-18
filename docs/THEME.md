# Theme configuration

F-640's settings page presents named presets instead of individual color pickers.
Tap a preview to select a palette, then **Apply theme** to close Clay and send
the complete palette to the watch.

## Adding or editing themes

- `src/pkjs/theme.json` defines the nine native fields, existing AppMessage
  keys, and the default Original palette. Original uses these values unchanged.
- `src/pkjs/theme-presets.json` is the list of named presets. Each entry has an
  ID, name, description and a map of color overrides keyed by the existing
  message keys. Missing overrides inherit Original. Keep IDs stable so users'
  saved selections can be restored.
- Use the Pebble 64-color RGB palette: each channel is 00, 55, AA or FF. The
  phone preview displays these same values.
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
not a live watch screenshot or exact emulator render. To regenerate it after
artwork or geometry changes, run `python3 tools/generate_preview.py` with
Pillow installed. Pillow is not required for a normal Pebble build.

The configuration page is a separate WebView, and Clay returns settings via
`pebblejs://close#` on submission. It does not expose the PebbleKit JS
AppMessage bridge there. The page previews selections locally and sends the
watch one message on Apply; it does not attempt unsupported live updates.

The outer black background, transparent backgrounds, and backlight remain
outside the palette.
