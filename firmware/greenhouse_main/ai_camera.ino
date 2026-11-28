#include "config.h"

HardwareSerial camSerial(2);
char latestAIDetection[32] = "Waiting for Camera...";

void initAICamera() {
  camSerial.begin(115200, SERIAL_8N1, CAM_RX_PIN, CAM_TX_PIN);
  Serial.println("Camera Serial Init: OK");
}

void readAICamera() {
  if (camSerial.available()) {
    String data = camSerial.readStringUntil('\n');
    data.trim(); 

    if (data.length() > 0 && data.length() < 31) {
      data.toCharArray(latestAIDetection, 32);
      
      // DEBUG PRINT
      Serial.print("📷 Cam Received: ");
      Serial.println(latestAIDetection);
    }
  }
}