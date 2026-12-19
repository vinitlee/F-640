#!/usr/bin/env python3
"""Build a compact indexed preview from the F-640's existing art and fonts.

Run with Pillow installed after changing the watchface artwork or layout.
Palette choices are applied in the configuration WebView; no per-theme
images need regenerating when colors change.
"""
import itertools
import json
import pathlib
import struct

from PIL import Image, ImageDraw

ROOT = pathlib.Path(__file__).resolve().parents[1]
RES = ROOT / "resources"
DEST = ROOT / "src/pkjs/preview-mask.json"

# These are theme message keys, not literal colors. Index 0 is the black
# outer background. All other pixels can be recolored by a selected palette.
ROLES = [
    "Background", "DialColor", "DigitsColor", "ScreenColor", "ShadowColor",
    "OuterBezelColor", "TitleColor", "LinesColor", "DecalsColor", "MiniButtonsColor",
]
W, H = 200, 228
image = Image.new("L", (W, H), 0)
draw = ImageDraw.Draw(image)


def role(name):
    return ROLES.index(name)


def rect(x, y, w, h):
    return (x, y, x + w - 1, y + h - 1)


def asset(name, x, y, color, crop=None):
    bmp = Image.open(RES / "images" / name).convert("RGBA")
    if crop:
        bmp = bmp.crop(crop)
    for v in range(bmp.height):
        for u in range(bmp.width):
            r, g, b, a = bmp.getpixel((u, v))
            # Pebble's 1-bit source graphics use an opaque dark foreground.
            if a >= 128 and max(r, g, b) < 128:
                image.putpixel((x + u, y + v), role(color))


def pbf_glyphs(name):
    """Read the version-3 PBF resources in this project."""
    raw = (RES / name).read_bytes()
    version, _, count, _, buckets, offset_size, header_size, _ = struct.unpack_from("<BBHHBBBB", raw)
    if version != 3 or offset_size != 2:
        raise ValueError("Unsupported preview PBF format: " + name)
    table = header_size + buckets * 4
    data = table + count * 4
    glyphs = {}
    for i in range(count):
        codepoint, offset = struct.unpack_from("<HH", raw, table + i * 4)
        start = data + offset
        width, height, left, top, advance = struct.unpack_from("<BBbbB", raw, start)
        bitmap = raw[start + 5:start + 5 + (width * height + 7) // 8]
        glyphs[chr(codepoint)] = (width, height, left, top, advance, bitmap)
    return glyphs


def text(glyphs, value, x, y, color):
    for ch in value:
        width, height, left, top, advance, bitmap = glyphs[ch]
        for v in range(height):
            for u in range(width):
                i = v * width + u
                if bitmap[i // 8] & (1 << (i % 8)):
                    px, py = x + left + u, y + top + v
                    if 0 <= px < W and 0 <= py < H:
                        image.putpixel((px, py), role(color))
        x += advance


# Match the native DialLayer's Emery layout, at one pixel per preview pixel.
draw.rounded_rectangle(rect(5, 6, 190, 216), radius=30,
                       fill=role("DialColor"), outline=role("OuterBezelColor"), width=4)
draw.rounded_rectangle(rect(14, 80, 172, 96), radius=11, fill=role("ScreenColor"))
draw.rounded_rectangle(rect(11, 77, 178, 102), radius=15, outline=role("LinesColor"))
draw.line((14, 48, 185, 48), fill=role("LinesColor"))
for x, y, index, label_x in [(14, 52, 0, 27), (175, 52, 1, 149),
                              (175, 60, 2, 149), (175, 68, 3, 149)]:
    draw.rounded_rectangle(rect(x, y, 11, 5), radius=1, fill=role("MiniButtonsColor"))
    asset("labels.png", label_x, y, "LinesColor", (0, index * 5, 24, index * 5 + 5))
asset("emery.png", 20, 22, "TitleColor")
asset("subtitle.png", 105, 24, "DecalsColor")
asset("ip_rating.png", 20, 186, "LinesColor")
asset("core.png", 137, 186, "DecalsColor")

# Fixed representative date/time. Match the on-watch positions and draw the
# inactive segments first, then overlay the active glyphs.
date = pbf_glyphs("Clasio_8o_24.pbf")
seconds = pbf_glyphs("Clasio_8o_32.pbf")
hours = pbf_glyphs("Clasio_8o_Cond_48.pbf")
for font, shadow, active, x, y in [
    (date, "1_-__", "12-18", 98, 90),
    (hours, "__:__", "15:28", 18, 120),
    (seconds, "__", "00", 138, 136),
]:
    text(font, shadow, x, y, "ShadowColor")
    text(font, active, x, y, "DigitsColor")

# The preview is a small run-length encoded index map shared by all themes.
# No browser network calls or per-preset image assets.
runs = []
for index, pixels in itertools.groupby(image.tobytes()):
    runs.extend((sum(1 for _ in pixels), index))
DEST.write_text(json.dumps({"width": W, "height": H, "roles": ROLES, "runs": runs},
                           separators=(",", ":")) + "\n")
