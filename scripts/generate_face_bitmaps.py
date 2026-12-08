"""Generate 90x64, 1-bit Adafruit_GFX bitmaps from the 4x4 faces.png sheet."""

from pathlib import Path

from PIL import Image


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "faces.png"
OUTPUT = ROOT / "lib" / "RobotExpressions" / "FaceBitmaps.h"
NAMES = [
    "ANGRY_CENSOR", "KISS", "RELAXED", "HEART_TONGUE",
    "LAUGHING", "SAD", "HEART_EYES", "BANDAGED",
    "DROOLING", "WAVING", "GRINNING", "COOL",
    "SMILING", "SURPRISED", "TEARFUL_LAUGH", "FROWNING",
]


def main():
    sheet = Image.open(SOURCE).convert("L")
    if sheet.size != (640, 640):
        raise ValueError(f"Expected 640x640 source sheet, got {sheet.size}")

    # Centers follow the 4x4 reference grid. A 130px crop excludes gutters
    # while retaining the original circular face outline and hand details.
    centers_x = (102, 248, 393, 538)
    centers_y = (105, 249, 393, 538)
    lines = [
        "// Generated from faces.png by scripts/generate_face_bitmaps.py.",
        "// 90x64, 1-bit, MSB-first rows for Adafruit_GFX::drawBitmap.",
        "#pragma once", "#include <stdint.h>", "", "namespace FaceBitmaps {",
    ]

    for index, name in enumerate(NAMES):
        row, col = divmod(index, 4)
        cx, cy = centers_x[col], centers_y[row]
        crop = sheet.crop((cx - 65, cy - 46, cx + 65, cy + 46))
        image = crop.resize((90, 64), Image.Resampling.LANCZOS)
        pixels = image.load()
        data = []
        for y in range(64):
            for byte_x in range(12):
                byte = 0
                for bit in range(8):
                    # Dark source ink becomes foreground; pale paper/watermark
                    # becomes background. Threshold removes most gray artifacts.
                    pixel_x = byte_x * 8 + bit
                    if pixel_x < 90 and pixels[pixel_x, y] < 125:
                        byte |= 0x80 >> bit
                data.append(byte)
        lines.append(f"static const uint8_t {name}[768] = {{")
        for start in range(0, len(data), 16):
            lines.append("  " + ", ".join(f"0x{v:02X}" for v in data[start:start + 16]) + ",")
        lines.extend(["};", ""])

    lines.append("}  // namespace FaceBitmaps")
    OUTPUT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"Generated {OUTPUT} with {len(NAMES)} 90x64 bitmaps")


if __name__ == "__main__":
    main()