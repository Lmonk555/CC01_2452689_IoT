#pragma once
#include <stdint.h>




// ================================================================================================
// ================================================================================================
// ================================================================================================





// 1 = only run the port test (LED module combinations + raw button levels)
#define PORT_TEST 0

// White port D4-D3: LED module. White port D6-D5: button module.
#define PIN_D3   6
#define PIN_D4   7
#define PIN_D5   8
#define PIN_D6   9

#define PIN_SDA  11     // red I2C ports
#define PIN_SCL  12
#define PIN_LED  48     // on-board LED, shows fan state until the relay exists
#define LCD_ADDR 33

// {D3, D4} levels for NORMAL, CAUTION, DANGER. Edit after the port test.
const uint8_t LED_TABLE[3][2] = { {1, 0}, {0, 1}, {1, 1} };

#define AVG_N        10
#define SAMPLE_MS    2000
#define T_CAUTION    30.0f
#define T_DANGER     40.0f
#define H_DRY        30.0f
#define H_CAUTION    60.0f
#define H_DANGER     70.0f
#define FAN_ON_TEMP  30.0f
#define FAN_OFF_TEMP 29.0f   // hysteresis



#define AP_SSID "RoomMonitor-S3"
#define AP_PASS "12345678"