# CoreIOT

| File | Use |
|---|---|
| [room_monitor_rule_chain.json](room_monitor_rule_chain.json) | Import the complete rule chain in CoreIOT. |
| [scripts/](scripts/) | JavaScript for individual filter and RPC nodes. The JSON already includes these scripts. |

1. Back up the current chain. Under **Rule chains**, import the JSON and route the Room Monitor device profile to the imported chain. Keep one active copy of the automation.
2. Run the [gateway](../README.md#setup). Check **Latest telemetry** for `room_monitor = true`, temperature and humidity.
3. In **Notification center**, create a recipient group and a web template for each alarm. Select **Alarm created** on both notification rules.

| Alarm | Create | Clear | Fan command |
|---|---|---|---|
| High temperature · Critical | ≥ 35 °C | < 33 °C | `setStateFAN(true)` on creation, `setStateAUTO(true)` on clearing |
| Sensor anomaly · Warning | `anomaly = 1` | `anomaly = 0` | None |

Configure the [dashboard](../docs/step1-2.md#2-pc-gateway-and-coreiot-dashboard) and notifications separately. To test the rules, run `python test_rules.py` from `gateway/` with a separate device on the same chain.
