#pragma once
#include <Arduino.h>

// Data Structure: Greenhouse -> Base Station
typedef struct struct_sensor_data {
  float temperature;
  float humidity;
  int soilPercentage;
  int insideLdrReading;
  char aiDetection[32]; 
} struct_sensor_data;

// Data Structure: Base Station -> Greenhouse
typedef struct struct_control_data {
  bool autoMode;
  bool pumpCmd;
  bool fanCmd;
  bool mistCmd;
  bool heaterCmd;
  int  lightCmd;
} struct_control_data;