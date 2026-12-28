import struct
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

TEXT = "".join(chr(c) for c in range(33, 127)) + "ÀÉàçèéêô"
DIGITS = "0123456789X"
FONTS = (("SMALL", "600", 17, TEXT), ("TITLE", "700", 25, TEXT), ("HUGE", "700", 86, DIGITS))


def vlw(path, size, chars):
    font = ImageFont.truetype(str(path), size)
    ascent = -font.getbbox("0", anchor="ls")[1]
    descent = max(0, font.getbbox("g", anchor="ls")[3]) if "g" in chars else 0
    table, bitmaps = b"", b""
    for c in sorted(chars):
        x0, y0, x1, y1 = font.getbbox(c, anchor="ls")
        w, h = x1 - x0, y1 - y0
        image = Image.new("L", (w, h))
        ImageDraw.Draw(image).text((-x0, -y0), c, font=font, fill=255, anchor="ls")
        table += struct.pack(">7i", ord(c), h, w, round(font.getlength(c)), -y0, x0, 0)
        bitmaps += image.tobytes()
    return struct.pack(">6i", len(chars), 11, size, 0, ascent, descent) + table + bitmaps


def main():
    fonts, out = Path(sys.argv[1]), Path(__file__).parent.parent / "src"
    header = "#pragma once\n\n#include <stddef.h>\n#include <stdint.h>\n\n"
    source = '#include "font_data.h"\n'
    for name, weight, size, chars in FONTS:
        data = vlw(fonts / f"BarlowSemiCondensed-{weight}.ttf", size, chars)
        header += f"extern const uint8_t FONT_{name}_DATA[{len(data)}];\n"
        source += f"\nconst uint8_t FONT_{name}_DATA[{len(data)}] = {{\n"
        for i in range(0, len(data), 24):
            source += "    " + ",".join(str(b) for b in data[i:i + 24]) + ",\n"
        source += "};\n"
    (out / "font_data.h").write_text(header)
    (out / "font_data.cpp").write_text(source)


if __name__ == "__main__":
    main()
