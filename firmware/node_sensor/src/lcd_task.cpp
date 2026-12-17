#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "global.h"
#include "tasks.h"




// ================================================================================================
// ================================================================================================
// ================================================================================================





static LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);


void lcdInit()
{
  lcd.init();
  lcd.backlight();
}


void lcd_task(void *pv)
{
  const char *names[] = {"OK", "WARN", "DANG"};
  char l1[17], l2[17];

  while (1)
  {
    State s = getState();
    if (s.valid) snprintf(l1, sizeof(l1), "T:%.1fC H:%.0f%%", s.temp, s.hum);
    else         snprintf(l1, sizeof(l1), "Sensor error");
    snprintf(l2, sizeof(l2), "FAN:%s %s %s", s.fan ? "ON" : "OFF",
             s.autoMode ? "A" : "M", s.valid ? names[s.level] : "--");

    char p1[17], p2[17];        // pad to 16 so old characters are overwritten
    snprintf(p1, sizeof(p1), "%-16s", l1);
    snprintf(p2, sizeof(p2), "%-16s", l2);

    xSemaphoreTake(i2cMutex, portMAX_DELAY);
    lcd.setCursor(0, 0); lcd.print(p1);
    lcd.setCursor(0, 1); lcd.print(p2);
    xSemaphoreGive(i2cMutex);
    vTaskDelay(500);
  }
}
