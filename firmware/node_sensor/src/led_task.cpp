#include <Arduino.h>
#include "config.h"
#include "global.h"
#include "tasks.h"

// OhStem mini fan module on D10-D9, SIG on D9. Leave D10 (NC) alone.
static constexpr uint8_t FAN_SIG = 18;

void led_task(void *pv) {
  pinMode(FAN_SIG, OUTPUT);
  digitalWrite(FAN_SIG, LOW);
  pinMode(PIN_D3, OUTPUT);
  pinMode(PIN_D4, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  bool blink = false;
  while (true) {
    State s = getState();
    digitalWrite(FAN_SIG, s.fan ? HIGH : LOW);
    digitalWrite(PIN_LED, s.fan ? HIGH : LOW);
    blink = !blink;
    int row = s.valid ? s.level : 1;
    bool lit = s.valid || blink;
    digitalWrite(PIN_D3, lit ? LED_TABLE[row][0] : LOW);
    digitalWrite(PIN_D4, lit ? LED_TABLE[row][1] : LOW);
    vTaskDelay(pdMS_TO_TICKS(250));
  }
}
