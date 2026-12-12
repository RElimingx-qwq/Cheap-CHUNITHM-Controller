#include <Wire.h>
#include <Keyboard.h>
#include "Adafruit_MPR121.h"

Adafruit_MPR121 cap = Adafruit_MPR121();
const char TOUCH_KEYS[8] = {'s', 'd', 'f', 'g', 'h', 'j', 'k', 'l'};
uint16_t lastTouched = 0;
void setup() {
  Serial.begin(115200);
  if (!cap.begin(0x5A)) {
    Serial.println("MPR121 not found, check wiring?");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPR121 Ready!");
  Keyboard.begin();
}

void loop() {
  uint16_t currtouched = cap.touched();
  for (uint8_t i = 0; i < 8; i++) {
    if ((currtouched & (1 << i)) && !(lastTouched & (1 << i))) {
      Keyboard.press(TOUCH_KEYS[i]);
      Serial.print("Press: "); Serial.println(TOUCH_KEYS[i]);
    }
    
    if (!(currtouched & (1 << i)) && (lastTouched & (1 << i))) {
      Keyboard.release(TOUCH_KEYS[i]);
      Serial.print("Release: "); Serial.println(TOUCH_KEYS[i]);
    }
  }
  lastTouched = currtouched;
  delay(5); 
}
