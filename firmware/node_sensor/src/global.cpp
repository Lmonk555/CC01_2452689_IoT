#include "global.h"
#include "config.h"

static State state;
static SemaphoreHandle_t stateMutex;
static uint32_t lastRxMs = 0;
static uint16_t lastSeq = 0;
SemaphoreHandle_t i2cMutex;

static void lock()   { xSemaphoreTake(stateMutex, portMAX_DELAY); }
static void unlock() { xSemaphoreGive(stateMutex); }

static int levelOf(float t, float h) {
  if (t >= T_DANGER || h >= H_DANGER) return 2;
  if (t >= T_CAUTION || h >= H_CAUTION || h < H_DRY) return 1;
  return 0;
}

static void applyAuto() {    // call with the lock held
  if (!state.autoMode || !state.valid) return;
  if (state.temp >= FAN_ON_TEMP) state.fan = true;
  else if (state.temp < FAN_OFF_TEMP) state.fan = false;
}

void stateInit() {
  stateMutex = xSemaphoreCreateMutex();
  i2cMutex = xSemaphoreCreateMutex();
}

State getState() {
  lock();
  State copy = state;
  copy.link = lastRxMs != 0 && millis() - lastRxMs < 3000;
  unlock();
  return copy;
}

void setReading(float t, float h) {
  lock();
  state.temp = t;
  state.hum = h;
  state.valid = true;
  state.level = levelOf(t, h);
  applyAuto();
  unlock();
}

void setSensorError() { lock(); state.valid = false; unlock(); }

void setFan(bool on) {
  lock();
  state.autoMode = false;
  state.fan = on;
  unlock();
}

void setAuto(bool on) {
  lock();
  state.autoMode = on;
  applyAuto();
  unlock();
}

void setLink(bool relay, uint16_t seq) {
  lock();
  if (state.rx > 0) {
    uint16_t gap = (uint16_t)(seq - lastSeq - 1);   // packets missed since the last one
    if (gap < 100) state.lost += gap;
  }
  lastSeq = seq;
  lastRxMs = millis();
  state.relay = relay;
  state.rx++;
  unlock();
}
