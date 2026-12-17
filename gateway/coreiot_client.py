# Adapted from LAB1 lab1_device.py
import json

import paho.mqtt.client as mqtt

KEYS = {"FAN": "fan", "AUTO": "auto"}


class CoreIotClient:
    def __init__(self, token, broker, port, on_command):
        self.on_command = on_command
        self.state = {"fan": False, "auto": True}
        self.client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
        self.client.username_pw_set(token)
        self.client.on_connect = self._on_connect
        self.client.on_message = self._on_message
        self.client.connect_async(broker, port, keepalive=60)
        self.client.loop_start()

    def _on_connect(self, client, userdata, flags, reason_code, properties):
        if reason_code == 0:
            print("Connected to CoreIOT")
            client.subscribe("v1/devices/me/rpc/request/+")
        else:
            print("Connection failed:", reason_code)

    def _on_message(self, client, userdata, msg):
        request_id = msg.topic.split("/")[-1]
        try:
            req = json.loads(msg.payload)
        except json.JSONDecodeError:
            return
        method, params = req.get("method", ""), req.get("params")
        print("RPC:", method, params)
        key = KEYS.get(method[len("getState"):])   # "setState" has the same length
        if key is None:
            return
        if method.startswith("setState"):
            self.state[key] = bool(params)
            if key == "fan":
                self.state["auto"] = False
            self.on_command({key: bool(params)})
        client.publish("v1/devices/me/rpc/response/" + request_id,
                       json.dumps(self.state[key]))

    def publish(self, data):
        self.state.update({k: data[k] for k in ("fan", "auto") if k in data})
        self.client.publish("v1/devices/me/telemetry", json.dumps(data), qos=1)

    def stop(self):
        self.client.disconnect()
        self.client.loop_stop()
