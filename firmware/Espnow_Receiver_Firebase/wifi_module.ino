#include <WiFi.h>
#include "config_receiver.h"

void initWiFi() {
  WiFi.mode(WIFI_STA); 
  Serial.print("Connecting to WiFi ");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi Connected!");
  Serial.print("IP: "); Serial.println(WiFi.localIP());
  Serial.print("Channel: "); Serial.println(WiFi.channel());
}