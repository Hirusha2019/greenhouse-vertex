#include <FirebaseESP32.h>
#include <WiFi.h>
#include <time.h>
#include "config_receiver.h"

// Dual Objects
FirebaseData fbdo_write; 
FirebaseData fbdo_read;  

FirebaseAuth auth;
FirebaseConfig configFB;

extern float temperature;
extern float humidity;
extern int soil;
extern int insideLight;

unsigned long lastRealtimeUpload = 0;
unsigned long lastHistoryUpload = 0;

void initFirebase() {
  configFB.host = FIREBASE_HOST;
  configFB.signer.tokens.legacy_token = FIREBASE_AUTH;
  configFB.timeout.wifiReconnect = 10000;
  configFB.timeout.socketConnection = 10000;

  Firebase.begin(&configFB, &auth);
  Firebase.reconnectWiFi(true);

  fbdo_write.setBSSLBufferSize(1024, 1024);
  fbdo_read.setBSSLBufferSize(1024, 1024);

  Serial.println("✅ Firebase Initialized");
  configTime(TIME_OFFSET, 0, NTP_SERVER);
}

unsigned long long getCurrentMillis() {
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)) return 0;
  time_t now;
  time(&now);
  return (unsigned long long)now * 1000;
}

void uploadToFirebase() {
  unsigned long currentMillis = millis();

  // 1. FAST UPLOAD
  if (currentMillis - lastRealtimeUpload >= UPLOAD_REALTIME_INTERVAL) {
    lastRealtimeUpload = currentMillis;

    // Remove strict NaN check for debug, but ideally sensors should work
    float sendTemp = isnan(temperature) ? 0.0 : temperature;
    float sendHum  = isnan(humidity) ? 0.0 : humidity;

    FirebaseJson updateData;
    updateData.set("temperature", sendTemp);
    updateData.set("humidity", sendHum);
    updateData.set("soil", soil);
    updateData.set("light", insideLight);

    Firebase.updateNode(fbdo_write, "/sensors", updateData);
  }

  // 2. HISTORY UPLOAD
  if (currentMillis - lastHistoryUpload >= UPLOAD_HISTORY_INTERVAL) {
    lastHistoryUpload = currentMillis;

    unsigned long long timestamp = getCurrentMillis();
    if (timestamp > 1000000) { 
      FirebaseJson history;
      history.set("ts", timestamp); 
      history.set("t", temperature);
      history.set("h", humidity);
      history.set("soil", soil);
      history.set("light", insideLight);
      
      Firebase.pushJSON(fbdo_write, "/history", history);
    }
  }
}