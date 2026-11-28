#include "config.h"
#include <WiFi.h>
#include <esp_now.h>
#include "EspNowShared.h"

void initSensors();
void initRelays();
void initSolarTracker();
void initVentControl();
void initEspNow();
void initAICamera();

void readAllSensors();
void readAICamera();
void updateSolarTracker();
void updateVentFlap();
void applyAutoControl();
void sendSensorData();

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n--- GREENHOUSE SYSTEM STARTING ---");

  initSensors();
  initRelays();
  initSolarTracker();
  initVentControl();
  initAICamera();
  initEspNow();

  Serial.println("✅ Setup Complete. Loop starting...");
}

void loop() {
  readAllSensors();
  readAICamera(); 
  updateSolarTracker();
  updateVentFlap();
  applyAutoControl();
  
  sendSensorData(); 

  delay(1000); // 1 Second loop delay for readability
}