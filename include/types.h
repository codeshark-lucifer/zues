#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <WiFi.h>

typedef struct {
  uint8_t frame_control[2];
  uint8_t duration[2];
  uint8_t receiver[6];
  uint8_t transmitter[6];
  uint8_t bssid[6];
  uint8_t fragment_sequence[2];
  uint16_t reason;
} __attribute__((packed)) deauth_frame_t;

#endif