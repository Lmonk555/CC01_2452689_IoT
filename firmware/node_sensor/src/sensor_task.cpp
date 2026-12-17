#include <Arduino.h>
#include <DHT20.h>
#include "config.h"
#include "global.h"
#include "tasks.h"




// ================================================================================================
// ================================================================================================
// ================================================================================================





static DHT20 dht;


void sensorInit()
{
  if (!dht.begin()) Serial.println("[SENSOR] DHT20 not found");
}


void sensor_task(void *pv)
{
  float tBuf[AVG_N], hBuf[AVG_N];
  int idx = 0, count = 0;

  while (1)
  {
    xSemaphoreTake(i2cMutex, portMAX_DELAY);
    int status = dht.read();
    float t = dht.getTemperature();
    float h = dht.getHumidity();
    xSemaphoreGive(i2cMutex);

    if (status == DHT20_OK)
    {
      tBuf[idx] = t;
      hBuf[idx] = h;
      idx = (idx + 1) % AVG_N;
      if (count < AVG_N) count++;
      float ts = 0, hs = 0;
      for (int i = 0; i < count; i++) { ts += tBuf[i]; hs += hBuf[i]; }
      setReading(ts / count, hs / count);
      Serial.printf("[SENSOR] raw %.1f %.1f avg %.1f %.1f\n", t, h, ts / count, hs / count);
    }
    else
    {
      setSensorError();
      Serial.printf("[SENSOR] read error %d\n", status);
    }
    vTaskDelay(SAMPLE_MS);
  }
}
