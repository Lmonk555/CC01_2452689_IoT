#pragma once

void sensorInit();
void lcdInit();
void sensor_task(void *pv);
void lcd_task(void *pv);
void led_task(void *pv);
void button_task(void *pv);
void serial_task(void *pv);
