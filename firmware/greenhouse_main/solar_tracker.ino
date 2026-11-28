#include <ESP32Servo.h>
#include "config.h"

Servo servoX, servoY;
int horizontalAngle = 90;
int verticalAngle = 90;

void initSolarTracker() {
  // Attached to 18 and 19 defined in config.h
  servoX.attach(TRACK_X_SERVO_PIN);
  servoY.attach(TRACK_Y_SERVO_PIN);
  servoX.write(horizontalAngle);
  servoY.write(verticalAngle);
}

void updateSolarTracker() {
  int left = analogRead(LDR_LEFT_PIN);
  int right = analogRead(LDR_RIGHT_PIN);
  int top = analogRead(LDR_TOP_PIN);
  int bottom = analogRead(LDR_BOTTOM_PIN);

  int hDiff = left - right;
  int vDiff = top - bottom;
  const int DEADZONE = 50;

  if (abs(hDiff) > DEADZONE) {
    if (hDiff > 0) horizontalAngle = max(10, horizontalAngle - 1);
    else horizontalAngle = min(170, horizontalAngle + 1);
    servoX.write(horizontalAngle);
  }

  if (abs(vDiff) > DEADZONE) {
    if (vDiff > 0) verticalAngle = max(10, verticalAngle - 1);
    else verticalAngle = min(170, verticalAngle + 1);
    servoY.write(verticalAngle);
  }
}