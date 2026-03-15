# ESP32-CAM Fix Task Progress

## Plan Steps (Approved by User)

### 1. Fix VSCode IntelliSense
   - [x] Ctrl+Shift+P → PlatformIO: Rebuild IntelliSense (clears include errors).

### 2. Update platformio.ini
   - [x] PSRAM enabled, libs added, upload/monitor improved.

### 3. Create credentials.h
   - [x] Secure keys with Arduino.h include/guards.

### 4. Update main.cpp
   - [x] PSRAM/VGA cam, WiFi retry, POST timeout/error TFT, capture fail handle.

### 5. Build & Test
   - [ ] Run `pio run` to build.
   - [ ] Connect ESP32-CAM USB (hold BOOT if enter), `pio run -t upload -e esp32cam`.
   - [ ] `pio device monitor` view Serial (115200).

### 6. Verify
   - [ ] TFT shows WIFI OK, live cam, AUTO SCANNING, AI result (FRESH/SPOILED).
   - [ ] If stuck: Check wiring, Serial errors, COM port (Device Manager).

All edits complete. Next: User run commands.

