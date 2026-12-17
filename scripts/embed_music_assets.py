from pathlib import Path


Import("env")

project_dir = Path(env.subst("$PROJECT_DIR"))
build_dir = Path(env.subst("$BUILD_DIR"))
source_path = project_dir / "resource" / "until-you.mp3"
generated_header = build_dir / "MusicAssets.h"

if not source_path.is_file():
    raise FileNotFoundError(f"Missing music file: {source_path}")

mp3_data = source_path.read_bytes()

with generated_header.open("w", encoding="ascii", newline="\n") as header:
    header.write("#pragma once\n#include <Arduino.h>\n#include <stdint.h>\n\n")
    header.write("namespace RobotAudio::MusicAssets {\n")
    header.write(
        "static const uint8_t UNTIL_YOU_MP3[] PROGMEM = {\n"
    )
    for offset in range(0, len(mp3_data), 16):
        values = ", ".join(f"0x{value:02X}" for value in mp3_data[offset : offset + 16])
        header.write(f"  {values},\n")
    header.write("};\n")
    header.write(f"constexpr size_t UNTIL_YOU_MP3_SIZE = {len(mp3_data)};\n")
    header.write("}  // namespace RobotAudio::MusicAssets\n")

env.Append(CPPPATH=[str(build_dir)])
