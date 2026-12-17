import json
import random
import time


class SerialLink:
    """JSON lines to and from the YoloUNO over USB."""

    def __init__(self, port):
        import serial
        self.ser = serial.Serial(port, 115200, timeout=1)

    def read(self):
        line = self.ser.readline().decode(errors="ignore").strip()
        if not line.startswith("{"):
            if line:
                print("  device:", line)
            return None
        try:
            return json.loads(line)
        except json.JSONDecodeError:
            return None

    def send(self, command):
        self.ser.write((json.dumps(command) + "\n").encode())


class FakeLink:
    """Stands in for the board so the cloud side can be tested without it."""

    def __init__(self):
        self.fan, self.auto = False, True

    def read(self):
        time.sleep(2)
        temp = round(random.uniform(27, 33), 1)
        if self.auto:
            self.fan = temp >= 30 or (self.fan and temp >= 29)
        return {"temperature": temp, "humidity": round(random.uniform(50, 75), 1),
                "level": int(temp >= 30), "fan": self.fan, "auto": self.auto}

    def send(self, command):
        if "fan" in command:
            self.fan, self.auto = command["fan"], False
        if "auto" in command:
            self.auto = command["auto"]
