#pragma once

#include <Adafruit_GFX.h>
#include <stdint.h>

namespace RobotExpressions {

enum class Expression : uint8_t {
  ANGRY_CENSOR,
  KISS,
  RELAXED,
  HEART_TONGUE,
  LAUGHING,
  SAD,
  HEART_EYES,
  BANDAGED,
  DROOLING,
  WAVING,
  GRINNING,
  COOL,
  SMILING,
  SURPRISED,
  TEARFUL_LAUGH,
  FROWNING,
  COUNT
};

// Vẽ một khuôn mặt tĩnh (mắt và miệng) lên màn hình Adafruit_GFX.
// Caller quyết định lúc nào gọi để tự tạo animation nếu muốn.
void draw(Adafruit_GFX& display, Expression expression,
          uint16_t foreground, uint16_t background);

}  // namespace RobotExpressions