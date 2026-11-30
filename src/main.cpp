#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#include "OTAManager.h"

#if __has_include("credentials.h")
#include "credentials.h"
#define WIFI_CREDENTIALS_AVAILABLE 1
#else
#define WIFI_CREDENTIALS_AVAILABLE 0
#endif

// OLED đã kiểm tra thực tế ở Giai đoạn 1.
constexpr uint8_t OLED_SDA_PIN = 17;
constexpr uint8_t OLED_SCL_PIN = 18;
constexpr uint8_t OLED_ADDRESS = 0x3C;
constexpr int16_t SCREEN_WIDTH = 128;
constexpr int16_t SCREEN_HEIGHT = 64;

// Đổi biểu cảm định kỳ bằng millis(), không chặn OTA hay Wi-Fi.
constexpr uint32_t EXPRESSION_INTERVAL_MS = 2500;
constexpr char OTA_HOSTNAME[] = "mini-bot";

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

uint32_t lastExpressionChangeMs = 0;
uint8_t expressionIndex = 0;

enum class Expression : uint8_t {
  HAPPY, SURPRISED, WINK, EXCITED, HEART_EYES,
  SIDE_EYE_LEFT, SIDE_EYE_RIGHT, SLEEPY, CONFUSED, SAD
};

void drawHeart(int16_t centerX, int16_t centerY) {
  display.fillCircle(centerX - 4, centerY - 3, 5, SH110X_WHITE);
  display.fillCircle(centerX + 4, centerY - 3, 5, SH110X_WHITE);
  display.fillTriangle(centerX - 9, centerY - 1, centerX + 9, centerY - 1,
                       centerX, centerY + 10, SH110X_WHITE);
}

void drawFace(Expression expression) {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  // Đôi mắt lớn, bo tròn tạo cảm giác thân thiện.
  if (expression == Expression::WINK) {
    display.fillRoundRect(20, 16, 34, 22, 10, SH110X_WHITE);
    display.drawLine(75, 27, 106, 27, SH110X_WHITE);
    display.drawLine(78, 30, 103, 30, SH110X_WHITE);
  } else if (expression == Expression::SLEEPY) {
    display.fillRoundRect(20, 22, 34, 13, 6, SH110X_WHITE);
    display.fillRoundRect(74, 22, 34, 13, 6, SH110X_WHITE);
  } else if (expression == Expression::SURPRISED) {
    display.fillRoundRect(20, 11, 34, 31, 15, SH110X_WHITE);
    display.fillRoundRect(74, 11, 34, 31, 15, SH110X_WHITE);
  } else {
    display.fillRoundRect(20, 16, 34, 25, 12, SH110X_WHITE);
    display.fillRoundRect(74, 16, 34, 25, 12, SH110X_WHITE);
  }

  // Đồng tử đen và chấm sáng nhỏ.
  if (expression == Expression::HEART_EYES) {
    drawHeart(37, 27);
    drawHeart(91, 27);
  } else if (expression != Expression::WINK && expression != Expression::SLEEPY) {
    const int16_t pupilY = expression == Expression::EXCITED ? 22 : 23;
    int16_t leftPupilX = 37;
    int16_t rightPupilX = 91;
    if (expression == Expression::SIDE_EYE_LEFT) {
      leftPupilX -= 5;
      rightPupilX -= 5;
    } else if (expression == Expression::SIDE_EYE_RIGHT) {
      leftPupilX += 5;
      rightPupilX += 5;
    }
    display.fillCircle(leftPupilX, pupilY, 7, SH110X_BLACK);
    display.fillCircle(rightPupilX, pupilY, 7, SH110X_BLACK);
    display.fillCircle(leftPupilX - 2, pupilY - 2, 2, SH110X_WHITE);
    display.fillCircle(rightPupilX - 2, pupilY - 2, 2, SH110X_WHITE);
  } else {
    display.fillCircle(91, 27, 7, SH110X_BLACK);
    display.fillCircle(89, 25, 2, SH110X_WHITE);
  }

  // Miệng thay đổi theo biểu cảm.
  switch (expression) {
    case Expression::HAPPY:
    case Expression::HEART_EYES:
    case Expression::SIDE_EYE_LEFT:
    case Expression::SIDE_EYE_RIGHT:
      display.fillRoundRect(48, 47, 32, 12, 6, SH110X_WHITE);
      display.fillRoundRect(52, 46, 24, 7, 4, SH110X_BLACK);
      break;
    case Expression::SURPRISED:
      display.drawRoundRect(55, 46, 18, 15, 8, SH110X_WHITE);
      break;
    case Expression::WINK:
      display.drawLine(54, 51, 74, 51, SH110X_WHITE);
      display.drawLine(57, 53, 71, 53, SH110X_WHITE);
      break;
    case Expression::EXCITED:
      display.fillRoundRect(46, 45, 36, 16, 8, SH110X_WHITE);
      display.drawLine(51, 50, 77, 50, SH110X_BLACK);
      display.fillCircle(64, 57, 3, SH110X_BLACK);
      break;
    case Expression::SLEEPY:
      display.drawLine(55, 52, 73, 52, SH110X_WHITE);
      break;
    case Expression::CONFUSED:
      display.drawLine(55, 51, 72, 48, SH110X_WHITE);
      break;
    case Expression::SAD:
      display.drawLine(52, 55, 58, 50, SH110X_WHITE);
      display.drawLine(58, 50, 70, 50, SH110X_WHITE);
      display.drawLine(70, 50, 76, 55, SH110X_WHITE);
      break;
  }

  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(500);  // Chỉ chờ Serial khởi động; cập nhật màn hình không dùng delay().

  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  Serial.println(F("Khoi tao OLED thong tin..."));

  if (!display.begin(OLED_ADDRESS, true)) {
    Serial.println(F("Loi: khong khoi tao duoc OLED tai 0x3C."));
    return;
  }

  WiFi.mode(WIFI_STA);
#if WIFI_CREDENTIALS_AVAILABLE
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print(F("Dang ket noi Wi-Fi"));
  const uint32_t wifiStartMs = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - wifiStartMs < 20000) {
    OTAManager::handle();
    delay(100);
    Serial.print('.');
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("\nWi-Fi da ket noi. IP: %s\n",
                  WiFi.localIP().toString().c_str());
    OTAManager::begin(OTA_HOSTNAME);
  } else {
    Serial.println(F("\nKhong ket noi duoc Wi-Fi; tiep tuc offline."));
  }
#else
  Serial.println(F("Chua co include/credentials.h; OTA chua duoc bat."));
#endif

  lastExpressionChangeMs = millis();
  drawFace(Expression::HAPPY);
  Serial.println(F("OLED san sang: mat va mieng bieu cam."));
}

void loop() {
  OTAManager::handle();
  const uint32_t nowMs = millis();
  if (nowMs - lastExpressionChangeMs >= EXPRESSION_INTERVAL_MS) {
    lastExpressionChangeMs = nowMs;
    constexpr uint8_t EXPRESSION_COUNT = 10;
    expressionIndex = (expressionIndex + 1) % EXPRESSION_COUNT;
    drawFace(static_cast<Expression>(expressionIndex));
  }
}