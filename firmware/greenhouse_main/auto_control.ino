#include "config.h"
extern float temperature;
extern float humidity;
extern int soilPercentage;
extern int insideLdrReading;
extern bool autoMode;
extern bool pumpCmd, fanCmd, mistCmd, heaterCmd;
extern int lightCmd;

void relayPump(bool on);
void relayFan(bool on);
void relayMist(bool on);
void relayHeater(bool on);
void relayGrowLight(bool on);

void applyAutomaticRules() {
  if (temperature > TEMP_HIGH) { relayFan(true); relayHeater(false); } 
  else if (temperature < TEMP_LOW) { relayHeater(true); relayFan(false); } 
  else { relayFan(false); relayHeater(false); }

  relayMist(humidity < HUM_LOW);
  relayPump(soilPercentage < SOIL_DRY_PERCENTAGE);
  relayGrowLight(insideLdrReading < INSIDE_LIGHT_THRESHOLD);
}

void applyAutoControl() {
  if (autoMode) {
    applyAutomaticRules();
    return;
  }
  relayPump(pumpCmd);
  relayFan(fanCmd);
  relayMist(mistCmd);
  relayHeater(heaterCmd);
  relayGrowLight(lightCmd > 20);
}