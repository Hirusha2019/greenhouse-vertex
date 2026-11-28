#include "config.h"
#include <DHT.h>

#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

float temperature = NAN;
float humidity = NAN;
int soilPercentage = 0;
int insideLdrReading = 0;

void initSensors() {
  dht.begin();
  analogReadResolution(12);
  Serial.println("Sensors Init: OK");
}

void readAllSensors() {
  // Read DHT
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  
  if (!isnan(t) && !isnan(h)) {
    temperature = t;
    humidity = h;
  } else {
    Serial.println("⚠️ Error: DHT Read Failed");
  }

  // Read Soil
  int soilReading = analogRead(SOIL_PIN);
  soilPercentage = map(soilReading, 4095, 0, 0, 100);
  soilPercentage = constrain(soilPercentage, 0, 100);

  // Read Light
  insideLdrReading = analogRead(LDR_INSIDE_PIN);

  // DEBUG PRINT
  Serial.print("📊 Sensors | Temp: "); Serial.print(temperature);
  Serial.print("C | Hum: "); Serial.print(humidity);
  Serial.print("% | Soil: "); Serial.print(soilPercentage);
  Serial.print("% | Light: "); Serial.println(insideLdrReading);
}