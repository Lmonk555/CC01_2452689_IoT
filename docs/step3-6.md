# Communication, control and testing

## 3. ESP-NOW and the relay board

The S3 broadcasts the fan command every 500 ms on channel 1. The C6 replies once per second while commands are arriving. Both boards use [protocol.h](../firmware/shared/protocol.h).

The S3 drives the fan directly. The C6 relay outputs stay unused, so the page can show **Fan ON** and **Relay OFF** together.

- Toggle FAN and check the C6 serial log for `FAN=ON` and `FAN=OFF`.
- Unplug the C6. The S3 marks the link lost after three seconds without a reply. Reconnect it and check that the receive counter advances again.

## 4. S3 web page

Join `RoomMonitor-S3` with the password in [config.h](../firmware/node_sensor/include/config.h). Open [192.168.4.1](http://192.168.4.1) to check the readings, status and packet counters. FAN selects manual control. MODE switches between AUTO and MANUAL.

## 5. Cloud rules, local dashboard and anomaly detection

| Test | Expected result |
|---|---|
| Open [the PC page](http://127.0.0.1:8000) while the gateway runs | The chart updates and fan changes appear in the event log. |
| Run the [CoreIOT rules](../coreiot/README.md) | A new heat alarm requests fan ON. Clearing it restores AUTO. At 32 °C the fan still runs until the average drops below 29 °C. |
| Run `python demo_ai.py` in `gateway/` | Synthetic readings produce a baseline, a spike and recovery. Isolation Forest flags scores below −0.11 after 30 training samples. |
| Run `python demo_ai.py --cloud` with a separate test device | CoreIOT receives the model results. Check the sensor alarm, notification and recovery. |

## 6. Report and video

Save screenshots and terminal logs at each stage. Commit each working change to GitHub and keep `gateway/config.py` private.

For the report, repeat the link recovery and packet loss tests and summarize the minimum, mean and maximum. In the video, show the physical fan alongside the cloud command, label simulated AI inputs and record the timestamp for each technology element.
