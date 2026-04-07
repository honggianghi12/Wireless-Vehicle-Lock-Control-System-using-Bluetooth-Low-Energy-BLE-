#include "Hardware.h"
#include <Arduino.h>

namespace Hardware {
  void init() {
    pinMode(RUN_PIN, INPUT_PULLUP); // active low button
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW); // default off
    pinMode(STATUS_LED, OUTPUT);
    digitalWrite(STATUS_LED, LOW);
  }
}
