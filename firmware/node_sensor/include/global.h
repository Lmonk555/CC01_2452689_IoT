#pragma once
#include <Arduino.h>

struct State {
  float temp = 0, hum = 0;   // moving averages
  bool  valid = false;       // false until a good reading / after a failed one
  int   level = 0;           // 0 normal, 1 caution, 2 danger
  bool  fan = false;         // commanded
  bool  autoMode = true;
  bool  relay = false;       // reported by the C6
  bool  link = false;        // C6 heard within the last 3 s
  uint32_t rx = 0, lost = 0; // ESP-NOW status packets received / missed
};

void  stateInit();
State getState();
void  setReading(float t, float h);
void  setSensorError();
void  setFan(bool on);       // manual command: also leaves auto mode
void  setAuto(bool on);
void  setLink(bool relay, uint16_t seq);

extern SemaphoreHandle_t i2cMutex;   // DHT20 and LCD share the bus
