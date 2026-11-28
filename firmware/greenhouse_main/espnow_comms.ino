#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "config.h"
#include "EspNowShared.h"

extern float temperature;
extern float humidity;
extern int soilPercentage;
extern int insideLdrReading;
extern char latestAIDetection[32]; 

bool autoMode = true;
bool pumpCmd = false;
bool fanCmd = false;
bool mistCmd = false;
bool heaterCmd = false;
int  lightCmd = 0;

uint8_t broadcastAddress[] = RECEIVER_MAC;
struct_sensor_data mySensorData;
struct_control_data incomingControls;

void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  if (status == ESP_NOW_SEND_SUCCESS) {
    // Serial.println("📡 ESP-NOW Send: Success");
  } else {
    Serial.println("❌ ESP-NOW Send: FAILED");
  }
}

void OnDataRecv(const esp_now_recv_info_t * info, const uint8_t *incomingData, int len) {
  memcpy(&incomingControls, incomingData, sizeof(incomingControls));
  autoMode = incomingControls.autoMode;
  pumpCmd  = incomingControls.pumpCmd;
  fanCmd   = incomingControls.fanCmd;
  mistCmd  = incomingControls.mistCmd;
  heaterCmd= incomingControls.heaterCmd;
  lightCmd = incomingControls.lightCmd;

  Serial.println("📥 Controls Received from Base Station");
}

void initEspNow() {
  WiFi.mode(WIFI_STA);
  
  // Force Channel 6
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_channel(6, WIFI_SECOND_CHAN_NONE);
  esp_wifi_set_promiscuous(false);

  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ ESP-NOW Init Failed");
    return;
  }
  
  esp_now_register_send_cb(OnDataSent);
  esp_now_register_recv_cb(OnDataRecv);

  esp_now_peer_info_t peerInfo;
  memset(&peerInfo, 0, sizeof(peerInfo)); 
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 6;  
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("❌ Failed to add Peer");
  } else {
    Serial.println("✅ ESP-NOW Ready (Channel 6)");
  }
}

void sendSensorData() {
  mySensorData.temperature = temperature;
  mySensorData.humidity = humidity;
  mySensorData.soilPercentage = soilPercentage;
  mySensorData.insideLdrReading = insideLdrReading;
  strncpy(mySensorData.aiDetection, latestAIDetection, 32);

  Serial.println("📤 Sending Data to Base...");
  esp_now_send(broadcastAddress, (uint8_t *) &mySensorData, sizeof(mySensorData));
}