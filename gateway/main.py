import argparse
import time

import config
from anomaly import AnomalyDetector
from coreiot_client import CoreIotClient
from serial_link import FakeLink, SerialLink
from web_ui import WebUI


def valid_frame(data):
    if not isinstance(data, dict):
        return False
    # S3 omits all three measurement fields on a DHT20 error.
    if not any(k in data for k in ("temperature", "humidity", "level")):
        return all(type(data.get(k)) is bool for k in ("fan", "auto", "relay", "link"))
    t, h = data.get("temperature"), data.get("humidity")
    return (type(t) in (int, float) and -40 <= t <= 85
            and type(h) in (int, float) and 0 <= h <= 100)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--fake", action="store_true", help="run without the board")
    args = parser.parse_args()

    link = FakeLink() if args.fake else SerialLink(config.SERIAL_PORT)
    detector = AnomalyDetector()

    def command(cmd, source):
        link.send(cmd)
        ui.log(f"command {cmd} from {source}")

    ui = WebUI(config.WEB_PORT, lambda c: command(c, "local page"))
    cloud = CoreIotClient(config.ACCESS_TOKEN, config.BROKER, config.PORT,
                          lambda c: command(c, "CoreIOT"))
    ui.start()

    last_sent, prev = 0, {}
    try:
        while True:
            data = link.read()
            if not data:
                continue
            if not valid_frame(data):
                print("[USB] skipped incomplete or invalid sample")
                continue
            if "temperature" in data:
                flagged, score = detector.update(data["temperature"], data["humidity"])
                if score is not None:
                    data["anomaly"] = int(flagged)
                    data["anomaly_score"] = round(score, 3)
            elif prev.get("temperature") is not None:
                ui.log("sensor error")

            for key, text in (("level", "level changed to {}"), ("fan", "fan is now {}"),
                              ("auto", "auto mode is now {}"), ("link", "ESP-NOW link is now {}"),
                              ("anomaly", "anomaly flag is now {}")):
                if key in data and key in prev and data[key] != prev[key]:
                    ui.log(text.format(data[key]))
            prev = dict(data)

            ui.update(data)
            if time.time() - last_sent >= 2:
                last_sent = time.time()
                cloud.publish(dict(data, room_monitor=True))
                print("Sent:", data)
    except KeyboardInterrupt:
        print("Stopping...")
    finally:
        cloud.stop()


if __name__ == "__main__":
    main()
