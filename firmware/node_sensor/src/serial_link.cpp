// One JSON object per line, both directions. Other log lines start with '['.
#include <Arduino.h>
#include <ArduinoJson.h>
#include "global.h"
#include "tasks.h"




// ================================================================================================
// ================================================================================================
// ================================================================================================





static void handleLine(const String &line)
{
  JsonDocument doc;
  if (deserializeJson(doc, line)) return;
  if (doc["fan"].is<bool>())  setFan(doc["fan"].as<bool>());
  if (doc["auto"].is<bool>()) setAuto(doc["auto"].as<bool>());
}


static void sendState()
{
  State s = getState();
  JsonDocument doc;
  if (s.valid)
  {
    doc["temperature"] = serialized(String(s.temp, 1));
    doc["humidity"] = serialized(String(s.hum, 1));
    doc["level"] = s.level;
  }

  doc["fan"] = s.fan;
  doc["auto"] = s.autoMode;
  String out;
  serializeJson(doc, out);
  Serial.println(out);
}


void serial_task(void *pv)
{
  String line;
  uint32_t lastSend = 0;

  while (1)
  {
    while (Serial.available())
    {
      char c = Serial.read();
      if (c == '\n') { handleLine(line); line = ""; }
      else if (line.length() < 128) line += c;
    }

    if (millis() - lastSend >= 2000)
    {
      lastSend = millis();
      sendState();
    }
    
    vTaskDelay(20);
  }
}
