#!/usr/bin/env python3
"""Generate the watch-side theme schema from Clay's palette manifest."""
import argparse
import json
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[1]
SOURCE = ROOT / "src/pkjs/theme.json"
DEST = ROOT / "src/c/theme_config.h"

def render():
    colors = json.loads(SOURCE.read_text())
    seen_fields, seen_keys = set(), set()
    rows = []
    for color in colors:
        field, key, value = (color[k] for k in ("field", "messageKey", "defaultValue"))
        if (not re.fullmatch(r"[a-z_][a-z0-9_]*", field)
                or not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", key)
                or not re.fullmatch(r"0x[0-9A-Fa-f]{6}", value)
                or field in seen_fields or key in seen_keys):
            raise ValueError("Invalid or duplicate theme color: " + repr(color))
        seen_fields.add(field)
        seen_keys.add(key)
        rows.append("  X({}, {}, {})".format(field, key, value))
    if not rows:
        raise ValueError("Theme must contain at least one color")
    separator = " " + chr(92) + "\n"
    return (
        "#pragma once\n\n"
        "// Generated from src/pkjs/theme.json by tools/generate_theme.py.\n"
        "// Fields are in the persisted settings order; append new fields, never reorder.\n"
        "#define THEME_COLOR_FIELDS(X)" + separator + separator.join(rows) + "\n"
    )

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    contents = render()
    previous = DEST.read_text() if DEST.exists() else None
    if contents != previous:
        if args.check:
            raise SystemExit("theme_config.h is out of date; run tools/generate_theme.py")
        DEST.write_text(contents)

if __name__ == "__main__":
    main()
