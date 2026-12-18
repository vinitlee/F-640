# Theme configuration

Edit `src/pkjs/theme.json` to change the default palette or the names shown in Clay.
Each entry contains a native field, its existing AppMessage key, RGB hex default,
and the phone-facing label.

- `src/pkjs/config.js` builds the Clay color pickers from this manifest.
- `tools/generate_theme.py` generates `src/c/theme_config.h` from the same manifest.
  The build invokes it automatically; run `python3 tools/generate_theme.py --check`
  to check the generated header without rewriting it.
- `src/c/theme.c` loads/saves the palette and applies incoming AppMessage colors.
- Native component layers receive the current theme colors. For the LCD, all
  active time, second and date segments use DigitsColor and all inactive
  segments use ShadowColor.

Existing saved settings use key 0 and the original nine GColor fields in their
original order. They are retained; changing a default affects fresh installs
or newly appended colors, not saved colors. Append fields (and add corresponding
message keys in package.json) rather than reordering or removing existing fields,
which would break persistence compatibility.

The default manifest preserves the existing Clay palette. The outer black
background, transparent layer backgrounds and backlight are separate from the
Clay palette and retain their existing behavior.
