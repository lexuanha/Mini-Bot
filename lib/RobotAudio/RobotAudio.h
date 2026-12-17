#pragma once

#include <stdint.h>

namespace RobotAudio {

bool begin();
void handle();
void playExpression(uint8_t expressionIndex);
void playTestTone();
void playMusic();
void stopMusic();
bool isMusicPlaying();
void setVolumePercent(uint8_t volumePercent);
uint8_t volumePercent();

}  // namespace RobotAudio
