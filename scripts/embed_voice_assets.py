import struct
import subprocess
import wave
from pathlib import Path


Import("env")

project_dir = Path(env.subst("$PROJECT_DIR"))
build_dir = Path(env.subst("$BUILD_DIR"))
assets_dir = build_dir / "voice-assets"
generated_header = build_dir / "VoiceAssets.h"
voice_generator = project_dir / "scripts" / "generate_voice_assets.ps1"
voice_names = (
    "angry",
    "kiss",
    "relaxed",
    "heart_tongue",
    "laughing",
    "sad",
    "heart_eyes",
    "bandaged",
    "drooling",
    "waving",
    "grinning",
    "cool",
    "smiling",
    "surprised",
    "tearful_laugh",
    "frowning",
)

if (
    not all((assets_dir / f"{name}.wav").is_file() for name in voice_names)
    or any(
        voice_generator.stat().st_mtime > (assets_dir / f"{name}.wav").stat().st_mtime
        for name in voice_names
        if (assets_dir / f"{name}.wav").is_file()
    )
):
    subprocess.run(
        [
            "powershell.exe",
            "-NoProfile",
            "-ExecutionPolicy",
            "Bypass",
            "-File",
            str(voice_generator),
            "-OutputDirectory",
            str(assets_dir),
        ],
        check=True,
    )

clips = []
for name in voice_names:
    with wave.open(str(assets_dir / f"{name}.wav"), "rb") as wav_file:
        if (
            wav_file.getnchannels() != 1
            or wav_file.getsampwidth() != 2
            or wav_file.getframerate() != 16000
        ):
            raise ValueError(f"{name}.wav must be 16 kHz, mono, 16-bit PCM")
        raw_samples = wav_file.readframes(wav_file.getnframes())
        samples = struct.unpack(f"<{len(raw_samples) // 2}h", raw_samples)

    downsampled = []
    for offset in range(0, len(samples) - 1, 2):
        averaged = (samples[offset] + samples[offset + 1]) // 2
        downsampled.append(max(-128, min(127, averaged // 256)))
    clips.append((name, downsampled))

with generated_header.open("w", encoding="ascii", newline="\n") as header:
    header.write("#pragma once\n#include <Arduino.h>\n\n")
    header.write("namespace RobotAudio::Assets {\n")
    header.write("struct Clip { const int8_t* samples; uint32_t sampleCount; };\n")
    for index, (name, samples) in enumerate(clips):
        header.write(f"\nstatic const int8_t CLIP_{index}_{name}[] PROGMEM = {{\n")
        for offset in range(0, len(samples), 24):
            values = ", ".join(str(value) for value in samples[offset : offset + 24])
            header.write(f"  {values},\n")
        header.write("};\n")
    header.write("\nconstexpr uint8_t EXPRESSION_COUNT = 16;\n")
    header.write("static const Clip EXPRESSION_CLIPS[] PROGMEM = {\n")
    for index, (name, samples) in enumerate(clips):
        header.write(f"  {{CLIP_{index}_{name}, {len(samples)}}},\n")
    header.write("};\n}  // namespace RobotAudio::Assets\n")

env.Append(CPPPATH=[str(build_dir)])
