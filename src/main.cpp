#include <Arduino.h>
#include <TFT_eSPI.h>
#include <LittleFS.h>

TFT_eSPI tft;
TFT_eSprite sprite(&tft);

void initDisplay() {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(10, 10);
}

int x, y;
int vx = 3, vy = 2;
constexpr int radius = 20;
void setup() {
  Serial.begin(115200);
  initDisplay();
  sprite.setColorDepth(16);
  sprite.createSprite(64,64);
  sprite.fillSprite(TFT_BLACK);
  sprite.fillCircle(32, 32, radius, TFT_GREEN);
  x = tft.width() / 2;
  y = tft.height() / 2;
  sprite.pushSprite(x - sprite.width() / 2, y - sprite.height() / 2);
}

constexpr uint32_t frameInterval = 1000 / 60;
uint32_t lastFrame = 0;
void loop() {
  uint32_t now = millis();
  if (now - lastFrame >= frameInterval) {
    lastFrame = now;
    x += vx;
    y += vy;

    if (x - radius <= 0 || x + radius >= tft.width()) {
      vx *= -1;
    }
    if (y - radius <= 0 || y + radius >= tft.height()) {
      vy *= -1;
    }

    sprite.pushSprite(x - sprite.width() / 2, y - sprite.height() / 2);
  }
}