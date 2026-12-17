#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_arduino_version.h>
// USB radio test only. No relay pins configured or driven.
#include "../../shared/protocol.h"

static const uint8_t BCAST[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
static volatile bool wantOn = false;
static volatile uint32_t lastCmdMs = 0;
static bool ready = false;

static void onCommand(const uint8_t *data, int len) {
  if (len != sizeof(CmdPacket)) return;
  CmdPacket p;
  memcpy(&p, data, sizeof p);
  if (p.magic != PKT_CMD) return;
  wantOn = p.fan;
  lastCmdMs = millis();
}

#if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
static void onRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) { onCommand(data, len); }
#else
static void onRecv(const uint8_t *mac, const uint8_t *data, int len) { onCommand(data, len); }
#endif

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  if (esp_wifi_set_channel(NOW_CHANNEL, WIFI_SECOND_CHAN_NONE) != ESP_OK) return;

  if (esp_now_init() != ESP_OK) { Serial.println("[NOW] init failed"); return; }
  if (esp_now_register_recv_cb(onRecv) != ESP_OK) return;
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, BCAST, 6);
  peer.channel = 0;
  peer.ifidx = WIFI_IF_STA;
  peer.encrypt = false;
  if (esp_now_add_peer(&peer) != ESP_OK) return;
  ready = true;
  Serial.println("[NOW] ready");
}

void loop() {
  static uint16_t seq = 0;
  static uint32_t lastStatus = 0;

  if (!ready) {
    Serial.println("[NOW] setup failed, reset C6");
    delay(2000);
    return;
  }
  const uint32_t last = lastCmdMs;
  const uint32_t now = millis();
  if (now - lastStatus >= 1000) {
    lastStatus = now;
    const bool alive = last && now - last < FAILSAFE_MS;
    if (!alive) {
      Serial.println("[NOW] waiting for S3");
    } else {
      // Reply only after a recent command. Relay field stays zero in this test.
      StatusPacket p = {PKT_STATUS, 0, seq++, now / 1000};
      esp_err_t result = esp_now_send(BCAST, (uint8_t *)&p, sizeof p);
      Serial.printf("[NOW] FAN=%s | reply=%u | queue=%d | radio only\n",
                    wantOn ? "ON" : "OFF", (unsigned)p.seq, (int)result);
    }
  }
  delay(20);
}
