#pragma once
#include <Arduino.h>
#include <vector>
#include <WiFi.h>
#include <Adafruit_SSD1306.h>

// ================= DISPLAY =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

extern Adafruit_SSD1306 display;

// ================= UI =================
#define HEADER_H 12
#define FOOTER_H 8
#define LINE_H 9
#define PADDING 2

// ================= STATES =================
enum UIState
{
    STATE_DASHBOARD,
    STATE_SCAN,
    STATE_DEAUTH,
};

extern UIState uiState;
extern uint8_t selected;

// ================= WIFI =================
struct AP
{
    String ssid;
    uint8_t ch;
    int8_t rssi;
    uint8_t bssid[6];
};

extern std::vector<AP> aps;

// ================= MENU =================
struct MenuItem
{
    String label;
    void (*action)();
};

extern std::vector<MenuItem> menu;

// ================= API =================
void ui_init();
void handleInput();
void handleDeauth();

void drawDashboard();
void drawScan();
void drawDeauth();

// menu actions
void actionDeauthScan();