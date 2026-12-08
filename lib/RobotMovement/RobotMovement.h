#pragma once

#include <stdint.h>

namespace RobotMovement {

bool begin();
bool isReady();
void drive(int16_t leftSpeed, int16_t rightSpeed);
void stop();
void handle();

}  // namespace RobotMovement