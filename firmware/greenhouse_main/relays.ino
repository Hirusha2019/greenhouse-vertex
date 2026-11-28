#include "config.h"

void initRelays() {
  pinMode(PUMP_RELAY_PIN, OUTPUT); digitalWrite(PUMP_RELAY_PIN, HIGH);
  pinMode(FAN_RELAY_PIN, OUTPUT);  digitalWrite(FAN_RELAY_PIN, HIGH);
  pinMode(MIST_RELAY_PIN, OUTPUT); digitalWrite(MIST_RELAY_PIN, HIGH);
  pinMode(HEATER_RELAY_PIN, OUTPUT); digitalWrite(HEATER_RELAY_PIN, HIGH);
  pinMode(LIGHT_RELAY_PIN, OUTPUT); digitalWrite(LIGHT_RELAY_PIN, HIGH);
}
void relayPump(bool on) { digitalWrite(PUMP_RELAY_PIN, on ? LOW : HIGH); }
void relayFan(bool on) { digitalWrite(FAN_RELAY_PIN, on ? LOW : HIGH); }
void relayMist(bool on) { digitalWrite(MIST_RELAY_PIN, on ? LOW : HIGH); }
void relayHeater(bool on) { digitalWrite(HEATER_RELAY_PIN, on ? LOW : HIGH); }
void relayGrowLight(bool on) { digitalWrite(LIGHT_RELAY_PIN, on ? LOW : HIGH); }