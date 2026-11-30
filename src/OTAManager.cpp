#include "OTAManager.h"

#include <Arduino.h>
#include <ArduinoOTA.h>
#include <WiFi.h>

namespace OTAManager {
void begin(const char* hostname) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(F("OTA chua bat: Wi-Fi chua ket noi."));
    return;
  }

  ArduinoOTA.setHostname(hostname);
  ArduinoOTA
      .onStart([]() { Serial.println(F("OTA bat dau nap firmware.")); })
      .onEnd([]() { Serial.println(F("OTA nap xong; board se khoi dong lai.")); })
      .onProgress([](unsigned int progress, unsigned int total) {
        if (total != 0) {
          Serial.printf("OTA: %u%%\r", (progress * 100U) / total);
        }
      })
      .onError([](ota_error_t error) {
        Serial.printf("Loi OTA: %u\n", static_cast<unsigned int>(error));
      });

  ArduinoOTA.begin();
  Serial.printf("OTA san sang: %s tai %s\n", hostname,
                WiFi.localIP().toString().c_str());
}

void handle() {
  ArduinoOTA.handle();
}
}  // namespace OTAManager