# Smart Room Monitor and Fan Controller

**HCMUT · CO3037 Internet of Things · CC01 · Semester 261**

The Yolo UNO measures room temperature and humidity and controls a mini fan. In AUTO mode, the fan starts at 30 °C and stops below 29 °C. A PC gateway sends readings to CoreIOT, detects unusual changes and forwards remote commands to the board.

| Student name | Student ID | Assigned tasks | Weight |
|---|---|---|---:|
| Nguyễn Đức Phi Long | 2452689 | Hardware, firmware, gateway, anomaly detection, CoreIOT, testing, report and demo | 100% |

## Technology elements

| ID | Element | Implementation | Points |
|---|---|---|---:|
| T06 | ESP-NOW | S3 fan commands and C6 status replies | 1.5 |
| T07 | On-device web server | Live readings and fan controls over the S3 access point | 1.0 |
| T08 | PC gateway | USB serial to MQTT, with CoreIOT commands back to the S3 | 1.0 |
| T09 | Gateway AI | Isolation Forest scores changes in temperature and humidity | 1.0 |
| T10 | Local interface | Readings, chart, event log and controls on the PC | 1.0 |
| T11 | CoreIOT dashboard | Remote monitoring and FAN/AUTO switches | 1.0 |
| T12 | Rule chain | High temperature triggers cooling. Recovery restores AUTO. | 1.0 |
| T13 | Alerts | Web notifications for high temperature and sensor anomalies | 0.5 |
| | **Total selected** | | **8.0** |

## Setup

- **Hardware** — Yolo UNO ESP32-S3, ESP32-C6 relay board, DHT20, I²C LCD1602, traffic light LED, dual button, mini fan module and two USB data cables.
- **Software** — VS Code with PlatformIO, Python 3 with pip and a CoreIOT account.

1. Follow the [wiring guide](docs/step1-2.md). Open each firmware folder separately in PlatformIO. Set the upload and monitor ports for each board, then upload both projects.
2. Close the S3 serial monitor. From the repository root, run these commands in PowerShell.

   ```powershell
   cd gateway
   python -m pip install -r requirements.txt
   if (!(Test-Path config.py)) { Copy-Item config.example.py config.py }
   ```

3. In `config.py`, set `ACCESS_TOKEN` to the CoreIOT device token and `SERIAL_PORT` to the **S3** port. Run `python main.py`.
4. Open the [PC dashboard](http://127.0.0.1:8000). For direct control, join `RoomMonitor-S3` on a phone and open [192.168.4.1](http://192.168.4.1). See [CoreIOT setup](coreiot/README.md) for cloud automation.

## Repository

```text
CC01_2452689_IoT/
├── README.md
├── coreiot/
│   ├── README.md
│   ├── room_monitor_rule_chain.json
│   └── scripts/
├── docs/
│   ├── step1-2.md
│   └── step3-6.md
├── firmware/
│   ├── node_sensor/       # S3 sensors, fan and web server
│   ├── node_actuator/     # C6 ESP-NOW receiver and replies
│   └── shared/            # Packet definitions
└── gateway/               # Python gateway, local UI and AI tests
```

[Wiring and dashboard](docs/step1-2.md) · [ESP-NOW, web control, AI and demo](docs/step3-6.md)
