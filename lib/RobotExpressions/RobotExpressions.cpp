#include "RobotExpressions.h"

#include "FaceBitmaps.h"

namespace RobotExpressions {

void draw(Adafruit_GFX& display, Expression expression, uint16_t foreground,
          uint16_t background) {
  display.fillScreen(background);
  const uint8_t index = static_cast<uint8_t>(expression);
  if (index >= static_cast<uint8_t>(Expression::COUNT)) return;

  static const uint8_t* const faces[] = {
      FaceBitmaps::ANGRY_CENSOR, FaceBitmaps::KISS,
      FaceBitmaps::RELAXED, FaceBitmaps::HEART_TONGUE,
      FaceBitmaps::LAUGHING, FaceBitmaps::SAD,
      FaceBitmaps::HEART_EYES, FaceBitmaps::BANDAGED,
      FaceBitmaps::DROOLING, FaceBitmaps::WAVING,
      FaceBitmaps::GRINNING, FaceBitmaps::COOL,
      FaceBitmaps::SMILING, FaceBitmaps::SURPRISED,
      FaceBitmaps::TEARFUL_LAUGH, FaceBitmaps::FROWNING,
  };
  display.drawBitmap(19, 0, faces[index], 90, 64, foreground, background);
  display.display();
}

}  // namespace RobotExpressions