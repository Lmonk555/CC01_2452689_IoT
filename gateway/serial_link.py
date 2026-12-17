import json
import random
import time


class SerialLink:
    """JSON lines to and from the YoloUNO over USB."""

    def __init__(self, port):
        import serial
        self.ser = serial.Serial(port, 115200, timeout=1)

        self.pending = bytearray()
        self.discard = False

    def read(self):
        # A timeout can return a fragment. Only parse newline-terminated frames.
        chunk = self.ser.readline(1024)
        if not chunk:
            return None
        complete = chunk.endswith(b"\n")
        if self.discard or len(self.pending) + len(chunk) > 1024:
            self.pending.clear()
            self.discard = not complete
            return None
        self.pending.extend(chunk)
        if not complete:
            return None
        line = bytes(self.pending).strip()
        self.pending.clear()
        if not line.startswith(b"{"):
            if line.startswith(b"["):
                print("  device:", line.decode(errors="replace"))
            return None
        try:
            data = json.loads(line.decode("utf-8"))
        except (ValueError, RecursionError):
            print("[USB] skipped malformed JSON")
            return None
        return data if isinstance(data, dict) else None

    def send(self, command):
        self.ser.write((json.dumps(command) + "\n").encode())


class FakeLink:
    """Stands in for the board so the cloud side can be tested without it."""

    def __init__(self):
        self.fan, self.auto = False, True

    def read(self):
        time.sleep(2)
        temp = round(random.uniform(27, 33), 1)
        if random.random() < 0.03:          # occasional spike for the anomaly demo
            temp += 9
        if self.auto:
            self.fan = temp >= 30 or (self.fan and temp >= 29)
        return {"temperature": temp, "humidity": round(random.uniform(50, 75), 1),
                "level": int(temp >= 30), "fan": self.fan, "auto": self.auto,
                "relay": self.fan, "link": True}

    def send(self, command):
        if "fan" in command:
            self.fan, self.auto = command["fan"], False
        if "auto" in command:
            self.auto = command["auto"]
