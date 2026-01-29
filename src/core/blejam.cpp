#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEClient.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include "config.h"
#include "blejam.h"
#include "esp_wifi.h"
#include "BluetoothSerial.h"

// SPI buses
SPIClass hspi(HSPI);
SPIClass vspi(VSPI);

// Radios
RF24 radio1(RF1_CE, RF1_CSN);
RF24 radio2(RF2_CE, RF2_CSN);

int ch1 = 2;  // nRF24 channel for BLE CH37 (2402MHz)
int ch2 = 80; // nRF24 channel for BLE CH39 (2480MHz)

bool initRF()
{
    // Initialize each SPI bus once
    vspi.begin(18, 19, 23, RF1_CSN); // VSPI for radio1
    hspi.begin(14, 12, 13, RF2_CSN); // HSPI for radio2

    delay(50);

    // Bind radios to the correct SPI bus
    if (!radio1.begin(&vspi))
    {
        Serial.println("Radio1 init failed!");
        return false;
    }

    if (!radio2.begin(&hspi))
    {
        Serial.println("Radio2 init failed!");
        return false;
    }

    // Configure radios
    RF24 *radios[] = {&radio1, &radio2};
    for (auto r : radios)
    {
        r->powerUp();
        delayMicroseconds(1500);
        r->setAutoAck(false);
        r->setRetries(0, 0);
        r->setPALevel(RF24_PA_MAX);
        r->setDataRate(RF24_2MBPS);
        r->setCRCLength(RF24_CRC_DISABLED);
        r->stopListening();
    }

    Serial.println("Both radios initialized OK");
    return true;
}

void start_blejam()
{
    Serial.println("Starting RF noise...");

    // Radios are already bound to VSPI/HSPI, no need to SPI.begin()/end()
    radio1.startConstCarrier(RF24_PA_MAX, 45);
    radio2.startConstCarrier(RF24_PA_MAX, 45);
}

void stop_blejam()
{
    Serial.println("Stopping RF noise...");

    // Stop carrier without touching SPI
    radio1.stopConstCarrier();
    radio2.stopConstCarrier();

    radio1.stopListening();
    radio2.stopListening();
    radio1.powerDown();
    radio2.powerDown();
    vspi.end();
    hspi.end();
    SPI.end();

    ESP.restart();
}

void blejam_loop()
{
    ch1 = random(1, 84);
    ch2 = random(1, 84);

    // Do NOT call SPI.begin()/end() here again
    radio1.setChannel(ch1);
    radio2.setChannel(ch2);
}

int getBLECH1() { return ch1; }
int getBLECH2() { return ch2; }
