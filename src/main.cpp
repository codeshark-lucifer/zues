#include <Arduino.h>
#include "attacks.h"
#include "blejam.h"
#include "config.h"
#include "bitmaps.h"

void setup()
{
    Serial.begin(115200);

    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);
    pinMode(BTN_OK, INPUT_PULLUP);

    Wire.begin(OLED_SDA, OLED_SCL);

    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR))
    {
        Serial.println("OLED init failed");
        while (1)
            delay(1000);
    }

    display.clearDisplay();
    display.setCursor(0, 0);
    display.drawBitmap(0, 0, banner, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
    display.display();
    delay(200);

    ui_init();

    if (!initRF())
    {
        Serial.println("Radio init failed, stopping.");
        while (1)
            delay(1000);
    }

    menu.push_back({"Deauth Attack", actionDeauthScan});
    // menu.push_back({"WiFi Pentest", actionWiFiPentest});
    menu.push_back({"JAMMER", []()
                    {
                        display.clearDisplay();
                        display.setCursor(0, 0);
                        display.print("JAMMING...\nOk stop");
                        display.drawBitmap(0, 0, knight_banner, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
                        display.display();
                        delay(500);
                        start_blejam();
                        while (auto b = digitalRead(BTN_OK) == HIGH)
                        {
                            blejam_loop();
                            if (!b)
                                break;
                        }
                        stop_blejam();
                    }});
}

void loop()
{
    display.clearDisplay();

    handleInput();
    handleDeauth();

    switch (uiState)
    {
    case STATE_DASHBOARD:
        drawDashboard();
        break;
    case STATE_SCAN:
        drawScan();
        break;
    case STATE_DEAUTH:
        drawDeauth();
        break;
    default:
        break;
    }

    display.display();
}
