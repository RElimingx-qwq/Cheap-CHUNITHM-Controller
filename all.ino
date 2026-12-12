#include <Wire.h>
#include <Keyboard.h>
#include "Adafruit_MPR121.h"

Adafruit_MPR121 cap = Adafruit_MPR121();

// ==================== TOUCH ====================

const char TOUCH_KEYS[8] = {
  's', 'd', 'f', 'g',
  'h', 'j', 'k', 'l'
};

uint16_t lastTouched = 0;

// ==================== INFRARED ====================

const uint8_t IR_PINS[4] = {
  10, 11, 12, 13
};

// 假设红外模块低电平触发
const uint8_t IR_ACTIVE = LOW;

bool lastAirState = false;

// ==================== SETUP ====================

void setup() {
  Serial.begin(115200);

  // 初始化 MPR121
  if (!cap.begin(0x5A)) {
    Serial.println("MPR121 not found!");
    while (1) {
      delay(10);
    }
  }

  Serial.println("MPR121 Ready!");

  // 初始化四路红外
  for (uint8_t i = 0; i < 4; i++) {
    pinMode(IR_PINS[i], INPUT);
  }

  Serial.println("Infrared Ready!");

  // 初始化键盘
  Keyboard.begin();

  Serial.println("Keyboard Ready!");
}

// ==================== LOOP ====================

void loop() {

  // ---------- TOUCH ----------

  uint16_t currTouched = cap.touched();

  for (uint8_t i = 0; i < 8; i++) {

    if ((currTouched & (1 << i)) &&
        !(lastTouched & (1 << i))) {

      Keyboard.press(TOUCH_KEYS[i]);

      Serial.print("Press: ");
      Serial.println(TOUCH_KEYS[i]);
    }

    if (!(currTouched & (1 << i)) &&
        (lastTouched & (1 << i))) {

      Keyboard.release(TOUCH_KEYS[i]);

      Serial.print("Release: ");
      Serial.println(TOUCH_KEYS[i]);
    }
  }

  lastTouched = currTouched;


  // ---------- INFRARED ----------

  bool airDetected = false;

  for (uint8_t i = 0; i < 4; i++) {

    if (digitalRead(IR_PINS[i]) == IR_ACTIVE) {
      airDetected = true;
    }
  }

  // AIR 按下
  if (airDetected && !lastAirState) {
    Keyboard.press(' ');
    Serial.println("AIR Press: SPACE");
  }

  // AIR 释放
  if (!airDetected && lastAirState) {
    Keyboard.release(' ');
    Serial.println("AIR Release: SPACE");
  }

  lastAirState = airDetected;

  delay(5);
}

