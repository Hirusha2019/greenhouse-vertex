#pragma once

#define RECEIVER_MAC {0xD0, 0xEF, 0x76, 0x45, 0x0B, 0x4C}

// Sensor Pins
#define DHT_PIN           4
#define SOIL_PIN          33
#define LDR_INSIDE_PIN    32

// Camera Pins
#define CAM_RX_PIN        16
#define CAM_TX_PIN        17

// Solar Tracker Servos (Corrected)
#define TRACK_X_SERVO_PIN 18
#define TRACK_Y_SERVO_PIN 19

// Relay Pins
#define PUMP_RELAY_PIN    13
#define FAN_RELAY_PIN     12
#define MIST_RELAY_PIN    14
#define HEATER_RELAY_PIN  27
#define LIGHT_RELAY_PIN   26

// Others
#define VENT_SERVO_PIN    25
#define LDR_LEFT_PIN      34
#define LDR_RIGHT_PIN     35
#define LDR_TOP_PIN       36
#define LDR_BOTTOM_PIN    39

#define TEMP_HIGH 29.0
#define TEMP_LOW 20.0
#define HUM_LOW 55.0
#define SOIL_DRY_PERCENTAGE 25
#define INSIDE_LIGHT_THRESHOLD 1000