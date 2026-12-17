// S3 side of the ESP-NOW link (broadcast, so no MAC addresses to configure).
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_arduino_version.h>
#include "../../shared/protocol.h"
#include "global.h"
#include "tasks.h"

static const uint8_t BCAST[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

static void onStatus(const uint8_t *data, int len) {
  if (len != sizeof(StatusPacket)) return;
  StatusPacket p;
  memcpy(&p, data, sizeof p);
  if (p.magic != PKT_STATUS) return;
  setLink(p.relay, p.seq);
}

#if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
static void onRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) { onStatus(data, len); }
#else
static void onRecv(const uint8_t *mac, const uint8_t *data, int len) { onStatus(data, len); }
#endif

void espnowInit() {              // call after startAP()
  if (esp_now_init() != ESP_OK) { Serial.println("[NOW] init failed"); return; }
  esp_now_register_recv_cb(onRecv);
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, BCAST, 6);
  peer.channel = 0;
  peer.ifidx = WIFI_IF_AP;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
  Serial.println("[NOW] ready");
}

void espnow_task(void *pv) {
  uint16_t seq = 0;
  while (1) {
    CmdPacket p = {PKT_CMD, (uint8_t)getState().fan, seq++};
    esp_now_send(BCAST, (uint8_t *)&p, sizeof p);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}
