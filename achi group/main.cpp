
#include <esp_camera.h>
#include "credentials.h"
#include <Arduino_GFX_Library.h>
#include <TJpg_Decoder.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <esp_sleep.h>

// TFT PINS
const byte TFT_SCK  = 14;
const byte TFT_MOSI = 13;
const byte TFT_CS   = 15;
const byte TFT_DC   = 2;

Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, TFT_SCK, TFT_MOSI, -1, VSPI, 20000000);
Arduino_GFX *tft = new Arduino_ILI9341(bus, -1);

#define BLACK 0x0000
#define WHITE 0xFFFF
#define GREEN 0x07E0
#define RED   0xF800

unsigned long lastScan = 0;
const int scanInterval = 4000;

// draw camera image
bool send_to_tft(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) {
  tft->draw16bitRGBBitmap(x, y, bitmap, w, h);
  return true;
}

void setup() {

  Serial.begin(115200);
  esp_sleep_disable_brownout();

  // LCD INIT
  tft->begin();
  tft->setRotation(3);
  tft->fillScreen(BLACK);
  tft->setTextColor(WHITE);
  tft->setTextSize(2);
  tft->setCursor(40,110);
  tft->print("CONNECTING...");

  // WIFI CONNECT
  WiFi.begin(ssid, password);

  int timeout = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    timeout++;

    if(timeout > 20){
      tft->fillScreen(BLACK);
      tft->setCursor(30,110);
      tft->print("WIFI FAILED");
      while(true);
    }
  }

  tft->fillScreen(BLACK);
  tft->setCursor(40,110);
  tft->print("WIFI OK");
  delay(1000);

  // CAMERA CONFIG
  camera_config_t config;

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  config.pin_d0 = 5;
  config.pin_d1 = 18;
  config.pin_d2 = 19;
  config.pin_d3 = 21;
  config.pin_d4 = 36;
  config.pin_d5 = 39;
  config.pin_d6 = 34;
  config.pin_d7 = 35;

  config.pin_xclk = 0;
  config.pin_pclk = 22;
  config.pin_vsync = 25;
  config.pin_href = 23;

  config.pin_sscb_sda = 26;
  config.pin_sscb_scl = 27;

  config.pin_pwdn = 32;
  config.pin_reset = -1;

  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  // PSRAM enabled, higher res
  config.frame_size = FRAMESIZE_VGA;  // 640x480 - good balance
  config.jpeg_quality = 10;
  config.fb_count = 2;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_location = CAMERA_FB_IN_PSRAM;

  if (esp_camera_init(&config) != ESP_OK) {

    tft->fillScreen(BLACK);
    tft->setTextColor(RED);
    tft->setCursor(30,110);
    tft->print("CAMERA ERROR");

    while(true);
  }

  // JPEG DECODER
  TJpgDec.setJpgScale(0); // FULL SIZE
  TJpgDec.setCallback(send_to_tft);

  tft->fillScreen(BLACK);

  // Status LED blink for alive
  pinMode(33, OUTPUT);  // Flash LED on esp32cam
  digitalWrite(33, LOW);
}

void loop(){

  if(WiFi.status() != WL_CONNECTED){
    Serial.println("WiFi disconnected, reconnecting...");
    WiFi.begin(ssid, password);
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
      delay(500);
      attempts++;
    }
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("WiFi reconnected");
    }
    return;
  }

  camera_fb_t * fb = esp_camera_fb_get();
  if(!fb) {
    Serial.println("Camera capture failed");
    delay(100);
    return;
  }

  // DISPLAY CAMERA
  TJpgDec.drawJpg(0,0,fb->buf,fb->len);

  tft->fillRect(0,0,140,15,BLACK);
  tft->setCursor(5,5);
  tft->setTextSize(1);
  tft->setTextColor(GREEN);
  tft->print("AUTO SCANNING");

  // SCAN EVERY FEW SECONDS
  if(millis() - lastScan > scanInterval){

    lastScan = millis();

    HTTPClient http;
    http.begin(rfUrl);
    http.addHeader("Content-Type","image/jpeg");
    http.setTimeout(10000);

    // Resize logic or crop if too large (>100KB), but for now increase timeout
    http.setTimeout(20000);  // Longer for larger JPEG

    int code = http.POST(fb->buf, fb->len);  // Non-chunked

    Serial.print("HTTP Code: ");
    Serial.println(code);

    if(code == 200){

      String res = http.getString();
      Serial.println("Roboflow response: " + res);

      String result = "FRESH MEAT";

      if(res.indexOf("spoiled") != -1 || res.indexOf("SPOILED") != -1){
        result = "SPOILED MEAT";
      }

      tft->fillRect(0,200,320,40,BLACK);
      tft->setTextSize(2);
      tft->setCursor(40,210);

      if(result=="FRESH MEAT")
        tft->setTextColor(GREEN);
      else
        tft->setTextColor(RED);

      tft->print(result);
    } else {
      tft->fillRect(0,200,320,40,BLACK);
      tft->setTextColor(RED);
      tft->setTextSize(1);
      tft->setCursor(20,210);
      tft->print("UPLOAD FAILED: ");
      tft->print(code);
      Serial.println("UPLOAD FAILED: " + String(code));
    }

    http.end();
  }

  esp_camera_fb_return(fb);
}