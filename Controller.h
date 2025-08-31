//https://github.com/invisiblesushi/ESP32-BLE-SNES-controller/blob/main/src/GameControllers.h
#ifndef Controller_h
#define Controller_h

#include <Arduino.h>


class Controller {
public:
  enum Button {
    B = 0,
    Y = 1,
    SELECT = 2,
    START = 3,
    UP = 4,
    DOWN = 5,
    LEFT = 6,
    RIGHT = 7,
    A = 8,
    X = 9,
    L = 10,
    R = 11,
  };
  long buttons[12];

  int latchPin;
  int clockPin;
  int serialPin;

  void setup(int latch, int clock, int serial) {
    latchPin = latch;
    clockPin = clock;
    serialPin = serial;

    pinMode(clockPin, OUTPUT);
    digitalWrite(clockPin, HIGH);

    pinMode(latchPin, OUTPUT);
    digitalWrite(latchPin, LOW);

    pinMode(serialPin, INPUT_PULLUP);
  }

  bool isButtonDown(Button button) {
    return buttons[button] > 0;
  }
  bool isButtonDownOnce(Button button) {
    return buttons[button] == 1;
  }

  void loop() {
    digitalWrite(latchPin, HIGH);
    delayMicroseconds(12);
    digitalWrite(latchPin, LOW);
    delayMicroseconds(6);

    for (int i = 0; i < 12; i++) {
      if (digitalRead(serialPin))
        buttons[i] = -1;
      else
        buttons[i]++;

      digitalWrite(clockPin, LOW);
      delayMicroseconds(6);
      digitalWrite(clockPin, HIGH);
      delayMicroseconds(6);
    }
  }
};

#endif