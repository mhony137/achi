# ESP32-CAM Meat Scanner (ACHI)

## Hardware
- ESP32-CAM (AI-Thinker)
- ILI9341 TFT (pins: SCK=14, MOSI=13, CS=15, DC=2)
- Camera: OV2640 default

## Setup (VSCode + PlatformIO)
1. Install PlatformIO extension in VSCode.
2. Open folder C:/Users/acer (contains platformio.ini, ACHI.cpp).
3. PlatformIO: Build (resolves ESP32 libs, Arduino_GFX, TJpg_Decoder).
4. Edit src/main.cpp -> paste ACHI.cpp content (or rename ACHI.cpp to src/main.cpp).
5. Update WiFi ssid/password and Roboflow API key.
6. Upload (PIO: Upload).

## Features
- Camera preview on TFT.
- Every 4s: POST JPEG to Roboflow -> displays FRESH/SPOILED MEAT.

## Troubleshooting
- Includes fixed for Arduino core.
- Brownout disabled.
- If "auto scanning" stuck: Check Serial monitor for HTTP codes, WiFi, camera init.

Tested config: ESP32 Arduino 2.0.14+, QVGA JPEG.

