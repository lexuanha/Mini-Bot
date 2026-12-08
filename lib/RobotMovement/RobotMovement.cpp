#include "RobotMovement.h"

#include <Arduino.h>

namespace {

constexpr uint8_t LEFT_MOTOR_IN1_PIN = 4;
constexpr uint8_t LEFT_MOTOR_IN2_PIN = 5;
constexpr uint8_t RIGHT_MOTOR_IN1_PIN = 6;
constexpr uint8_t RIGHT_MOTOR_IN2_PIN = 7;
constexpr uint32_t MOTOR_PWM_FREQUENCY = 5000;
constexpr uint8_t MOTOR_PWM_RESOLUTION = 8;
constexpr uint32_t MOTOR_COMMAND_TIMEOUT_MS = 1000;
constexpr bool LEFT_MOTOR_REVERSED = false;
constexpr bool RIGHT_MOTOR_REVERSED = true;

bool motorControlReady = false;
bool motorsMoving = false;
uint32_t lastMotorCommandMs = 0;

void writeWheelSpeed(uint8_t forwardPin, uint8_t reversePin, int16_t speed) {
  if (speed > 0) {
    ledcWrite(forwardPin, static_cast<uint32_t>(speed));
  } else if (speed < 0) {
    ledcWrite(reversePin, static_cast<uint32_t>(-speed));
  }
}

}  // namespace

namespace RobotMovement {

bool begin() {
  const bool leftIn1Ready = ledcAttach(
      LEFT_MOTOR_IN1_PIN, MOTOR_PWM_FREQUENCY, MOTOR_PWM_RESOLUTION);
  const bool leftIn2Ready = ledcAttach(
      LEFT_MOTOR_IN2_PIN, MOTOR_PWM_FREQUENCY, MOTOR_PWM_RESOLUTION);
  const bool rightIn1Ready = ledcAttach(
      RIGHT_MOTOR_IN1_PIN, MOTOR_PWM_FREQUENCY, MOTOR_PWM_RESOLUTION);
  const bool rightIn2Ready = ledcAttach(
      RIGHT_MOTOR_IN2_PIN, MOTOR_PWM_FREQUENCY, MOTOR_PWM_RESOLUTION);

  if (!leftIn1Ready || !leftIn2Ready || !rightIn1Ready || !rightIn2Ready) {
    Serial.println(F("Loi: khong khoi tao duoc PWM cho MX1508."));
    return false;
  }

  motorControlReady = true;
  stop();
  Serial.println(F("Module di chuyen san sang."));
  return true;
}

bool isReady() {
  return motorControlReady;
}

void drive(int16_t leftSpeed, int16_t rightSpeed) {
  if (!motorControlReady) return;

  const int16_t boundedLeftSpeed = constrain(leftSpeed, -255, 255);
  const int16_t boundedRightSpeed = constrain(rightSpeed, -255, 255);
  stop();

  const int16_t actualLeftSpeed =
      LEFT_MOTOR_REVERSED ? -boundedLeftSpeed : boundedLeftSpeed;
  const int16_t actualRightSpeed =
      RIGHT_MOTOR_REVERSED ? -boundedRightSpeed : boundedRightSpeed;
  writeWheelSpeed(LEFT_MOTOR_IN1_PIN, LEFT_MOTOR_IN2_PIN, actualLeftSpeed);
  writeWheelSpeed(RIGHT_MOTOR_IN1_PIN, RIGHT_MOTOR_IN2_PIN, actualRightSpeed);

  motorsMoving = boundedLeftSpeed != 0 || boundedRightSpeed != 0;
  lastMotorCommandMs = millis();
}

void stop() {
  if (!motorControlReady) return;
  ledcWrite(LEFT_MOTOR_IN1_PIN, 0);
  ledcWrite(LEFT_MOTOR_IN2_PIN, 0);
  ledcWrite(RIGHT_MOTOR_IN1_PIN, 0);
  ledcWrite(RIGHT_MOTOR_IN2_PIN, 0);
  motorsMoving = false;
}

void handle() {
  if (motorsMoving && millis() - lastMotorCommandMs >=
                          MOTOR_COMMAND_TIMEOUT_MS) {
    stop();
    Serial.println(F("Het thoi gian an toan: motor da dung."));
  }
}

}  // namespace RobotMovement