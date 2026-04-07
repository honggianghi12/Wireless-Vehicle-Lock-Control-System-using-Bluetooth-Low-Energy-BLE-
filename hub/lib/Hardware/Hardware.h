#ifndef HARDWARE_H
#define HARDWARE_H

#include <Arduino.h>

namespace Hardware {
  // Pins - change here if you move to a different board
  // RUN_PIN: active LOW (press to GND) to start after flash
  constexpr int RUN_PIN = 0; // choose a spare pin. Change if conflicts.

  // Relay control pin
  constexpr int RELAY_PIN = 5;

  // LED for status (optional)
  constexpr int STATUS_LED = 2;

  void init();
}

#endif
