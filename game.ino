#include <Arduino.h>

unsigned long startMillis;
unsigned long currentMillis;

void drawSprite(int16_t x, int16_t y, const uint16_t* bitmap) {
  for (int16_t j = 0; j < SPRITE_BASIS; j++) {
    for (int16_t i = 0; i < SPRITE_BASIS; i++) {
      videoOut.drawPixel((x + i), (y + j), bitmap[j * SPRITE_BASIS + i]);
    }
  }
}

enum Directions {
  UP,
  DOWN,
  LEFT,
  RIGHT,
};

const int MAX_X = 15;
const int MAX_Y = 14;
const int MAX_X_BOARD = 10;
const int MAX_Y_BOARD = 10;
const int POS_SIZE = 128;

bool isPaused = true;
Directions direction = Directions::RIGHT;

long pos_x[POS_SIZE] = { 5 };
long pos_y[POS_SIZE] = { 5 };
int pos_pointer = 0;
int pos_length = 5;

void gameLoop() {
  if (controller.isButtonDown(Controller::RIGHT)) {
    direction = Directions::RIGHT;
  }
  if (controller.isButtonDown(Controller::LEFT)) {
    direction = Directions::LEFT;
  }
  if (controller.isButtonDown(Controller::DOWN)) {
    direction = Directions::DOWN;
  }
  if (controller.isButtonDown(Controller::UP)) {
    direction = Directions::UP;
  }
  if (controller.isButtonDownOnce(Controller::START)) {
    isPaused = !isPaused;
  }
  if (controller.isButtonDownOnce(Controller::SELECT)) {
    pos_x[POS_SIZE] = { 7 };
    pos_y[POS_SIZE] = { 7 };
    isPaused = true;
  }

  currentMillis = millis();
  if (isPaused == false && currentMillis - startMillis >= 200) {
    move();
    startMillis = currentMillis;
  }

  // drawing
  for (int i = 0; i < pos_length; i++) {
    int current = (POS_SIZE + pos_pointer - i) % POS_SIZE;
    drawSprite(SPRITE_BASIS * pos_x[current],
               SPRITE_BASIS * pos_y[current], SPRITE_BLOCK);
  }

  if (isPaused == true) {
    videoOut.setCursor(20, 120);
    videoOut.setTextSize(2);
    videoOut.print("PAUSED");
  }
}

void move() {
  int current = (POS_SIZE + pos_pointer) % POS_SIZE;
  int next = (POS_SIZE + (pos_pointer + 1)) % POS_SIZE;

  pos_x[next] = direction == Directions::RIGHT  ? pos_x[current] + 1
                : direction == Directions::LEFT ? pos_x[current] - 1
                                                : pos_x[current];
  pos_x[next] = (MAX_X_BOARD + 1 + pos_x[next]) % (MAX_X_BOARD + 1);

  pos_y[next] = direction == Directions::UP     ? pos_y[current] - 1
                : direction == Directions::DOWN ? pos_y[current] + 1
                                                : pos_y[current];
  pos_y[next] = (MAX_Y_BOARD + 1 + pos_y[next]) % (MAX_Y_BOARD + 1);

  pos_pointer = next;

  Serial.println(pos_y[next]);
  Serial.println(pos_x[next]);
}
