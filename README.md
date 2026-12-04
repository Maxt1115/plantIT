# plantIT

plantIT is a species-aware plant monitor built on a Seeed XIAO ESP32-S3 Sense for CWRU think[box]'s Embedded AI Microgrant (Fall 2026). It photographs a houseplant, identifies the species with the Pl@ntNet AI, looks up that species' ideal soil moisture on Open Plantbook, and then monitors the soil with a capacitive sensor, showing the plant's status on an OLED screen.

## Features
- Species identification from 3 photos per plant, using the Pl@ntNet API
- Automatic moisture ranges from Open Plantbook, with a local table as a fallback
- Live moisture display with a range bar and a blinking "needs water" alert
- Saves up to 10 plants: short press to switch plants, long press to identify a new one

## Hardware
- Seeed XIAO ESP32S3 Sense (with camera and antenna)
- Seeed XIAO Expansion Board (OLED screen, button)
- SunFounder ST0160 capacitive soil moisture sensor, connected to A0
- Make sure to change the WiFi connection if you are unable to use CaseRegistered

## Setup
1. Install the Arduino IDE and the **esp32 by Espressif** board package.
2. Install the libraries: **ArduinoJson**, **U8g2** (by oliver).
3. Under Tools, select **XIAO_ESP32S3**, set **PSRAM → OPI PSRAM** and **USB CDC On Boot → Enabled**.
4. Rename `API_Keys_Example.h` to `API_keys.h` and add your own [Pl@ntNet](https://my.plantnet.org/) and [Open Plantbook](https://open.plantbook.io/) keys.
5. Calibrate your sensor: set `DRY_MV` (reading in air) and `WET_MV` (reading in water) in the main file.
6. Upload, then hold the button for over a second to identify your first plant.
