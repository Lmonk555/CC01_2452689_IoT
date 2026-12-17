#include <Arduino.h>
#include "config.h"
#include "global.h"
#include "tasks.h"




// ================================================================================================
// ================================================================================================
// ================================================================================================





void led_task(void *pv)
{
  pinMode(PIN_D3, OUTPUT);
  pinMode(PIN_D4, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  bool blink = false;

  while (1)
  {
    State s = getState();
    blink = !blink;
    
    // Sensor error: blink the CAUTION pattern
    int row = s.valid ? s.level : 1;
    bool lit = s.valid || blink;
    digitalWrite(PIN_D3, lit ? LED_TABLE[row][0] : LOW);
    digitalWrite(PIN_D4, lit ? LED_TABLE[row][1] : LOW);
    digitalWrite(PIN_LED, s.fan);
    vTaskDelay(250);
  }
}
