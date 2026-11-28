#include <ESP32Servo.h>
#include "config.h"
extern float temperature;
extern float humidity;
Servo ventServo;

void initVentControl() {
  ventServo.attach(VENT_SERVO_PIN);
  ventServo.write(0);
}

void updateVentFlap() {
  if (!isnan(temperature)) {
    if (temperature > TEMP_HIGH || humidity > 80) ventServo.write(90);
    else if (temperature < TEMP_LOW) ventServo.write(0);
    else ventServo.write(45);
  }
}