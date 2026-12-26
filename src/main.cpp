#include <Arduino.h>
#include <TFT_eSPI.h>
#include <deque>
#include <string>
#include <format>

TFT_eSPI tft;
int size;
std::deque<std::string> buffer;

void printDeque(){
  tft.setCursor(10,10);
  for (int i = 0; i < buffer.size(); i++) {
    if (i == buffer.size() - 1) tft.print(buffer[i].c_str());
    else { tft.println(buffer[i].c_str());
      tft.setCursor(10, tft.getCursorY());
    }
  }
}

void handleBackspace() {
  if (buffer.back().size() < 2) return;
  buffer.back().pop_back();
  auto x = tft.getCursorX();
  auto y = tft.getCursorY();
  auto w = tft.textWidth("A");
  auto h = tft.fontHeight();
  x -= w;
  tft.fillRect(x,y,w,h,TFT_BLACK);
  tft.setCursor(x, y);
}

void handleEnter() {
  buffer.push_back("> ");
  if (buffer.size() > size) buffer.pop_front();
  tft.fillScreen(TFT_BLACK);
  printDeque();
}

void handleChar(char c) {
  buffer.back() += c;
  tft.print(c);
}

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(10, 10);
  buffer.push_back("ESP started!");
  buffer.push_back("> ");
  printDeque();
  size = (tft.height() - 10) / tft.fontHeight();
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      handleEnter();
    }
    else if (c == '\b') {
      handleBackspace();
    }
    else {
      handleChar(c);
    }
  }
}