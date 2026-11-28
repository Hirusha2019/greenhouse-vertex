#include "config_receiver.h"
#include <WiFi.h>
#include <esp_now.h>

// Sensor Variables
float temperature = 0.0;
float humidity = 0.0;
int soil = 0;
int insideLight = 0;

void initWiFi();
void initFirebase();
void initEspNow();
void uploadToFirebase();
void checkControlsAndSend();

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n=== ESP-NOW Receiver (Firebase Gateway) ===");

  initWiFi();     
  initEspNow();   
  initFirebase();

  Serial.println("Setup Complete.");
}

void loop() {
  checkControlsAndSend(); 
  uploadToFirebase();     
}