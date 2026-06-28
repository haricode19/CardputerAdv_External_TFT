/*
  Cardputer ADV — External 2.8" TFT (240x320, ST7789) test
  -----------------------------------------------------------------
  Uses TFT_eSPI with the ST7789 driver (confirmed correct driver by
  testing the same panel on a NodeMCU/ESP32 - works cleanly there).

  ESP32-S3 + TFT_eSPI has a known crash bug (Guru Meditation Error:
  StoreProhibited) on recent Arduino core versions. Workaround:
  -DUSE_HSPI_PORT=1 in platformio.ini build_flags (already set).
  This is a documented, community-confirmed fix, not a hack.

  Wiring (your actual setup):
    TFT RESET -> GPIO3
    TFT DC    -> GPIO6
    TFT SCK   -> GPIO40
    TFT MOSI  -> GPIO14
    TFT MISO  -> GPIO39
    TFT CS    -> GPIO5
    TFT LED   -> 5V out (direct, not GPIO controlled)
    TFT GND   -> GND
    TFT VCC   -> 3V3 or 5V per your board's silkscreen

  All pin/driver config lives in platformio.ini build_flags - that's
  how TFT_eSPI is configured here (no User_Setup.h editing needed).
*/

#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void drawTestPattern();
void drawRotationLabel(uint8_t rotation);

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\nCardputer ADV - External TFT test starting (ST7789)...");

  tft.init();
  tft.setRotation(0);

  // Many ST7789 clone panels need color inversion toggled vs the
  // library default. If colors still look wrong, try changing this
  // to invertDisplay(false) instead.
  tft.invertDisplay(false);

  tft.fillScreen(TFT_BLACK);

  Serial.printf("tft.init() done. Rotation 0 (%dx%d)\n", tft.width(), tft.height());

  drawTestPattern();
  drawRotationLabel(0);
}

void loop() {
  static uint32_t lastSwitch = millis();
  static uint8_t rotation = 1;   // setup() already drew rotation 0

  // Cycle rotation 0 -> 1 -> 2 -> 3 -> 0 ... every 3 seconds
  if (millis() - lastSwitch > 3000) {
    lastSwitch = millis();

    tft.setRotation(rotation);
    Serial.printf("Rotation set to %d (%dx%d)\n", rotation, tft.width(), tft.height());

    drawTestPattern();
    drawRotationLabel(rotation);

    rotation = (rotation + 1) % 4;
  }
}

void drawRotationLabel(uint8_t rotation) {
  int w = tft.width();

  tft.fillRect(0, 0, w, 18, TFT_BLACK);
  tft.drawRect(0, 0, w, 18, TFT_WHITE);

  tft.setTextSize(1);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setCursor(4, 5);
  tft.printf("ROTATION %d  (%dx%d)", rotation, tft.width(), tft.height());
}

void drawTestPattern() {
  tft.fillScreen(TFT_BLACK);

  int w = tft.width();
  int h = tft.height();

  // Border
  tft.drawRect(0, 0, w, h, TFT_WHITE);

  // Diagonals to confirm full-screen coverage and no offset
  tft.drawLine(0, 0, w - 1, h - 1, TFT_RED);
  tft.drawLine(0, h - 1, w - 1, 0, TFT_RED);

  // Corner markers
  tft.fillRect(0, 0, 10, 10, TFT_GREEN);
  tft.fillRect(w - 10, 0, 10, 10, TFT_BLUE);
  tft.fillRect(0, h - 10, 10, 10, TFT_YELLOW);
  tft.fillRect(w - 10, h - 10, 10, 10, TFT_MAGENTA);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(w / 2 - 40, h / 2 - 5);
  tft.print("TEST PATTERN");
}