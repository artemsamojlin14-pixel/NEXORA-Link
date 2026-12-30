#!/usr/bin/env python3
"""Generate genuine NEXORA XMB artwork assets for the PS3 package."""
import math
import os
import struct
import zlib

ROOT = os.path.join(os.path.dirname(__file__), "..", "assets")
PKG = os.path.join(ROOT, "package")
os.makedirs(PKG, exist_ok=True)

def png(path, width, height, pixel):
    raw = bytearray()
    for y in range(height):
        raw.append(0)
        for x in range(width):
            raw.extend(pixel(x, y))
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xffffffff)
    data = b"\x89PNG\r\n\x1a\n"
    data += chunk(b"IHDR", struct.pack(">2I5B", width, height, 8, 2, 0, 0, 0))
    data += chunk(b"IDAT", zlib.compress(bytes(raw), 8))
    data += chunk(b"IEND", b"")
    with open(path, "wb") as f:
        f.write(data)

def icon_pixel(x, y):
    dx, dy = x - 63.5, y - 63.5
    glow = max(0.0, 1.0 - math.sqrt(dx*dx + dy*dy) / 100.0)
    r = int(5 + 7 * glow)
    g = int(13 + 28 * glow)
    b = int(27 + 48 * glow)
    # A geometric cyan N mark, centered in a rounded-square field.
    if 22 <= x <= 105 and 20 <= y <= 108:
        if (abs(x - (25 + (y - 20) * 0.72)) < 5 or
            abs(x - (102 - (y - 20) * 0.72)) < 5 or
            (20 <= y <= 29 and 22 <= x <= 105) or
            (99 <= y <= 108 and 22 <= x <= 105)):
            r, g, b = 66, 217, 245
    return (r, g, b)

def splash_pixel(x, y):
    # Deep blue gradient with fine deterministic grain and subtle diagonal light.
    t = y / 359.0
    wave = 0.5 + 0.5 * math.sin((x * 0.012) + (y * 0.008))
    grain = ((x * 37 + y * 71 + (x * y) * 13) % 17) - 8
    glow = max(0.0, 1.0 - math.sqrt((x - 470)**2 + (y - 90)**2) / 500.0)
    r = int(max(0, min(255, 5 + 10*t + 5*glow + grain)))
    g = int(max(0, min(255, 13 + 20*t + 35*glow + 2*wave + grain)))
    b = int(max(0, min(255, 29 + 25*t + 55*glow + 3*wave + grain)))
    # Cyan horizon and understated grid accents.
    if abs(y - (230 + int(18 * math.sin(x * 0.009)))) < 2:
        r, g, b = 24, 112, 145
    if x % 80 < 1 or y % 60 < 1:
        r, g, b = min(255, r + 5), min(255, g + 9), min(255, b + 12)
    return (r, g, b)

png(os.path.join(ROOT, "ICON0.PNG"), 128, 128, icon_pixel)
png(os.path.join(PKG, "PIC1.PNG"), 640, 360, splash_pixel)
print("Generated ICON0.PNG and PIC1.PNG")
