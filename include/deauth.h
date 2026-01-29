#ifndef DEAUTH_H
#define DEAUTH_H

#include <Arduino.h>
#include <esp_wifi.h> // Required for wifi_promiscuous_filter_t

extern IRAM_ATTR void unified_promiscuous_sniffer(void *buf, wifi_promiscuous_pkt_type_t type);
extern wifi_promiscuous_filter_t filt; // Declare filt as extern

void start_deauth(int wifi_number, int attack_type, uint16_t reason);
void stop_deauth();
void send_deauth_continuous_frames(uint8_t *target_mac, uint8_t *ap_mac, uint8_t *bssid_mac);
IRAM_ATTR void sniffer(void *buf, wifi_promiscuous_pkt_type_t type);
extern int eliminated_stations;
extern int deauth_type;

#endif