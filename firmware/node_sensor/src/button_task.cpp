#include <Arduino.h>
#include "config.h"
#include "global.h"
#include "tasks.h"




// ================================================================================================
// ================================================================================================
// ================================================================================================





// The idle level is learned at boot, so active-high and active-low both work.
// Do not hold a button while the board starts.
void button_task(void *pv)
{
  const uint8_t pins[2] = {PIN_D5, PIN_D6};
  int idle[2], last[2], stable[2];

  for (int i = 0; i < 2; i++)
    pinMode(pins[i], INPUT_PULLUP);

  vTaskDelay(100);

  for (int i = 0; i < 2; i++)
    idle[i] = last[i] = stable[i] = digitalRead(pins[i]);

  while (1)
  {
    for (int i = 0; i < 2; i++)
    {
      int now = digitalRead(pins[i]);
      if (now == last[i] && now != stable[i])           // same for 30 ms
      {   
        stable[i] = now;
        if (now != idle[i])
        {
          if (i == 0) setAuto(!getState().autoMode);    // D5: auto/manual
          else        setFan(!getState().fan);          // D6: toggle fan
          Serial.printf("[BTN] button %d pressed\n", i + 1);
        }
      }
      last[i] = now;
    }
    vTaskDelay(30);
  }
}
