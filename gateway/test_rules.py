"""Synthetic telemetry only. Run with a dedicated test device and gateway stopped."""
import getpass
import time
import config
from coreiot_client import CoreIotClient

token = getpass.getpass("Separate CoreIOT test device token: ").strip()
if not token or token == config.ACCESS_TOKEN:
    raise SystemExit("Use a separate device to avoid changing live alarms.")
received = []
def command(cmd):
    received.append(cmd)
    print("Simulated command received:", cmd)

client = CoreIotClient(token, config.BROKER, config.PORT, command)
try:
    for _ in range(100):
        if client.client.is_connected():
            break
        time.sleep(.1)
    else:
        raise SystemExit("MQTT connection failed. Check broker and test token.")
    for temp, flag in [(28,0),(36,1),(37,1),(34,0),(32,0)]:
        print("TEST temperature", temp, "anomaly", flag)
        client.publish(dict(room_monitor=True, simulated=True, temperature=temp, anomaly=flag))
        time.sleep(6)
    print("RPC sequence:", received)
    if received != [{"fan":True},{"auto":True}]:
        raise SystemExit("Check alarm states, Created/Cleared routes and RPC failure logs.")
    print("RPC order passed. Check the bell and alarm history separately.")
finally:
    client.stop()
