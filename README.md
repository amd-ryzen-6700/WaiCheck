# 🌊 WaiCheck — Low-Cost Solar River Water Quality Monitor

**Created by Liam Watson & Kevin Lo** | *FIRST LEGO League (FLL) Innovation Project — November 2026*

**WaiCheck** is an inexpensive, solar-powered custom alternative to traditional scientific water quality checkers. Built around an **ESP32 microcontroller** running **compiled C++ (Arduino framework)**, it monitors river pH, turbidity, and water presence in real time and streams telemetry to a public web dashboard.

🔗 **Live Dashboard:** [WaiCheck River Monitor](https://wai-check-dashboard--gugu8888.replit.app/)

---

## ⚡ Why C++ on an ESP32?
Switching from a Raspberry Pi 5 to an ESP32 saved **$213 NZD** per unit, bringing total build cost down to **$49 NZD** (compared to **$419 NZD** if sourced locally). To achieve high performance within the ESP32's tight RAM and CPU limits, we wrote the firmware in compiled C++ using fixed stack buffers (`snprintf`) and 16× ADC oversampling:

| Language | Execution Time (40M Ops) | Time Saved | Relative Speed |
| :--- | :---: | :---: | :---: |
| Python | 27.3172 s | Baseline | 1.0× |
| **C++** | **~0.34 s** | **~26.98 s (98.8% faster)** | **~80× faster** |

---

## 🛠️ Hardware & Bill of Materials (~49 NZD Total)

### Outside Enclosure
- **Waterproof Outer Shell:** [AliExpress Listing](https://aliexpress.com)
- **Solar Panel (5V–6V DC):** [AliExpress Listing](https://aliexpress.com)

### Inside Electronics
- **ESP32 Board (Duinotech XC3800 / ESP32-WROOM-32, 240 MHz, 3.3V Logic):** [AliExpress Listing](https://aliexpress.com)
- **Solar Charge Board (4.2V Li-ion Controller):** [AliExpress Listing](https://aliexpress.com)
- **Rechargeable Battery (3.7V Li-ion/LiPo):** [AliExpress Listing](https://aliexpress.com)
- **pH Sensor Module (BNC Probe):** [AliExpress Listing](https://aliexpress.com)
- **Turbidity Sensor (Optical):** [AliExpress Listing](https://aliexpress.com)
- **Water Level Sensor:** [AliExpress Listing](https://aliexpress.com)

### Signal Conditioning & Protection
- **Bulk Decoupling Capacitor (`100µF–470µF`):** Prevents brownout resets during Wi-Fi transmission bursts.
- **High-Frequency Bypass Capacitors (`100nF` ceramic):** Filters electrical noise on the pH and turbidity sensor rails.
- **Voltage Divider (`10kΩ` & `20kΩ`):** Steps down 5V analog sensor outputs to `≤ 3.3V` to protect ESP32 ADC1 pins (`GPIO32` / `G32`, `GPIO34` / `G34`, `GPIO35` / `G35`).

---

## 🚀 Building & Flashing the Firmware

1. **Configure Wi-Fi and Dashboard settings** in `src/main.cpp` (requires a **2.4 GHz** WPA2-Personal network or mobile hotspot):
   ```cpp
   const char* WIFI_SSID = "YOUR_WIFI_SSID";
   const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
   const char* DASHBOARD_URL = "[https://wai-check-dashboard--gugu8888.replit.app/](https://wai-check-dashboard--gugu8888.replit.app/)";
