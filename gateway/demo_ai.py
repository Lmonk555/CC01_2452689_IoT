"""Repeatable synthetic test of the project's actual detector. Offline by default."""
import argparse
import random
import time
import json
from getpass import getpass
from anomaly import AnomalyDetector

def replay():
    model = AnomalyDetector()
    rng = random.Random(17)
    for _ in range(30):
        model.update(round(rng.gauss(29, .25), 1), round(rng.gauss(55, .8), 1))
    print("Synthetic training samples: 30 | threshold:", model.threshold)
    results = []
    for label, t, h in [('Baseline',29,55),('Spike',33,78)] + [('Recovery',29,55)]*24:
        flag, score = model.update(t,h)
        if score is None:
            raise SystemExit("Model still warming up. Check anomaly.py.")
        print(f"{label:10} {t} C  {h}%  score={score:+.4f}  anomaly={int(flag)}")
        results.append(dict(room_monitor=True, simulated=True, anomaly=int(flag),
                            anomaly_score=round(score,5), demo_temperature=t, demo_humidity=h))
        if label == 'Recovery' and not flag:
            break
    if [x['anomaly'] for x in results[:2]] != [0,1] or results[-1]['anomaly']:
        raise SystemExit("Unexpected model result. No cloud data sent.")
    print("PASS: normal -> anomaly -> normal")
    return results

def publish(rows):
    import config
    import paho.mqtt.client as mqtt
    token = getpass("Separate test device token (hidden): ").strip()
    if not token or token == config.ACCESS_TOKEN:
        raise SystemExit("Use a separate test device token.")
    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
    client.username_pw_set(token)
    client.connect(config.BROKER, config.PORT, 30)
    client.loop_start()
    try:
        for i in range(100):
            if client.is_connected(): break
            time.sleep(.1)
        else: raise SystemExit("Check test token and connection.")
        for row in (rows[0], rows[1], rows[-1]):
            info = client.publish('v1/devices/me/telemetry',json.dumps(row),qos=1)
            info.wait_for_publish(timeout=8)
            if not info.is_published(): raise SystemExit("No broker acknowledgement.")
            print("Broker acknowledged", row)
            if row is not rows[-1]: time.sleep(6)
    finally:
        client.disconnect()
        client.loop_stop()

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--cloud',action='store_true',help='Send three test results to a separate CoreIOT device')
    args = parser.parse_args()
    rows = replay()
    if args.cloud: publish(rows)
