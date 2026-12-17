import argparse
import time

import config
from coreiot_client import CoreIotClient
from serial_link import FakeLink, SerialLink


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--fake", action="store_true", help="run without the board")
    args = parser.parse_args()

    link = FakeLink() if args.fake else SerialLink(config.SERIAL_PORT)
    cloud = CoreIotClient(config.ACCESS_TOKEN, config.BROKER, config.PORT, link.send)
    last_sent = 0
    try:
        while True:
            data = link.read()
            if data and time.time() - last_sent >= 2:
                last_sent = time.time()
                cloud.publish(data)
                print("Sent:", data)
    except KeyboardInterrupt:
        print("Stopping...")
    finally:
        cloud.stop()


if __name__ == "__main__":
    main()
