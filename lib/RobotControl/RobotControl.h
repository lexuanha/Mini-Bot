#pragma once

#include <stdint.h>

namespace RobotControl {

void begin(uint8_t expressionCount);
void handle();
bool takeExpressionRequest(uint8_t& expressionIndex, bool& automaticMode);

}  // namespace RobotControl