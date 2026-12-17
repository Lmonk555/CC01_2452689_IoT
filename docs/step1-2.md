# Hardware and gateway

## 1. Yolo UNO peripherals

The S3 combines the LED tasks from Lab 2 with the DHT20 and LCD from Lab 3. The sensor and display share the I²C bus. The LCD shows the average of up to ten readings, the fan state and the current mode.

| Module | Yolo UNO port | Function |
|---|---|---|
| DHT20 and LCD1602 | Two red I²C sockets | SDA 11, SCL 12. LCD address `0x21`. |
| Traffic light | D3–D4 | Green for normal, yellow for caution, red for danger |
| Dual button | D5–D6 | D5 switches modes. D6 toggles the fan and selects MANUAL. |
| Mini relay | D7–D8 | Optional, unused by the firmware |
| Mini fan module | D9–D10 | D9 (GPIO18) drives the module’s signal input. |

Power up with both buttons released. Check that the LCD updates and the fan responds to D6. D5 returns the controller to AUTO.

## 2. PC gateway and CoreIOT dashboard

1. Create a CoreIOT device and follow the [gateway setup](../README.md#setup). The checked-in PlatformIO ports are COM8 for the S3 and COM14 for the C6. Replace the example COM13 in `config.py` with the actual S3 port.
2. Check **Latest telemetry** for `temperature`, `humidity`, `fan` and `auto`. The S3 sends JSON over USB at 115200 baud. The gateway publishes it over MQTT.
3. Bind the dashboard widgets to the same device. Use the following keys and RPC methods.

| Widget | Data or command |
|---|---|
| Temperature and humidity cards, history chart | `temperature` (°C), `humidity` (%) |
| FAN switch | `getStateFAN` / `setStateFAN` |
| AUTO switch | `getStateAUTO` / `setStateAUTO` |

Send Boolean switch values. Toggle FAN from CoreIOT and check the gateway RPC log and the physical fan. Switch back to AUTO when finished.

[Continue with ESP-NOW and testing](step3-6.md)
