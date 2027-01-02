#include <Arduino.h>
#include <TFT_eSPI.h>
#include <LittleFS.h>
#include "services/CatControl.h"
#include "graphics/Renderer.h"

TFT_eSPI tft;
TFT_eSprite sprite(&tft);

Cat cat{};
CatBehavior behavior(&cat);
CatControl control(&behavior);

constexpr uint32_t frameInterval = 1000 / 60;
uint32_t lastFrame = 0;

void initDisplay() {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
}

void createSprite() {
  sprite.setColorDepth(1);
  sprite.createSprite(tft.width(), tft.height());
  sprite.setBitmapColor(TFT_WHITE, TFT_BLACK);
}

void render() {
  sprite.fillSprite(TFT_BLACK);
  Renderer::print_sprite(cat, sprite);
  sprite.pushSprite(0, 0);
}

void setup() {
  Serial.begin(115200);
  initDisplay();
  createSprite();
  if (!LittleFS.begin()) {
    Serial.println("LittleFS mount failed");
    while (true) delay(1000);
  }

  cat.x = sprite.width() / 2;
  cat.y = sprite.height() / 2;
  cat.status = CatStatus::IDLE;

  control.update(0);
  render();

  lastFrame = millis();
}

void loop() {
  uint32_t now = millis();
  uint32_t delta = now - lastFrame;
  if (delta >= frameInterval) {
    lastFrame = now;


    control.update(delta);
    render();
  }
}