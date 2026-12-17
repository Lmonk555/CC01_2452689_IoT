#pragma once
#include <stdint.h>

#define NOW_CHANNEL  1          // S3 access point and C6 both use this channel
#define PKT_CMD      0xA1
#define PKT_STATUS   0xB2
#define FAILSAFE_MS  5000       // relay switches off if no command arrives for this long

struct __attribute__((packed)) CmdPacket {      // S3 -> C6, every 500 ms
  uint8_t  magic;
  uint8_t  fan;
  uint16_t seq;
};

struct __attribute__((packed)) StatusPacket {   // C6 -> S3, every 1 s
  uint8_t  magic;
  uint8_t  relay;
  uint16_t seq;
  uint32_t uptime_s;
};
