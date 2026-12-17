# Room Monitor • T12 and T13

## Install and test locally
Back up the two files you will replace. Merge this archive into code/ alongside firmware/ and gateway/. Preserve gateway/config.py. No C6 changes. The S3 drives the four-wire OhStem fan module through its SIG input on D9 (GPIO18). Keep the propeller clear during boot. Use only the module with its driver, never a bare motor on GPIO. Keep both relay boards unloaded. In the current diagnostic firmware the C6 reports relay OFF even when the S3 fan runs.

Upload node_sensor. On http://192.168.4.1 check MANUAL ON/OFF and actual rotation. If nothing moves, power off and check the connector and SIG position before changing the pin. AUTO uses the rolling average, starting at 30 °C and stopping below 29 °C. A sensor error retains the last command. The S3 fan does not depend on the C6 link.

Close the S3 serial monitor. Keep the laptop online and use a phone for S3 Wi-Fi. In gateway/ run python -m pip install -r requirements.txt then python main.py. Check config.py for the S3 port, token and WEB_PORT = 8000. Look for Connected to CoreIOT and Sent. Confirm room_monitor is boolean true in Latest telemetry and test http://localhost:8000. Keep the gateway running for live RPC. Avoid --fake with a live token.

## CoreIOT rule chain
Export a backup first. In the chain that receives the device telemetry, keep the existing Save Timeseries connection. From Message Type Switch add another Post telemetry connection to a Script Filter named Room using scripts/room.js. Choose JavaScript for all script nodes. These files are node bodies, not rule-chain exports. The marker limits these branches to tagged telemetry. Disable any previous overlapping fan automation.

Connect Room's True output to ALL FOUR Script Filters below in parallel. Connect only each filter's True output as shown. Leave False unused. Keep alarm types identical, including spaces and case. Use the incoming device as originator and leave default details scripts in place.

|Filter body|Action node|Type|Next relation and node|
|---|---|---|---|
|hot.js|Create alarm, CRITICAL|High temperature|Created → Script Transformation using FAN.js → Success → RPC Call Request|
|cool.js|Clear alarm|High temperature|Cleared → Script Transformation using AUTO.js → Success → RPC Call Request|
|anomaly.js|Create alarm, WARNING|Sensor anomaly|No action required|
|normal.js|Clear alarm|Sensor anomaly|No action required|

Set RPC timeout to 10 seconds if available. Leave Updated unconnected. Inspect Failure on both RPC nodes. Save the entire chain. If your edition uses different relations, check the node help before wiring. A generic Success on every telemetry message can cause repeated commands.

At 35 °C or above the new alarm requests manual ON once. Below 33 °C a cleared alarm requests AUTO, even if previously manual. In between, preserve the alarm. At 32 °C AUTO still keeps the fan running. Below 29 °C it stops. This is a one-time action, not a continuous override. Manual commands can supersede it. If an RPC fails, check connectivity and re-test with a new alarm transition. Serial telemetry confirms commanded state, not measured rotation. The anomaly key appears after model warm-up (about 30 samples). Missing values do not clear alarms.

## Notifications
In Notification center create a recipient group for your own user and enable Web/in-app delivery. Create two templates with subjects Room Monitor – High temperature and Room Monitor – Sensor anomaly. Use plain text bodies such as “Room temperature reached 35 °C. Check fan operation.” and “Unusual sensor readings detected. Inspect the sensor.” Add two enabled Alarm notification rules for new alarms only, each filtered by the matching type above. Include the test device when applying device filters. Select the appropriate template and recipient group. If Alarm rules are unavailable but Send notification exists, use that node on Created for each alarm in parallel with the heat RPC. Do not enable both approaches together. If neither feature is available, check tenant permissions. An alarm alone does not verify delivery.

## Controlled test
Use a new test device on the same chain, without active alarms. Stop main.py and run python test_rules.py in gateway/. Paste only the test device token at the hidden prompt. This publishes synthetic data to CoreIOT and can generate real web notifications. It never opens serial.

|Temperature|Anomaly|Expected|
|---|---|---|
|28|0|No alarms|
|36|1|Two new alarms and web notifications, one FAN true|
|37|1|No additional commands or new notifications|
|34|0|Only the anomaly clears|
|32|0|Heat clears, one AUTO true|

Check alarm history including cleared alarms and the notification bell. This verifies routing independently of live inference and hardware. Restart python main.py. To test the physical path without heating the sensor, use the live device RPC controls with setStateFAN and boolean true, then false, then setStateAUTO true. Check the actual fan and subsequent telemetry. For a live threshold test on a dedicated chain, start with manual OFF and no active heat alarm. Temporarily lower the hot threshold just below the current average and the clear threshold two degrees below that. Save, observe one ON, then restore 35 and 33 together when the room is below 33. Never leave test thresholds active.
