#include <ESP_8_BIT_GFX.h>
#include <ESP_8_BIT_composite.h>

#include <Arduino.h>
#include "Controller.h"
#include "const.h"

// A list of 8-bit color values that work well in a cycle.
uint8_t colorCycle[] = {
  0xFF,  // White
  0xFE,  // Lowering blue
  0xFD,
  0xFC,  // No blue
  0xFD,  // Raising blue
  0xFE,
  0xFF,  // White
  0xF3,  // Lowering green
  0xE7,
  0xE3,  // No green
  0xE7,  // Raising green
  0xF3,
  0xFF,  // White
  0x9F,  // Lowering red
  0x5F,
  0x1F,  // No red
  0x5F,  // Raising red
  0x9F,
  0xFF
};

const uint8_t BLUE = 0x03;
const uint8_t GREEN = 0x3C;
const uint8_t RED = 0xE0;

const int SPRITE_BASIS = 16;
const int PIXEL_MULTIPLIER = 1;

const int CLOCK_PIN = 4;
const int LATCH_PIN = 27;
const int SERIAL_IN_PIN = 15;

Controller controller;
ESP_8_BIT_GFX videoOut(false, 8);

void setup() {
  Serial.begin(115200);
  controller.setup(LATCH_PIN, CLOCK_PIN, SERIAL_IN_PIN);
  videoOut.begin();
}

void loop() {
  controller.loop();

  videoOut.waitForFrame();

  // Get the current time and calculate a scaling factor
  unsigned long time = millis();
  float partial_second = (float)(time % 1000) / 1000.0;

  // Use time scaling factor to calculate coordinates and colors
  uint8_t movingX = (uint8_t)(255 * partial_second);
  uint8_t invertX = 255 - movingX;
  uint8_t movingY = (uint8_t)(239 * partial_second);
  uint8_t invertY = 239 - movingY;

  uint8_t cycle = colorCycle[(uint8_t)(17 * partial_second)];
  uint8_t invertC = 0xFF - cycle;

  // Clear screen
  videoOut.fillScreen(0x00);

  videoOut.fillRect(
    SPRITE_BASIS * 2, SPRITE_BASIS * 1, SPRITE_BASIS, SPRITE_BASIS,
    controller.isButtonDown(Controller::UP) ? GREEN : RED);
  videoOut.fillRect(
    SPRITE_BASIS * 1, SPRITE_BASIS * 2, SPRITE_BASIS, SPRITE_BASIS,
    controller.isButtonDown(Controller::LEFT) ? GREEN : RED);
  videoOut.fillRect(
    SPRITE_BASIS * 3, SPRITE_BASIS * 2, SPRITE_BASIS, SPRITE_BASIS,
    controller.isButtonDown(Controller::RIGHT) ? GREEN : RED);
  videoOut.fillRect(
    SPRITE_BASIS * 2, SPRITE_BASIS * 3, SPRITE_BASIS, SPRITE_BASIS,
    controller.isButtonDown(Controller::DOWN) ? GREEN : RED);

  videoOut.fillRect(
    SPRITE_BASIS * 4, SPRITE_BASIS * 2, SPRITE_BASIS, SPRITE_BASIS,
    controller.isButtonDown(Controller::SELECT) ? GREEN : RED);
  videoOut.fillRect(
    SPRITE_BASIS * 5, SPRITE_BASIS * 2, SPRITE_BASIS, SPRITE_BASIS,
    controller.isButtonDown(Controller::START) ? GREEN : RED);

  gameLoop();
}
