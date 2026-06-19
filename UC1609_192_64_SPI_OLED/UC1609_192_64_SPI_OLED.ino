#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>

// UC1609 192x64 monochrome LCD - 4-wire Software SPI
// Pins:
// CLK   = GPIO12
// DATA  = GPIO11
// CS    = GPIO8
// DC    = GPIO9
// RESET = GPIO10

U8G2_UC1609_SLG19264_F_4W_SW_SPI u8g2(
  U8G2_R0,
  /* clock=*/ 12,
  /* data=*/ 11,
  /* cs=*/ 8,
  /* dc=*/ 9,
  /* reset=*/ 10
);

bool displayOk = false;

uint32_t lastFrameMs = 0;
uint16_t frameCounter = 0;

const uint8_t SCREEN_WIDTH = 192;
const uint8_t SCREEN_HEIGHT = 64;

void drawBatteryIcon(int x, int y, uint8_t level)
{
  u8g2.drawFrame(x, y, 24, 12);
  u8g2.drawBox(x + 24, y + 3, 3, 6);

  uint8_t fillWidth = map(level, 0, 100, 0, 20);
  u8g2.drawBox(x + 2, y + 2, fillWidth, 8);

  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.setCursor(x + 32, y + 10);
  u8g2.print(level);
  u8g2.print("%");
}

void drawWifiIcon(int x, int y, uint8_t strength)
{
  for (uint8_t i = 0; i < 4; i++) {
    int barHeight = 3 + i * 3;
    int barX = x + i * 5;
    int barY = y - barHeight;

    if (i < strength) {
      u8g2.drawBox(barX, barY, 4, barHeight);
    } else {
      u8g2.drawFrame(barX, barY, 4, barHeight);
    }
  }
}

void drawSensorCard(int x, int y, const char *label, const char *value, const char *unit)
{
  u8g2.drawRFrame(x, y, 58, 22, 3);

  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.setCursor(x + 4, y + 8);
  u8g2.print(label);

  u8g2.setFont(u8g2_font_7x13B_tf);
  u8g2.setCursor(x + 4, y + 20);
  u8g2.print(value);

  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.setCursor(x + 38, y + 20);
  u8g2.print(unit);
}

void drawMiniGraph(int x, int y, int w, int h, uint16_t frame)
{
  u8g2.drawFrame(x, y, w, h);

  for (int i = 0; i < w - 2; i++) {
    float angle = (i + frame * 2) * 0.16;
    int value = (sin(angle) + 1.0) * 0.5 * (h - 4);
    int px = x + 1 + i;
    int py = y + h - 2 - value;
    u8g2.drawPixel(px, py);
  }

  for (int i = 0; i < w - 2; i += 12) {
    u8g2.drawVLine(x + 1 + i, y + h - 4, 3);
  }
}

void drawCircularGauge(int cx, int cy, int radius, uint8_t percent)
{
  u8g2.drawCircle(cx, cy, radius);
  u8g2.drawCircle(cx, cy, radius - 4);

  float angle = map(percent, 0, 100, -135, 135) * DEG_TO_RAD;

  int x2 = cx + cos(angle) * (radius - 6);
  int y2 = cy + sin(angle) * (radius - 6);

  u8g2.drawLine(cx, cy, x2, y2);
  u8g2.drawDisc(cx, cy, 2);

  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.setCursor(cx - 10, cy + radius + 8);
  u8g2.print(percent);
  u8g2.print("%");
}

void drawHeader(uint16_t frame)
{
  u8g2.drawBox(0, 0, SCREEN_WIDTH, 11);

  u8g2.setDrawColor(0);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.setCursor(4, 9);
  u8g2.print("UC1609 192x64 SPI DEMO");

  u8g2.setCursor(150, 9);
  u8g2.print("F:");
  u8g2.print(frame % 100);

  u8g2.setDrawColor(1);
}

void drawStatusBar(uint16_t frame)
{
  uint8_t batteryLevel = 40 + ((frame / 4) % 60);
  uint8_t wifiStrength = 1 + ((frame / 15) % 4);

  drawBatteryIcon(4, 50, batteryLevel);
  drawWifiIcon(162, 61, wifiStrength);

  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.setCursor(78, 60);
  u8g2.print("MONO LCD / SW SPI");
}

void drawMainDemoScreen(uint16_t frame)
{
  u8g2.clearBuffer();

  drawHeader(frame);

  drawSensorCard(4, 15, "TEMP", "23.8", "C");
  drawSensorCard(67, 15, "PM2.5", "12", "ug");
  drawSensorCard(130, 15, "CO2", "650", "ppm");

  drawMiniGraph(4, 40, 92, 20, frame);

  uint8_t gaugeValue = 50 + sin(frame * 0.08) * 45;
  drawCircularGauge(128, 51, 13, gaugeValue);

  drawStatusBar(frame);

  u8g2.sendBuffer();
}

void drawBootScreen()
{
  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_9x15B_tf);
  u8g2.setCursor(20, 18);
  u8g2.print("UC1609 LCD TEST");

  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.setCursor(24, 34);
  u8g2.print("192 x 64 monochrome SPI");

  u8g2.drawFrame(20, 44, 152, 10);
  for (int i = 0; i <= 148; i += 4) {
    u8g2.drawBox(22, 46, i, 6);
    u8g2.sendBuffer();
    delay(20);
  }

  delay(500);
}

void drawDiagnosticsScreen()
{
  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.setCursor(4, 10);
  u8g2.print("Display diagnostics");

  u8g2.drawLine(0, 14, 191, 14);
  u8g2.drawFrame(0, 18, 192, 46);

  for (int x = 0; x < 192; x += 8) {
    u8g2.drawVLine(x, 18, 46);
  }

  for (int y = 18; y < 64; y += 8) {
    u8g2.drawHLine(0, y, 192);
  }

  u8g2.setCursor(8, 32);
  u8g2.print("SPI OK");

  u8g2.setCursor(8, 46);
  u8g2.print("CLK 12 DATA 11 CS 8");

  u8g2.setCursor(8, 60);
  u8g2.print("DC 9 RESET 10");

  u8g2.sendBuffer();
  delay(2000);
}

void setup()
{
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("Starting UC1609 192x64 SPI display demo...");

  u8g2.begin();
  displayOk = true;

  Serial.println("Display initialized.");

  drawBootScreen();
  drawDiagnosticsScreen();
}

void loop()
{
  if (!displayOk) {
    Serial.println("Display is not available.");
    delay(1000);
  }

  uint32_t now = millis();

  if (now - lastFrameMs >= 80) {
    lastFrameMs = now;
    frameCounter++;

    drawMainDemoScreen(frameCounter);

    if (frameCounter % 50 == 0) {
      Serial.print("Display running. Frame: ");
      Serial.println(frameCounter);
    }
  }
}