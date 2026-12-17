#pragma once
#include <Arduino.h>

struct State {
  float temp = 0, hum = 0;   // moving averages
  bool  valid = false;       // false until a good reading / after a failed one
  int   level = 0;           // 0 normal, 1 caution, 2 danger
  bool  fan = false;
  bool  autoMode = true;
};

void  stateInit();
State getState();
void  setReading(float t, float h);
void  setSensorError();
void  setFan(bool on);       // manual command: also leaves auto mode
void  setAuto(bool on);

extern SemaphoreHandle_t i2cMutex;   // DHT20 and LCD share the bus
