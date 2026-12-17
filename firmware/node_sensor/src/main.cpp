#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "global.h"
#include "tasks.h"




// ================================================================================================
// ================================================================================================
// ================================================================================================





#if PORT_TEST
void setup()
{
  Serial.begin(115200);
  pinMode(PIN_D3, OUTPUT);
  pinMode(PIN_D4, OUTPUT);
  pinMode(PIN_D5, INPUT_PULLUP);
  pinMode(PIN_D6, INPUT_PULLUP);
}


void loop()
{
  int step = (millis() / 2000) % 4;      // all 4 combinations, 2 s each
  digitalWrite(PIN_D3, step & 1);
  digitalWrite(PIN_D4, step >> 1);
  Serial.printf("D3=%d D4=%d | buttons D5=%d D6=%d\n", step & 1, step >> 1,
                digitalRead(PIN_D5), digitalRead(PIN_D6));
  delay(250);
}
#else
void setup()
{
  Serial.begin(115200);
  stateInit();
  Wire.begin(PIN_SDA, PIN_SCL);
  sensorInit();
  lcdInit();

  xTaskCreate(sensor_task, "sensor", 4096, NULL, 2, NULL);
  xTaskCreate(lcd_task,    "lcd",    4096, NULL, 1, NULL);
  xTaskCreate(led_task,    "led",    2048, NULL, 1, NULL);
  xTaskCreate(button_task, "button", 3072, NULL, 2, NULL);
  xTaskCreate(serial_task, "serial", 4096, NULL, 1, NULL);
}




// ================================================================================================
// ================================================================================================
// ================================================================================================





void loop() { vTaskDelay(1000); }
#endif




