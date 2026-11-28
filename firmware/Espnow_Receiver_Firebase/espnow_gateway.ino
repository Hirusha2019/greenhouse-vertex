#include <WiFi.h>
#include <esp_now.h>
#include <ArduinoJson.h> 
#include <FirebaseESP32.h>
#include "config_receiver.h"
#include "EspNowShared.h"

extern float temperature;
extern float humidity;
extern int soil;
extern int insideLight;

// Use Read object for controls
extern FirebaseData fbdo_read; 

uint8_t greenhouseAddress[] = GREENHOUSE_MAC;

struct_sensor_data incomingSensors;
struct_control_data controlDataToSend;

unsigned long lastControlCheck = 0;

void OnDataRecv(const esp_now_recv_info_t * info, const uint8_t *incomingData, int len) {
  memcpy(&incomingSensors, incomingData, sizeof(incomingSensors));

  temperature = incomingSensors.temperature;
  humidity = incomingSensors.humidity;
  soil = incomingSensors.soilPercentage;
  insideLight = incomingSensors.insideLdrReading;

  Serial.print("RX -> T:"); Serial.print(temperature);
  Serial.print(" H:"); Serial.println(humidity);
}

void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {}

void initEspNow() {
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  esp_now_register_recv_cb(OnDataRecv);
  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo;
  memset(&peerInfo, 0, sizeof(peerInfo)); 
  memcpy(peerInfo.peer_addr, greenhouseAddress, 6);
  peerInfo.channel = WiFi.channel(); 
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
  }
}

void checkControlsAndSend() {
  if (millis() - lastControlCheck < CONTROL_CHECK_INTERVAL) return;
  lastControlCheck = millis();

  // Using Dedicated READ object
  if (Firebase.getJSON(fbdo_read, "/controls")) {
    FirebaseJson &json = fbdo_read.jsonObject();
    FirebaseJsonData result;

    json.get(result, "autoMode"); if(result.success) controlDataToSend.autoMode = result.to<bool>();
    json.get(result, "pump");     if(result.success) controlDataToSend.pumpCmd = result.to<bool>();
    json.get(result, "fan");      if(result.success) controlDataToSend.fanCmd = result.to<bool>();
    json.get(result, "mist");     if(result.success) controlDataToSend.mistCmd = result.to<bool>();
    json.get(result, "heater");   if(result.success) controlDataToSend.heaterCmd = result.to<bool>();
    json.get(result, "light");    if(result.success) controlDataToSend.lightCmd = result.to<int>();

    esp_now_send(greenhouseAddress, (uint8_t *) &controlDataToSend, sizeof(controlDataToSend));
  }
}