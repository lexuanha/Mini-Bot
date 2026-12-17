#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#include "OTAManager.h"
#include "RobotAudio.h"
#include "RobotControl.h"
#include "RobotMovement.h"
#include <RobotExpressions.h>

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
constexpr uint32_t EXPRESSION_INTERVAL_MS = 2000;
constexpr char OTA_HOSTNAME[] = "mini-bot";

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

uint32_t lastExpressionChangeMs = 0;
uint8_t expressionIndex = 0;
bool automaticExpressionCycling = true;
bool otaReady = false;

void setup() {
  Serial.begin(115200);
  delay(500);  // Chỉ chờ Serial khởi động; cập nhật màn hình không dùng delay().

  Serial.println(F("Khoi tao cac module robot..."));
  RobotMovement::begin();

  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  Serial.println(F("Khoi tao OLED thong tin..."));

  if (!display.begin(OLED_ADDRESS, true)) {
    Serial.println(F("Loi: khong khoi tao duoc OLED tai 0x3C."));
    return;
  }

  RobotAudio::begin();
  RobotControl::begin(
      static_cast<uint8_t>(RobotExpressions::Expression::COUNT));
#if WIFI_CREDENTIALS_AVAILABLE
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println(F("Dang ket noi Wi-Fi router; AP dieu khien van san sang."));
#else
  Serial.println(F("Chua co include/credentials.h; chi dung AP truc tiep, OTA chua bat."));
#endif

  lastExpressionChangeMs = millis();
  RobotExpressions::draw(display, RobotExpressions::Expression::ANGRY_CENSOR,
                         SH110X_WHITE, SH110X_BLACK);
  Serial.println(F("OLED san sang: mat va mieng bieu cam."));
}

void loop() {
  OTAManager::handle();
  RobotControl::handle();
  RobotMovement::handle();
  RobotAudio::handle();

  const uint32_t nowMs = millis();
  if (!otaReady && WiFi.status() == WL_CONNECTED) {
    Serial.printf("Wi-Fi router da ket noi. IP: %s\n",
                  WiFi.localIP().toString().c_str());
    OTAManager::begin(OTA_HOSTNAME);
    otaReady = true;
  }

  uint8_t requestedExpressionIndex = expressionIndex;
  bool requestedAutomaticMode = automaticExpressionCycling;
  if (RobotControl::takeExpressionRequest(requestedExpressionIndex,
                                          requestedAutomaticMode)) {
    expressionIndex = requestedExpressionIndex;
    automaticExpressionCycling = requestedAutomaticMode;
    lastExpressionChangeMs = nowMs;
    if (!automaticExpressionCycling) {
      const RobotExpressions::Expression expression =
          static_cast<RobotExpressions::Expression>(expressionIndex);
      RobotExpressions::draw(display, expression, SH110X_WHITE, SH110X_BLACK);
      RobotAudio::playExpression(expressionIndex);
    }
  }

  if (automaticExpressionCycling &&
      nowMs - lastExpressionChangeMs >= EXPRESSION_INTERVAL_MS) {
    lastExpressionChangeMs = nowMs;
    expressionIndex = (expressionIndex + 1) %
        static_cast<uint8_t>(RobotExpressions::Expression::COUNT);
    const RobotExpressions::Expression expression =
        static_cast<RobotExpressions::Expression>(expressionIndex);
    RobotExpressions::draw(display, expression, SH110X_WHITE, SH110X_BLACK);
  }
}