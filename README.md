# ESP32 Multi-Mode Wireless Attack Tool

## 🛰 Hardware Connections

### nRF24L01 #1 (VSPI bus)

* **CE → D22**      : BLUE
* **CSN → D21**     : PUPLE
* **SCK → D18**     : GREEN
* **MISO → D19**    : YELLOW
* **MOSI → D23**    : ORANGE

### nRF24L01 #2 (HSPI bus)

* **CE → D16**
* **CSN → D15**
* **SCK → D14**
* **MISO → D12**
* **MOSI → D13**

### 🎮 Push Buttons (active LOW, `INPUT_PULLUP`)

* **UP → D25** YELLO
* **DOWN → D32** GREEN
* **OK → D33** BLUE

### 🖥 OLED SSD1306 (I²C mode)

* **SDA → D4**
* **SCL → D5**

### 📡 Attack Output Pins

* **RF Noise → GPIO23** : Orange
* **Status LED → GPIO2** : Onboard Blue LED

## 🚀 Features

### Attack Modes

1. **WiFi Deauth Attack**
   - Scans for WiFi networks
   - Select target AP
   - Continuously sends deauthentication frames
   - Kicks clients from selected network
   - Shows kicked client count
   - Enhanced graph visualization with activity indicators

2. **RF Noise Attack**
   - Generates RF interference with WiFi channel hopping
   - Random channel switching across 1-80 for maximum disruption
   - Hops every 50ms for comprehensive spectrum denial
   - Visual channel hopping indicators
   - Interferes with WiFi, BLE, and other 2.4GHz devices
